/*************************************************************************\    
* (c) Copyright 2002-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CmiCapDriver.h" // 1st include to assure can compile standalone.

#include "cap/worker/driver/CapDriverCapability.h"
#include "cosmlib/exception/BaseAbort.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "instrument_generic/fpga/FpgaLoader.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/capconnect/TesterBusCap.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "CmiRevInfo.h"

#include <iomanip>
#include <unistd.h>
#include <memory>

using namespace LTXC;
using CmiCdb::CmiDriver;
using Core::FpgaLoader;

typedef std::unique_ptr<FpgaLoader> fpga_ptr_type;

namespace {
    // Tokens for CMI.Cdb query area.
    std::string CdbInstr_CapAreaName("CMI.Cdb");
    Cosmos::CapImpl::DriverDesc _cdbDescription("Instrument Fpga Configuration DataBase access:");
	Cosmos::CapImpl::CallbackToken tName     ("InstName",  "CdbRev database instrument name.");
	Cosmos::CapImpl::CallbackToken tFpga     ("FpgaName",  "CdbRev database fpga name.");
	Cosmos::CapImpl::CallbackToken tDisplay  ("Display",   "Display Instrument Fpga info.");
	Cosmos::CapImpl::CallbackToken tNumIdx   ("NumRevs",   "Get number of CdbRev records for Instrument/FPGA.");
	Cosmos::CapImpl::CallbackToken tRevIdx   ("Select",    "Select CdbRev record# for query.");
	Cosmos::CapImpl::CallbackToken tCdbImage ("ImageName", "Return field from selected CdbRev record.");
	Cosmos::CapImpl::CallbackToken tCdbFpgaR ("FpgaRev",   "Return field from selected CdbRev record.");
	Cosmos::CapImpl::CallbackToken tCdbSwMin ("MinSwRev",  "Return field from selected CdbRev record.");
	Cosmos::CapImpl::CallbackToken tCdbSwMax ("MaxSwRev",  "Return field from selected CdbRev record.");
	Cosmos::CapImpl::CallbackToken tCdbHwStr ("HwVarStart","Return field from selected CdbRev record.");
	Cosmos::CapImpl::CallbackToken tCdbHwEnd ("HwVarEnd",  "Return field from selected CdbRev record.");
	Cosmos::CapImpl::CallbackToken tCdbBrdRv ("HwBoardRev","Return field from selected CdbRev record.");
	Cosmos::CapImpl::CallbackToken tCdbIType ("ImageType", "Return field from selected CdbRev record.");

	class CdbInstrInfo : public Cosmos::CapDriver {

        const CmiCdb::InstrRevisionInfo *_info;
        CmiCdb::SWFpgaRevisionList _fpgas;
        const CmiCdb::SWFpgaRevision *_rev;

		CdbInstrInfo(Cosmos::CapFactory &p):
            CapDriver(p), _info(0), _rev(0) {
        }
		~CdbInstrInfo() {}; // Only deletable by base-class destroy method.

        void _stuffNames(const std::set<std::string> &names, Cosmos::ArrayOfString &arr) {
            arr.resize(names.size());
            int i(0);
            for(std::set<std::string>::const_iterator itr(names.begin()),
                    etr(names.end()); itr != etr; ++itr, ++i)
                arr[i] = *itr;
        }

		void setName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
            if (_info && (_info->name() == val)) return;
			_info  = CmiCdb::InstrRevisionInfo::findInstr(val);
            _fpgas.clear(); 
            _rev = 0;
		}
		void getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
			if (!_info) val = "No valid Instrument selected";
            else val = _info->name();
		}
        void getNames(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&) {
            _stuffNames(CmiCdb::InstrRevisionInfo::getInstruments(), arr);
        }

        const std::string &imageType(Core::Fpga::revType t) {
            static std::string _unKnown("UnknownType");
            static std::string _ldType("LoadType");
            static std::string _erType("EraseType");
            static std::string _blType("BlankType");
            if      (t == Core::Fpga::loadType)  return _ldType;
            else if (t == Core::Fpga::eraseType) return _erType;
            else if (t == Core::Fpga::blankType) return _blType;
            return _unKnown;
        }
		void dispRev(const std::string &name, const CmiCdb::SWFpgaRevisionList &list, std::ostream &str) {
            for(CmiCdb::SWFpgaRevisionList::const_iterator itr(list.begin()), etr(list.end()); itr != etr; ++itr) 
                str<<name<<", "<<(*itr)->name()<<", "<<(*itr)->rev()<<", "<<(*itr)->minRev()<<", "<<(*itr)->maxRev()
                   <<", "<<(*itr)->hwVarStart()<<", "<<(*itr)->hwVarEnd()<<", "<<(*itr)->brdRev()
                   <<", "<<imageType((*itr)->imageType())<<", "<<(*itr)->imagePath()<<std::endl;
		}
		void dispInstr(std::ostream &str) {
            if (_info != 0)
                dispRev(_info->name(), _fpgas.empty()?_info->getRevList():_fpgas, str);
            else {
                std::set<std::string> inames(CmiCdb::InstrRevisionInfo::getInstruments());
                for(std::set<std::string>::const_iterator itr(inames.begin()), etr(inames.end()); itr != etr; ++itr)
                    dispRev(*itr, CmiCdb::InstrRevisionInfo::findInstr(*itr)->getRevList(), str);
            }
        }
		void doDisplay(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
            dispInstr(std::cout);
		}
		void getDisplay(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
            std::stringstream sout;
            dispInstr(sout);
            val = sout.str();
		}

		void setFpga(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
            if (!_info) return;
            _fpgas = _info->getFpgaList(val);
            _rev   = !_fpgas.empty() ? _fpgas[0] : 0;
		}
		void getFpga(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
			if (!_rev) val = "No valid Fpga name selected";
            else val = _rev->name();
		}
        void getFpgas(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&) {
            if (_info) _stuffNames(_info->getFpgas(), arr);
            else arr.clear();
        }

		void setIndex(const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
            if ((val >= 0) && (val < (int)_fpgas.size())) 
                _rev = _fpgas[val];
            else _rev = 0;
		}
        void getNumRevs(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
            val = _fpgas.size();
        }

        const std::string &_getVal(const Cosmos::Token &t, const CmiCdb::SWFpgaRevision *info) {
            static std::string _ivObject("Invalid SWFpgaRevision object");
            if (!info) return _ivObject;
            if      (t == tCdbImage) return info->imagePath();
            else if (t == tCdbFpgaR) return info->rev();
            else if (t == tCdbSwMin) return info->minRev();
            else if (t == tCdbSwMax) return info->maxRev();
            else if (t == tCdbHwStr) return info->hwVarStart();
            else if (t == tCdbHwEnd) return info->hwVarEnd();
            else if (t == tCdbBrdRv) return info->brdRev();
            else return imageType(info->imageType());
        }
        void getVal(const Cosmos::Token &t, std::string &val, Cosmos::CapContext&) {
            if (!_rev) val = "No revision selected";
            else val = _getVal(t, _rev);
        }
        void getVals(const Cosmos::Token &t, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&) {
            arr.resize(_fpgas.size());
            for(unsigned i(0); i < _fpgas.size(); ++i)
                arr[i] = _getVal(t, _fpgas[i]);
        }
	public:

		class Factory : public Cosmos::CapFactory {
		public:
			Factory();
			~Factory() { }

			const Cosmos::CapImpl::DriverDesc &getDescription() const { return _cdbDescription; }
			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
            CdbInstrInfo *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) {
                CdbInstrInfo *dvr = static_cast<CdbInstrInfo*>(cxt.getDriver(this));
                if (!dvr) cxt.setDriver(this, dvr = new CdbInstrInfo(*this));
                return dvr;
            }
		private: // Disallow any copies.
			Factory(const Factory&);
			Factory &operator=(const Factory&);
		};

        static void initFactory() {
            static Factory *self(new Factory()); // Compiler assures thread-safe onetime startup.
            (void) self;
        }

	private: // Disallow any copies.
        CdbInstrInfo(const CdbInstrInfo&);
        CdbInstrInfo &operator=(const CdbInstrInfo&);
	};

	Cosmos::CapImpl::DriverDesc _myDescription;

    // Cmi tokens:
	// Tokens used from cmiService or LoadFPGA script:
	Cosmos::CapImpl::CallbackToken tSWVersion    ("SWVersion", "Get/Set SW Version.");
	Cosmos::CapImpl::CallbackToken tMessages     ("Messages", "Set message capability. Get messages pending from stdout.");
	Cosmos::CapImpl::CallbackToken tReloadSlots  ("ReloadSlots",   "Bitmask of slots to force load on next load command.");

	Cosmos::CapImpl::CallbackToken tTrigCpi      ("TrigCpi",   "Trigger CPI FPGA load from flash at given slots.");
	Cosmos::CapImpl::CallbackToken tLoadCpi      ("LoadCpi",   "Load CPI FPGA at given slots.");
	Cosmos::CapImpl::CallbackToken tLoadInstrCpi ("LoadInstrCpi",  "Load CPI's in given slots as necessary based on currently set SW revision.");
    const std::string _setSlot("SetSlot"); // Base string for genericCPI based tokens;

	Cosmos::CapImpl::CallbackToken tLoadFpga     ("LoadFpga",  "Load all system FPGA's as necessary based on currently set SW revision.");
	Cosmos::CapImpl::CallbackToken tLoadFpgaSlots("LoadFpgaSlots", "Load FPGA's in given slots as necessary based on currently set SW revision.");

	Cosmos::CapImpl::CallbackToken tFpgaDone     ("FpgaDone", "Check if FPGA load is done.");
	Cosmos::CapImpl::CallbackToken tFpgaStatus   ("FpgaStatus", "Get status of FPGA load.");
    Cosmos::CapImpl::CallbackToken tWaitForDone  ("WaitForDone",  "Wait for active Fpga's to be loaded, returns hw change indication.");
    Cosmos::CapImpl::CallbackToken tGetReboot    ("RebootNeeded",  "Ask if previous FPGA load requires reboot.");

	Cosmos::CapImpl::CallbackToken tReset        ("Reset",     "Issue CMI reset.");
	Cosmos::CapImpl::CallbackToken tLoadPlugin("LoadPlugin","Load plugin library");
	Cosmos::CapImpl::CallbackToken tFrcCfg("ForceConfig","Test force of HwConfig");
    Cosmos::CapImpl::CallbackToken tDisableDlg ("DisableDialog", "Get state of dialog disable flag."); // SPR 174289.

	//----------------------------------------------------------------
	const std::string _emptyStr;

	// Routines to convert an integer to a string representation.
	std::string _iToStr(int i) {
		std::stringstream sstr;
		sstr<<i;
		return sstr.str();
	}


}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
CmiDriver::ThreadFpgaLoader::ThreadFpgaLoader(std::vector<Core::Instrument*> &iList, 
											  const std::string &swRev, Cosmos::BitMask &slots, bool):
	BasicThread(swRev),
	_swRev(swRev),
	_instrList(iList),
	_slot(-1),
	_slotsToLoad(slots),
	_loadStatus(Core::Instrument::NoChange),
	_reboot(false)
{
	startup(); // All setup and referenced, start thread.
}

CmiDriver::ThreadFpgaLoader::ThreadFpgaLoader(Core::FpgaList &fList, 
											  const std::string &swRev, Cosmos::BitMask &slots, bool):
	BasicThread(swRev),
	_swRev(swRev),
	_busList(fList),
	_slot(-1),
	_slotsToLoad(slots),
	_loadStatus(Core::Instrument::NoChange),
	_reboot(false)
{
	startup(); // All setup and referenced, start thread.
}

CmiDriver::ThreadFpgaLoader::~ThreadFpgaLoader()
{
	shutdown(); // Assure shutdown here before our object data is disposed.
}

//-----------------------------------------------------------------------------
void CmiDriver::ThreadFpgaLoader::Exec()
{
	_loadStatus = Core::Instrument::NoChange;

	Core::HWContext hwc;
	for (unsigned int i = 0;i < _instrList.size();i++) {
		Core::Instrument *instr = _instrList[i];
		Core::Resource instrRsrc(instr -> getInstrInfo().getRsrcId());
		Core::HWContext::ResourcePusher pusher(hwc, instrRsrc);
		_slot = instr -> getSlotId();
		try {
			_loadStatus |= 
				instr -> hwConfig(hwc, _slotsToLoad[_slot] ? Core::InstrumentConfig::Reload : Core::InstrumentConfig::Load);
			//hwc.getCOut() << " Got hear loading: "<<instr->getName()<<std::endl;
			// System/Instrument initialization & reset performed after FPGA load is complete.
		}
		//	catch (Cosmos::BaseAbort &err) { // Ignore this becase it typically happen when aborting a load
		//	}
		catch (Cosmos::BaseException &err) {
			hwc.getCOut() << "Err caught in FPGA loading\n"
						  << err.what() << std::endl;
		}
		catch (...) {
			hwc.getCOut() << "Caught unknown exception during FPGA loading. Aborting." << std::endl;
		}
	}

	// Now load any bus FPGA's (CPI)
	Core::FpgaLoader *refLoader; // This is our reference for each pass. Only FPGA loaders compatible are processed in parallel
	// As long as they use the same loader. eg, all CPI (CPIn, CPId, CPIx) should be able to load at same time
	// Since each FPGA references its own loader type with the proper code image
	Core::FpgaList loadList, errList;
	while (!_busList.empty()) { // Keep going while the busList is not empty
		bool slotPrg = false;
		refLoader = NULL;
		loadList.clear();
		refLoader = _busList.back() -> getFpgaLoader(); // Use the last element for the reference loader
		if (!refLoader) {
			_busList.pop_back(); // No refLoader, remove it from the list and start over
			continue;
		}
		Core::FpgaList::iterator fpgaIter(_busList.begin());
		for(;fpgaIter != _busList.end();fpgaIter++) { // Iterate from beginning to end.
			if ((*fpgaIter) -> instrInfo().getTypeInfo().getFactoryName() != "LTXC_PHX_THCTL")
				slotPrg = true;
		}
		Core::Resource resetRsrc;
		Core::FpgaList rebootList;
		for(fpgaIter = _busList.begin(); fpgaIter != _busList.end();) { // Iterate from beginning to end.
			if (slotPrg && (*fpgaIter) -> instrInfo().getTypeInfo().getFactoryName() == "LTXC_PHX_THCTL") {
				hwc.getCOut() << "Cannot program THCTL CPIn FPGA in slot " << (*fpgaIter) -> instrInfo().getSlotId() 
							  << " at the same time as a slot CPI. THCTL CPIn NOT being programmed." << std::endl;
				fpgaIter = _busList.erase(fpgaIter); // Remove it from the list so we don't try it again
				continue;
			}
                        fpga_ptr_type currLoader((*fpgaIter) -> getFpgaLoader());
			if (refLoader->isLoaderCompatible(currLoader.get())) { // Check if the current iteration is compatible with the reference
				loadList.push_back(*fpgaIter); // If so, add it to the list of FPGA's to load this pass. The refLoader is always compatible
				if ((*fpgaIter) -> instrInfo().getName() == "NullInstrument") // If BUS FPGA non-existent, then we must reboot after successful load
					rebootList.push_back(*fpgaIter);
				else 
					resetRsrc |= (*fpgaIter)->instrInfo().getRsrcId();

				fpgaIter = _busList.erase(fpgaIter); // Remove it from the list so we don't try it again
			}
			else
				fpgaIter++;
		}

		if (refLoader) { // We have a refloader, load the FPGA's by passing the list
			try {
				if (!loadList.empty()) 
					_loadStatus |= Core::Instrument::HwLoaded;
				refLoader->loadFpga(hwc, loadList, errList);
				Core::FpgaList notloaded;
				refLoader->setFpgaParentState(loadList, notloaded, errList);
			}
			catch (Cosmos::BaseAbort &err) { // Ignore this becase it typically happen when aborting a load
			}
			catch (Cosmos::BaseException &err) {
				hwc.getCOut() << "Err caught in FPGA loading\n"
							  << err.what() << std::endl;
			}
			catch (...) {
				hwc.getCOut() << "Caught unknown exception during FPGA loading. Aborting." << std::endl;
			}
			delete refLoader;
		}
		if (!loadList.empty()) {
		        hwc.usDelay() |= 5000000; // Set minimum delay
		        for(fpgaIter = loadList.begin(); fpgaIter != loadList.end(); fpgaIter++) // Iterate from beginning to end of loaded FPGA's
			        hwc.usDelay() |= (*fpgaIter)->getLoadDelay(); // Load longest delay out of those FPGA's loaded
			hwc.usDelay().wait(); // Let bus modules re-init
			for(Core::SlotRsrcIter rItr(resetRsrc); !rItr.atEnd(); ++rItr) {
				Core::HWContext::ResourcePusher push(hwc, *rItr);
				Core::Instrument &instr(rItr.getInstrument());
				instr.getBus().validId(hwc); // This assures drivers get refreshed.
				instr.getBus().powerOnReset(hwc);
				instr.hwConfig(hwc, Core::InstrumentConfig::Update); // Trigger FPGA rev updates.
			}
		}
		Core::FpgaList::iterator errIter;
		if (!errList.empty()) {
			_loadStatus |= Core::Instrument::HwErrors;
			hwc.getCOut() << "The FPGA's in the following slots failed to load correctly.\n";
			const char *sep="";
			for(errIter = errList.begin(); errIter != errList.end(); ++errIter, sep=" ,")
				hwc.getCOut() << sep << (*errIter) -> instrInfo().getSlotId();
			hwc.getCOut() << std::endl;
		}
		fpgaIter = rebootList.begin();
		for (;fpgaIter != rebootList.end();) { // Check to see if any of the FPGA's loaded successfully
			for (errIter = errList.begin();errIter != errList.end();errIter++) {
				if ((*errIter) == (*fpgaIter))
					break;
			}
			if (errIter != errList.end()) {
				errList.erase(errIter);
				fpgaIter = rebootList.erase(fpgaIter);
				break;
			}
			else
				fpgaIter++;
		}
		if (!rebootList.empty()) {// If we have any FPGA's that did not error, then we must reboot
			hwc.getCOut() << "Configuration changes require that you reboot the computer." << std::endl; 
			_reboot = true;
		}
	}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
CmiDriver::Factory::Factory(bool isServer, CmiService::tcCoutBuffer &tlog, bool disableDialog):
	CapFactory("CMI"),
	_teeLog(tlog),
	_isServer(isServer),
	_disableDialog(disableDialog)
{
    CdbInstrInfo::initFactory();

	// Factories main responsibilty is to register the tokens at instantiation time.
	add(new Cosmos::CapDriverInvokeCallback<CmiDriver,Factory> (tReset,this, &CmiDriver::simReset));
	add(new Cosmos::CapDriverInvokeCallback<CmiDriver,Factory> (tLoadFpga,this, &CmiDriver::loadFpga));
	add(new Cosmos::CapDriverBCallback<CmiDriver,Factory> (tFpgaDone,this, 0, &CmiDriver::getFpgaDone));

	// setS/getS
	add(new Cosmos::CapDriverSCallback<CmiDriver,Factory>(tSWVersion, this, &CmiDriver::setSwRev, &CmiDriver::getSwRev));

	add(new Cosmos::CapDriverSCallback<CmiDriver,Factory>(tMessages, this, &CmiDriver::setMessages, &CmiDriver::getMessages));
	add(new Cosmos::CapDriverSCallback<CmiDriver,Factory>(tFpgaStatus, this, NULL, &CmiDriver::getFpgaLoadStatus));
	add(new Cosmos::CapDriverSCallback<CmiDriver,Factory>(tLoadCpi, this, &CmiDriver::loadCpi, NULL));
	add(new Cosmos::CapDriverSCallback<CmiDriver,Factory>(tTrigCpi, this, &CmiDriver::triggerCpiLoad, NULL));
	add(new Cosmos::CapDriverSCallback<CmiDriver,Factory>(tReloadSlots, this, &CmiDriver::setFpgaReload, NULL));

    InstrRevisionInfo *genCpi(InstrRevisionInfo::findInstr("GenericCPI"));
    if (genCpi) { // For each unique generic CPI type, create a SetSlotXXX token type and register it.
        std::set<std::string> genCpis(genCpi->getFpgas());
        for(std::set<std::string>::const_iterator itr(genCpis.begin()), etr(genCpis.end()); itr != etr; ++itr) {
            _genCpiToks.push_back(new Cosmos::CapImpl::CallbackToken((_setSlot+*itr).c_str(),
                                                                     ("Set CPI in slot(s) to "+*itr+" type").c_str()));
            add(new Cosmos::CapDriverSCallback<CmiDriver,Factory>(*_genCpiToks.back(), this, &CmiDriver::setSlotCpiType, NULL));
        }
    }

	add(new Cosmos::CapDriverSCallback<CmiDriver,Factory>(tLoadPlugin, this, &CmiDriver::loadPlugin, NULL));

	add(new Cosmos::CapDriverSCallback<CmiDriver,Factory>(tLoadFpgaSlots, this, &CmiDriver::loadFpgaSlots, NULL));
	add(new Cosmos::CapDriverSCallback<CmiDriver,Factory>(tLoadInstrCpi, this, &CmiDriver::loadInstrCpi, NULL));
	add(new Cosmos::CapDriverBCallback<CmiDriver,Factory>(tWaitForDone, this, NULL, &CmiDriver::waitFpgaDone));
	add(new Cosmos::CapDriverBCallback<CmiDriver,Factory>(tGetReboot, this, NULL, &CmiDriver::getReboot));

	add(new Cosmos::CapDriverSCallback<CmiDriver,Factory>(tFrcCfg,this,&CmiDriver::forceCfg,NULL));

	add(new Cosmos::CapDriverBCallback<CmiDriver,Factory>(tDisableDlg, this, NULL, &CmiDriver::getDisDlg));
	std::cout<<" CmiCapConnection registered."<<std::endl;
}

CmiDriver::Factory::~Factory()
{
}

CdbInstrInfo::Factory::Factory():
    CapFactory(CdbInstr_CapAreaName)
{
	add(new Cosmos::CapDriverSCallback<CdbInstrInfo,Factory>(tName,    this, &CdbInstrInfo::setName,&CdbInstrInfo::getName,0,&CdbInstrInfo::getNames));
	add(new Cosmos::CapDriverSCallback<CdbInstrInfo,Factory>(tFpga,    this, &CdbInstrInfo::setFpga,&CdbInstrInfo::getFpga,0,&CdbInstrInfo::getFpgas));
	add(new Cosmos::CapDriverSCallback<CdbInstrInfo,Factory>(tDisplay, this, &CdbInstrInfo::doDisplay,&CdbInstrInfo::getDisplay));
    add(new Cosmos::CapDriverICallback<CdbInstrInfo,Factory>(tNumIdx,  this, 0, &CdbInstrInfo::getNumRevs));
	add(new Cosmos::CapDriverICallback<CdbInstrInfo,Factory>(tRevIdx,  this, &CdbInstrInfo::setIndex,0));
    add(new Cosmos::CapDriverSCallback<CdbInstrInfo,Factory>(tCdbImage,this, 0, &CdbInstrInfo::getVal, 0, &CdbInstrInfo::getVals));
    add(new Cosmos::CapDriverSCallback<CdbInstrInfo,Factory>(tCdbFpgaR,this, 0, &CdbInstrInfo::getVal, 0, &CdbInstrInfo::getVals));
    add(new Cosmos::CapDriverSCallback<CdbInstrInfo,Factory>(tCdbSwMin,this, 0, &CdbInstrInfo::getVal, 0, &CdbInstrInfo::getVals));
    add(new Cosmos::CapDriverSCallback<CdbInstrInfo,Factory>(tCdbSwMax,this, 0, &CdbInstrInfo::getVal, 0, &CdbInstrInfo::getVals));
    add(new Cosmos::CapDriverSCallback<CdbInstrInfo,Factory>(tCdbHwStr,this, 0, &CdbInstrInfo::getVal, 0, &CdbInstrInfo::getVals));
    add(new Cosmos::CapDriverSCallback<CdbInstrInfo,Factory>(tCdbHwEnd,this, 0, &CdbInstrInfo::getVal, 0, &CdbInstrInfo::getVals));
    add(new Cosmos::CapDriverSCallback<CdbInstrInfo,Factory>(tCdbBrdRv,this, 0, &CdbInstrInfo::getVal, 0, &CdbInstrInfo::getVals));
    add(new Cosmos::CapDriverSCallback<CdbInstrInfo,Factory>(tCdbIType,this, 0, &CdbInstrInfo::getVal, 0, &CdbInstrInfo::getVals));
}

//--------------------------------------------------------------------------------------------
const Cosmos::CapImpl::DriverDesc &CmiDriver::Factory::getDescription() const
{
	return _myDescription; 
}

void CmiDriver::Factory::doInit(Cosmos::CapContext &cCxt)
{
}

void CmiDriver::Factory::doReset(Cosmos::CapContext &cCxt)
{
}

CmiDriver *CmiDriver::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	CmiDriver *dvr = static_cast<CmiDriver*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new CmiDriver(*this));
	return dvr;
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
CmiDriver::CmiDriver(Factory &parent):
	CapDriver(parent)
{
	_loadQues = loadUnknown;
	_reboot = false;
	// Accumulate all unconfig modules into our table.
	for(Cosmos::Silo::Map::const_iterator itr(Core::TesterBus::InstrConfigurator::getSilo().begin()),
			etr(Core::TesterBus::InstrConfigurator::getSilo().end()); itr != etr; ++itr) { 
		Core::TesterBus::InstrConfigurator *cfgr(static_cast<Core::TesterBus::InstrConfigurator*>(itr->second));
		const Core::TesterBus::InstrConfigurator::ModuleMap &umods(cfgr->getUnconfiguredModules());
		for(Core::TesterBus::InstrConfigurator::ModuleMap::const_iterator sitr(umods.begin()); sitr != umods.end(); ++sitr)
			_unconfigMods[sitr->first] = UcfgModule(sitr->second, cfgr);
	}
}

CmiDriver::~CmiDriver()
{
	getMyFactory().teeLog().delBuffer(&_coutBuffer);
	std::cout << "Closing CmiDriver" << std::endl;
}

CmiDriver::Factory &CmiDriver::getMyFactory() const
{
	return static_cast<Factory&>(getParent());
}

//--------------------------------------------------------------------------------------------
void CmiDriver::setSwRev(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool)
{
	// Set the current working software revision for subsequent operations
	getMyFactory().setSwRev(sVal);
}

void CmiDriver::getSwRev(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
	sVal = getMyFactory().getSwRev();
}

//--------------------------------------------------------------------------------------------
// Set/get the working instrument type for subsequent operations
void CmiDriver::setFpgaReload(const Cosmos::Token &token, const std::string &slots, Cosmos::CapContext &ccxt, bool)
{
	_slotsToReLoad = slots;
}

void CmiDriver::getFpgaDone(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = true;
	for(unsigned i(0); i < _loadThreadList.size(); ++i) {
		ThreadFpgaLoader *ldr(_loadThreadList[i]);
		if ((ldr != 0) && ldr->isRunning()) {
			val = false;
			return;
		}
	}
}

void CmiDriver::waitFpgaDone(const Cosmos::Token &token, bool &chgFlg, Cosmos::CapContext&)
{
	chgFlg = false; // 
	while(!_loadThreadList.empty()) {
		ThreadFpgaLoader *ldr(_loadThreadList.back());
		if (ldr != 0) {
			ldr->waitForDone(0x80000000/1000); // Wait for 35 minutes
			_reboot |= ldr -> getReboot();
			if (ldr->getLoadStatus() != Core::Instrument::NoChange)
				chgFlg = true;
		}
		_loadThreadList.pop_back(); // Dereference thread we are done with it.
	}
}

void CmiDriver::getReboot(const Cosmos::Token &token, bool &reBoot, Cosmos::CapContext&)
{
	reBoot = _reboot;
}

void CmiDriver::getFpgaLoadStatus(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
	sVal = "";
	for(unsigned i(0); i < _loadThreadList.size(); ++i) {
		ThreadFpgaLoader *ldr(_loadThreadList[i]);
		if (ldr != 0) {
			if (ldr -> isRunning()) {
				sVal += "Running: slot " + _iToStr(ldr -> getSlot());
			}
			if (ldr -> hasException()) {
				sVal += "Exception occurred loading FPGA for slot " + _iToStr(ldr -> getSlot()) + "\n" + 
					(ldr -> hasUnknownException() ? "Unknown Exception" : 
					 ldr -> getBaseException() ? ldr -> getBaseException() -> what() :
					 ldr -> getStdExceptionString());
			}
		}
	}
}

void CmiDriver::getMessages(const Cosmos::Token &token, std::string &sVal, Cosmos::CapContext &ccxt)
{
	getMyFactory().teeLog().getBuffer(&_coutBuffer, sVal);
}

void CmiDriver::setMessages(const Cosmos::Token &token, const std::string &sVal, Cosmos::CapContext &ccxt, bool)
{
	if (sVal == "-")
		getMyFactory().teeLog().addBuffer(&_coutBuffer);
	else
		getMyFactory().teeLog().delBuffer(&_coutBuffer);
}

//-----------------------------------------------------------------------------
void CmiDriver::simReset(const Cosmos::Token &t, Cosmos::CapContext &cxt)
{
    std::cout<<" CmiCapDriver: performing instrument reset"<<std::endl;	

	Core::TesterBusIf().powerOnReset(); // This assures drivers get refreshed.
	Core::HWContext hwc;
	Core::Resource allRsrcs("AllSystemResources");
	for(Core::InstrTypeRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(hwc, *rItr);
		Core::Instrument &instr(rItr.getInstrument());
		instr.hwConfig(hwc, Core::InstrumentConfig::Update); // Trigger FPGA rev updates.
	}
}

void CmiDriver::chkThreadStatus() 
{
	for(unsigned i(0); i < _loadThreadList.size(); ++i) {
		ThreadFpgaLoader *ldr(_loadThreadList[i]);
		if ((ldr != 0) && ldr -> isRunning())
			COSMOS_THROW(Cosmos::RuntimeError, 
						 "CmiDriver::loadFpga, Previous FPGA load process not complete.", "");
	}
}

void CmiDriver::loadFpga(const Cosmos::Token &t, Cosmos::CapContext &cxt)
{
	loadFpgaSlots(t, "0-255", cxt, false);
}

//-----------------------------------------------------------------------------
void CmiDriver::loadFpgaSlots(const Cosmos::Token &token, const std::string &slots, Cosmos::CapContext&, bool)
{
	chkThreadStatus(); // Throws exception if not idle.

	Cosmos::BitMask maskSlots(slots);
	Core::TesterBus::InstrumentTable &iTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
	Cosmos::BitMask instrSlots = iTbl.getAllSlots() & maskSlots; // First look for valid instruments, we can reload existing instruments
	std::string failedFpgaNames;
	std::string thrMode;
	Cosmos::EnvAccess::getStr(thrMode,"PHX_FPGALOAD_MODE");
	std::vector<Core::Instrument*> instrLoadList;
	for(Cosmos::BitMask::iterator slot(instrSlots.begin()); !slot.atEnd(); ++slot) { // Loop through all slots
		Core::Instrument *instr(iTbl.getInstrument(*slot));
		if (instr) {
			instrLoadList.push_back(instr);
			if (thrMode != "SINGLE") {
				_loadThreadList.push_back(new ThreadFpgaLoader(instrLoadList, getMyFactory().getSwRev(), _slotsToReLoad, 0));
				instrLoadList.clear();
			}
		}
	}
	if (!instrLoadList.empty())
		_loadThreadList.push_back(new ThreadFpgaLoader(instrLoadList, getMyFactory().getSwRev(), _slotsToReLoad, 0));
}

void CmiDriver::getDisDlg(const Cosmos::Token &token, bool &disDlg, Cosmos::CapContext &)
{
  disDlg = getMyFactory().isDlgDisabled();
}

namespace {
    bool updateBusFpgaImage(Core::HWContext &hwc, const std::string &fpgaName,
                            const std::string &swRev, Core::Fpga *fpga) {
        const CmiCdb::SWFpgaRevision *image;
        const CmiCdb::InstrRevisionInfo *instrInfo(CmiCdb::InstrRevisionInfo::findInstr(fpga->getParentModule()->getName())); 
        if (!instrInfo) return false;

        // If image override is set, use ForcedCpi fpga name rather than selected version.
        // ** For engineeing usage only. Under normal conditions fpgaiter knows its name.
        static bool imageOverride(Cosmos::EnvAccess::getInt("CMI_CPI_IMAGE_OVERRIDE", 0));
        image = instrInfo->findImage((imageOverride?0:fpga), fpgaName, swRev, "0", "", Core::Fpga::loadType);
        if (!image) return false;

        std::string ipath(image->imagePath());
        if (!ipath.empty()) {
            size_t loc = ipath.find("$CUSTOMER_DIR");
            if(loc != std::string::npos) {
                ipath.replace(loc, std::string("$CUSTOMER_DIR").length(), Cosmos::FileUtil::getArchPath());
            }
            if (ipath[0] != '/') {
                ipath.insert(0,"/"); // Relative path
                ipath.insert(0,Cosmos::FileUtil::getArchPath()); // Generic CPI can only be based on top level SW installation directory
            }
        }
        fpga->setNewImageInfo(hwc, ipath, image->revNum());
        return true;
    }
}

// load CPI FPGA into slots
// Load the EEPROM based bus modules. Only those with bits set in their slotmask are loaded
void CmiDriver::loadBusModules(const UnconfigMap &busTbl, Cosmos::BitMask &slotsToLoad)
{
	chkThreadStatus(); // Throws exception if not idle.
    const std::string swRev(getMyFactory().getSwRev());
	Core::FpgaList todoList, errList; // Setup lists for working with the FPGA's. todoList is list of all FPGA's to consider
	// errList is FPGA's that did not load
	Core::HWContext hwc;
	Core::TesterBus::InstrumentTable &iTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
	Cosmos::BitMask instrSlots = slotsToLoad & iTbl.getAllSlots(); // First look for valid instruments, we can reload existing instruments
	for(Cosmos::BitMask::iterator slot(instrSlots.begin()); !slot.atEnd(); ++slot) {
		Core::Instrument *instr(iTbl.getInstrument(*slot));
		if (instr) {
			Core::Resource instrRsrc(instr->getRsrcId());
			Core::HWContext::ResourcePusher pusher(hwc, instrRsrc);
			Core::FpgaList modFpgaList(instr->getBus().getFpgaList());

			//hwc.getCOut()<<"Instrument module with ID = " << instr -> getBus().getName() << ":" << instr -> getBus().getVRev() << std::endl;
			for(Core::FpgaList::const_iterator fpgaIter(modFpgaList.begin()),
					etr(modFpgaList.end()); fpgaIter != etr; ++fpgaIter) {
				Core::Fpga *fpga(*fpgaIter);
				std::string fpgaName(fpga->getName());
				// Let user select the Cpitype when the bus module is a generic CPI and the FPGA type is simply "CPI".
				if (fpga->getParentModule()->getName() == "GenericCPI") {
                    if (_forceCpi[*slot] && (fpgaName == "CPI")) 
                        fpgaName = _cpiSlotMap[*slot];
                    updateBusFpgaImage(hwc, fpgaName, swRev, fpga);
                }
                else if ((fpga->expectDesignRev() & 0xFF0000) != (fpga->getDesignRev() & 0xFF0000)) {
					if (_loadQues == loadUnknown) {
						if (!getMyFactory().isServer() && !getMyFactory().isDlgDisabled() &&
							!CmiService::doUserQuery("New bus FPGA images detected, programming takes up to 10 minutes,\nmust not be interrupted, and a workstation reboot is required.\nDo you wish to proceed?",
                                                     "cmiService Reboot Alert", true, false))
							_loadQues = loadNo;
						else {
							_loadQues = loadYes;
							_reboot = true;
						}
					}
				}

				if (!_slotsToReLoad[*slot] && !fpga->alwaysReload() && fpga->isLoaded(hwc)) {
					hwc.getCOut()<<"// Skipping already loaded FPGA: "<<fpga->getName()
								 << " Rev: "
								 << (fpga -> getDesignRev() & 0xFF0000) / 0x10000 << "."
								 << (fpga -> getDesignRev() & 0xFF00) / 0x100 << "."
								 << (fpga -> getDesignRev() & 0xFF)
								 << " (0x" << std::hex << std::setfill('0') << std::setw(6)
								 << fpga -> getDesignRev() << ")" << std::dec
								 <<" in "<<fpga->instrInfo().getPathName()<< std::endl;
				}
				else {
					if (_loadQues == loadUnknown) {
						if (!getMyFactory().isServer() && !getMyFactory().isDlgDisabled() &&
							!CmiService::doUserQuery("Reprogramming the bus FPGA takes up to 10 minutes and must not be interrupted.\n Do you wish to proceed?",
                                                     "cmiService bus FPGA load alert", true, false)) {
							_loadQues = loadNo;
						}
						else
							_loadQues = loadYes;
					}


					if (_loadQues == loadYes)
						todoList.push_back(fpga); // Add each FPGA to the todoList
					else
						hwc.getCOut()<<"// Skipping bus FPGA load in "<<fpga->instrInfo().getPathName() 
									 <<" at user request."<<std::endl;
				}
			}
		}
	}

	UnconfigMap::const_iterator busIter(busTbl.begin());
	for(;busIter != busTbl.end();busIter++) { // Iterate through all the modules to build the list
		int slotId(busIter -> first);
		if (slotsToLoad[slotId]) {
			Core::FpgaList modFpgaList(busIter->second.first->getFpgaList());
			Core::FpgaList::const_iterator fpgaIter(modFpgaList.begin());
			for(;fpgaIter != modFpgaList.end();fpgaIter++) {
                Core::Fpga *fpga(*fpgaIter);
				std::string fpgaName(fpga->getName());
				// If the bus module is a generic CPI, and the FPGA type is simply "CPI", then we don't know the type, user must specify
				if (_forceCpi[slotId] || (fpga->getParentModule()->getName() == "GenericCPI" && fpgaName == "CPI"))
                    fpgaName = _cpiSlotMap[slotId]; // Provide manufacturing defined name.

                if (updateBusFpgaImage(hwc, fpgaName, swRev, fpga))
					todoList.push_back(fpga); // Add FPGA to the todoList
			}
		}
	}
	_loadThreadList.push_back(new ThreadFpgaLoader(todoList, swRev, _slotsToReLoad,0));
}

void CmiDriver::triggerCpiLoad(const Cosmos::Token&, const std::string &slots, Cosmos::CapContext &cxt, bool)
{
	// ToDo: Prior to programming the bus modules, set the FPGA image path based on the current SW version
	Core::TesterBus::InstrumentTable &iTbl = Core::TesterBus::InstrumentTable::getInstrumentTable();
	Core::HWContext &hwc(Core::TesterBusCap::getHWC(cxt));
	Cosmos::BitMask slotsToLoad(slots);
	Core::FpgaList todoList, errList; // Setup lists for working with the FPGA's. todoList is list of all FPGA's to consider
	// errList is FPGA's that did not load
	for(Cosmos::BitMask::iterator slot(slotsToLoad.begin()); !slot.atEnd(); ++slot) {
		Core::Instrument *instr(iTbl.getInstrument(*slot));
		if (instr) {
			Core::Resource instrRsrc(instr->getRsrcId());
			Core::HWContext::ResourcePusher pusher(hwc, instrRsrc);
			const Core::FpgaList &fpgas(instr->getBus().getFpgaList());
			for(Core::FpgaList::const_iterator fitr(fpgas.begin()), fetr(fpgas.end()); fitr != fetr; ++fitr) {
				Core::Fpga *fpga(*fitr);
				if (fpga->getLoadAssist()) { // If there is a load assist module, then trigger it to reload the FPGA
					fpga->getLoadAssist() -> triggerLoad(hwc); 
					hwc.usDelay() |= fpga->getLoadDelay();
				}
			}
			hwc.usDelay().wait();
			instr->getBus().validId(hwc); // This assures drivers get refreshed.
		}
		else {
			UnconfigMap::const_iterator ucItr(_unconfigMods.find(*slot));
			if (ucItr != _unconfigMods.end()) {
				const Core::FpgaList &fpgas(ucItr->second.first->getFpgaList());
				for(Core::FpgaList::const_iterator fitr(fpgas.begin()), fetr(fpgas.end()); fitr != fetr; ++fitr) {
					Core::Fpga *fpga(*fitr);
					if (fpga->getLoadAssist()) { // If there is a load assist module, then trigger it to reload the FPGA
						fpga->getLoadAssist() -> triggerLoad(hwc);
						hwc.usDelay() |= fpga->getLoadDelay();
					}
				}
				hwc.usDelay().wait();
			}
		}
	}
}

void CmiDriver::loadCpi(const Cosmos::Token&, const std::string &slots, Cosmos::CapContext&, bool)
{
	// ToDo: Prior to programming the bus modules, set the FPGA image path based on the current SW version
	Cosmos::BitMask slotsToLoad(slots);
	try {
		loadBusModules(_unconfigMods, slotsToLoad);
	}
	catch (Cosmos::BaseException &err) {
		std::cout << "Err caught in programming CPI FLASH" << std::endl;
		std::cout << err.what() << std::endl;
	}
}

void CmiDriver::loadInstrCpi(const Cosmos::Token &token, const std::string &slots, Cosmos::CapContext&, bool)
{
	// ToDo: Prior to programming the bus modules, set the FPGA image path based on the current SW version
	Cosmos::BitMask slotsToLoad(slots);
	UnconfigMap blnkTbl;
    // ** This is the restart-tester / cmiService built-in config sequence for CPI's
    //  Do not try to load unconfig modules here, they are most likely unsupported instruments in the current release.
    //  Loading CPI's on unconfigured modules must be manually performed via the LoadFpga.py script.
	try {
		loadBusModules(blnkTbl, slotsToLoad);
	}
	catch (Cosmos::BaseException &err) {
		std::cout << "Err caught in programming CPI FLASH" << std::endl;
		std::cout << err.what() << std::endl;
	}
}

void CmiDriver::setSlotCpiType(const Cosmos::Token &token, const std::string &slots, Cosmos::CapContext&, bool)
{
    std::string tokName(token.c_str());
    if (tokName.size() <= _setSlot.size()) return;  // Should never happen.  Do nothing to prevent crash

    std::string cpiName(tokName.substr(_setSlot.size()));
	Cosmos::BitMask slist(slots);
	_forceCpi += slist;
    for(Cosmos::BitMask::iterator itr(slist.begin()); !itr.atEnd(); ++itr)
        _cpiSlotMap[*itr] = cpiName;
}

void CmiDriver::loadPlugin(const Cosmos::Token &token, const std::string &plugin, Cosmos::CapContext&, bool)
{
	Cosmos::Silo::Manager::loadOnePlugin("hw/optional/" + Core::TesterBusIf().getSystemConfiguratorName() + "/lib" + plugin + ".so");
}

void CmiDriver::forceCfg(const Cosmos::Token &token, const std::string&, Cosmos::CapContext &cxt, bool)
{
	Core::HWContext &hwc(Core::TesterBusCap::getHWC(cxt));
	for(Core::InstrTypeRsrcIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher push(hwc, *rItr);
		Core::Instrument &instr(rItr.getInstrument());
		std::cout<<" Instr config Update: "<<instr.getName()<<std::endl;
		instr.hwConfig(hwc, Core::InstrumentConfig::Update); // Trigger FPGA rev updates.
	}
}

//-----------------------------------------------------------------------------
