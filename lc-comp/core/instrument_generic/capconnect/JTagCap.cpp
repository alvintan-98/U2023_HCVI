/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "JTagCap.h" // Assure can compile standalone.
#include "instrument_generic/jtag/JTagMaster.h"
#include "instrument_generic/jtag/JTagSvfParser.h"
#include "testerbus/capconnect/TesterBusCap.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include <vector>
#include <string>

using namespace LTXC;
using Core::InstrGeneric::Cap::JTagPortCap;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _jtagCapPath  ("InstrGeneric.JTag");

	Cosmos::CapImpl::DriverDesc _jtagDescription("\
InstrGeneric::JTag:  Provides access to an Instrument JTagPort.\n\
NOTE:: Scan access is not thread-locked.");

	enum PortFlags { MaintainLock=1, DoRdScan=2 };
	Cosmos::TokenCodeSet cPortCmds;	// CodeSet for Scan accessFlags
	const Cosmos::TokenCode _cMLck("MaintainLock", 0,cPortCmds,"=MaintainLock between transactions");
	const Cosmos::TokenCode _cULck("UnLock",       1,cPortCmds,"=UnlockPort");
	const Cosmos::TokenCode _cDoRd("EnableRead",   2,cPortCmds,"=Enable read on next scan, auto resets");
	const Cosmos::TokenCode _cDisb("Disable",      3,cPortCmds,"=Disable port (includes Unlock)");

	Cosmos::TokenCodeSet cJTagStates;	// CodeSet for JTagStates
	const Cosmos::TokenCode _cResetSt("Reset",    Core::JTagAccess::Reset,    cJTagStates);
	const Cosmos::TokenCode _cIdleSt ("Idle",     Core::JTagAccess::Idle,     cJTagStates);
	const Cosmos::TokenCode _cDRSelSt("DRSelect", Core::JTagAccess::DRSelect, cJTagStates);
	const Cosmos::TokenCode _cDRCapSt("DRCapture",Core::JTagAccess::DRCapture,cJTagStates);
	const Cosmos::TokenCode _cDRSftSt("DRShift",  Core::JTagAccess::DRShift,  cJTagStates);
	const Cosmos::TokenCode _cDREx1St("DRExit1",  Core::JTagAccess::DRExit1,  cJTagStates);
	const Cosmos::TokenCode _cDRPasSt("DRPause",  Core::JTagAccess::DRPause,  cJTagStates);
	const Cosmos::TokenCode _cDREx2St("DRExit2",  Core::JTagAccess::DRExit2,  cJTagStates);
	const Cosmos::TokenCode _cDRUpdSt("DRUpdate", Core::JTagAccess::DRUpdate, cJTagStates);
	const Cosmos::TokenCode _cIRSelSt("IRSelect", Core::JTagAccess::IRSelect, cJTagStates);
	const Cosmos::TokenCode _cIRCapSt("IRCapture",Core::JTagAccess::IRCapture,cJTagStates);
	const Cosmos::TokenCode _cIRSftSt("IRShift",  Core::JTagAccess::IRShift,  cJTagStates);
	const Cosmos::TokenCode _cIREx1St("IRExit1",  Core::JTagAccess::IRExit1,  cJTagStates);
	const Cosmos::TokenCode _cIRPasSt("IRPause",  Core::JTagAccess::IRPause,  cJTagStates);
	const Cosmos::TokenCode _cIREx2St("IRExit2",  Core::JTagAccess::IRExit2,  cJTagStates);
	const Cosmos::TokenCode _cIRUpdSt("IRUpdate", Core::JTagAccess::IRUpdate, cJTagStates);

	Cosmos::CapImpl::CallbackToken tName ("Name",    "JTagPort name");
	Cosmos::CapImpl::CallbackToken tPath ("Path",    "Parent instrument/module (resource) name");

	Cosmos::CapImpl::CallbackToken tExist("Exist",   "PortHW exists and is usable");
	Cosmos::CapImpl::CallbackToken tHasEr("HasErr",  "Return error status of last transaction");

	Cosmos::CapImpl::CallbackToken tSpeed("Speed",   "Speed in MHz");
	Cosmos::CapImpl::CallbackToken tState("State",   "Move to JTag state");

	Cosmos::CapImpl::CallbackToken tHIPad("HIRpad",  "Header Instruction pad");
	Cosmos::CapImpl::CallbackToken tTIPad("TIRpad",  "Trailer Instruction pad");
	Cosmos::CapImpl::CallbackToken tHDPad("HDRpad",  "Header Data pad");
	Cosmos::CapImpl::CallbackToken tTDPad("TDRpad",  "Trailer Data pad");

	Cosmos::CapImpl::CallbackToken tPortC("Command", cPortCmds.list("JTag port commands: ",true).c_str());
	Cosmos::CapImpl::CallbackToken tScanL("ScanLen",  "JTag scan data length");
	Cosmos::CapImpl::CallbackToken tScan ("Scan",     "Scan data: Write/Read(if enabled)");

	Cosmos::CapImpl::CallbackToken tDevS ("Device",   "Select device to load, <>= whole chain (default)");
	Cosmos::CapImpl::CallbackToken tDVald("DevValid", "Selected Device is valid (can be seen in jtagChain)");
	Cosmos::CapImpl::CallbackToken tIStat("IStatus",  "Retrieve device IStatus value");
	Cosmos::CapImpl::CallbackToken tILen ("InstLen",  "Device Instruction lenght");
	Cosmos::CapImpl::CallbackToken tICDId("ICodeDevId",  "Device InstrCode to read DevId");
	Cosmos::CapImpl::CallbackToken tICUCd("ICodeUsrCode","Device InstrCode to read UserCode");
	Cosmos::CapImpl::CallbackToken tLoad ("LoadSvf",  "Load Svf to selected device. GetS returns error status.");
	Cosmos::CapImpl::CallbackToken tSvFil("SvfFile", "Svf file used for load. Clears error status when set");

	// Instanciate (register) our factories.
	JTagPortCap::Factory     _jtagFactory;
}

//-----------------------------------------------------------------------------
JTagPortCap::Factory::Factory(): CapFactory(_jtagCapPath.str())
{
	if (this != &_jtagFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrGeneric::CapFactory(JTagPort) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverSCallback<JTagPortCap,JTagPortCap::Factory>(tName,this,0,&JTagPortCap::getName));
	add(new Cosmos::CapDriverSCallback<JTagPortCap,JTagPortCap::Factory>(tPath,this,0,&JTagPortCap::getPath));

	add(new Cosmos::CapDriverBCallback<JTagPortCap,JTagPortCap::Factory>(tExist,this,0,&JTagPortCap::doesExist));

	Cosmos::CapDriverAnyCallback<JTagPortCap,JTagPortCap::Factory> *errCb;
	add(errCb = new Cosmos::CapDriverAnyCallback<JTagPortCap,JTagPortCap::Factory>(tHasEr,this));
	errCb->addB(0,&JTagPortCap::hasErr);
	errCb->addS(0,&JTagPortCap::errStr);

	add(new Cosmos::CapDriverICallback<JTagPortCap,JTagPortCap::Factory>(tSpeed,this,&JTagPortCap::setSpeed,&JTagPortCap::getSpeed));
	add(new Cosmos::CapDriverSCallback<JTagPortCap,JTagPortCap::Factory>(tState,this,&JTagPortCap::setState,&JTagPortCap::getState));

	add(new Cosmos::CapDriverSCallback<JTagPortCap,JTagPortCap::Factory>(tPortC,this,&JTagPortCap::portCmds,0));
	add(new Cosmos::CapDriverICallback<JTagPortCap,JTagPortCap::Factory>(tScanL,this,&JTagPortCap::scanLen,0));
	add(new Cosmos::CapDriverOCallback<JTagPortCap,JTagPortCap::Factory>(tScan ,this,0,0,&JTagPortCap::doScan,&JTagPortCap::rdRslts));

	Cosmos::CapDriverAnyCallback<JTagPortCap,JTagPortCap::Factory> *padCb;
	add(padCb = new Cosmos::CapDriverAnyCallback<JTagPortCap,JTagPortCap::Factory>(tHIPad,this));
	padCb->addI(&JTagPortCap::padLen,&JTagPortCap::getPad);
	padCb->addO(0,0,&JTagPortCap::padData,0);

	add(padCb = new Cosmos::CapDriverAnyCallback<JTagPortCap,JTagPortCap::Factory>(tTIPad,this));
	padCb->addI(&JTagPortCap::padLen,&JTagPortCap::getPad);
	padCb->addO(0,0,&JTagPortCap::padData,0);

	add(padCb = new Cosmos::CapDriverAnyCallback<JTagPortCap,JTagPortCap::Factory>(tHDPad,this));
	padCb->addI(&JTagPortCap::padLen,&JTagPortCap::getPad);
	padCb->addO(0,0,&JTagPortCap::padData,0);

	add(padCb = new Cosmos::CapDriverAnyCallback<JTagPortCap,JTagPortCap::Factory>(tTDPad,this));
	padCb->addI(&JTagPortCap::padLen,&JTagPortCap::getPad);
	padCb->addO(0,0,&JTagPortCap::padData,0);


	Cosmos::CapDriverAnyCallback<JTagPortCap,JTagPortCap::Factory> *devCb;
	add(devCb = new Cosmos::CapDriverAnyCallback<JTagPortCap,JTagPortCap::Factory>(tDevS,this));
	devCb->addI(&JTagPortCap::selDev,&JTagPortCap::getDev);
	devCb->addS(&JTagPortCap::selDev,&JTagPortCap::getDev,0,&JTagPortCap::getDevs);

	add(new Cosmos::CapDriverBCallback<JTagPortCap,JTagPortCap::Factory>(tDVald,this,0,&JTagPortCap::devValid));
	add(new Cosmos::CapDriverICallback<JTagPortCap,JTagPortCap::Factory>(tIStat,this,0,&JTagPortCap::getIStat));
	add(new Cosmos::CapDriverICallback<JTagPortCap,JTagPortCap::Factory>(tILen ,this,0,&JTagPortCap::getILen));
	add(new Cosmos::CapDriverICallback<JTagPortCap,JTagPortCap::Factory>(tICDId,this,0,&JTagPortCap::getICDId));
	add(new Cosmos::CapDriverICallback<JTagPortCap,JTagPortCap::Factory>(tICUCd,this,0,&JTagPortCap::getICUCd));

	add(new Cosmos::CapDriverSCallback<JTagPortCap,JTagPortCap::Factory>(tSvFil,this,&JTagPortCap::setSvf,&JTagPortCap::getSvf));
    
	Cosmos::CapDriverAnyCallback<JTagPortCap,JTagPortCap::Factory> *svfCb;
	add(svfCb = new Cosmos::CapDriverAnyCallback<JTagPortCap,JTagPortCap::Factory>(tLoad,this));
	svfCb->addB(0,&JTagPortCap::loadSvf);
    svfCb->addS(&JTagPortCap::loadSvf,&JTagPortCap::loadStat);
}

JTagPortCap::Factory::~Factory()
{
}

void JTagPortCap::Factory::doInit(Cosmos::CapContext&)
{
}

void JTagPortCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &JTagPortCap::Factory::getDescription() const 
{
	return _jtagDescription;
}

JTagPortCap *JTagPortCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	JTagPortCap *dvr(static_cast<JTagPortCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" JTagPort not available"), 
					  "Area must be obtained from an Instrument object");
}

const Cosmos::CapRoute::Node *JTagPortCap::Factory::stuff(Cosmos::CapContext &cxt, Core::JTagPort &jp)
{
	cxt.setDriver(&_jtagFactory, new JTagPortCap(jp));
	return _jtagFactory.getRouteNode(_jtagCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
JTagPortCap::JTagPortCap(Core::JTagPort &jp):
	CapDriver(_jtagFactory), _jtag(jp), _selectedDev(0),
	_active(false), _lock(0),
	_hiPad(0), _tiPad(0), _hdPad(0), _tdPad(0), 
	_reqSpeed(1), _scanLen(0), _portFlgs(0), _currState(-1)
{
}

JTagPortCap::~JTagPortCap()
{
	if (_lock)
		delete _lock;
}

//-----------------------------------------------------------------------------
void JTagPortCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _jtag.name();
}

void JTagPortCap::getPath(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	val = TesterBusCap::getHWC(cxt).getResource().getName();
}

void JTagPortCap::doesExist(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	val = _jtag.isValid();
}

void JTagPortCap::hasErr(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	val = _jtag.hasError(TesterBusCap::getHWC(cxt));
}

void JTagPortCap::errStr(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	std::string str;
	_jtag.hasError(TesterBusCap::getHWC(cxt),&str);
	val = str;
}

void JTagPortCap::setSpeed(const Cosmos::Token&, int val,  Cosmos::CapContext&, bool) 
{
	_reqSpeed = val;
}

void JTagPortCap::getSpeed(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _reqSpeed;
}

void JTagPortCap::padLen (const Cosmos::Token &tok, int val,  Cosmos::CapContext&, bool)
{
	if (tok == tHIPad) _hiPad = val, _hir.clear();
	if (tok == tTIPad) _tiPad = val, _tir.clear();
	if (tok == tHDPad) _hdPad = val, _hdr.clear();
	if (tok == tTDPad) _tdPad = val, _tdr.clear();
}

void JTagPortCap::getPad (const Cosmos::Token &tok, int &val,  Cosmos::CapContext&)
{
	if (tok == tHIPad) val = _hiPad;
	if (tok == tTIPad) val = _tiPad;
	if (tok == tHDPad) val = _hdPad;
	if (tok == tTDPad) val = _tdPad;
}

void JTagPortCap::_setPad(int plen, Cosmos::ArrayOfOctet &pad, const Cosmos::ConstArrayOfOctet &arr)
{
	if (arr.size() < plen/8) pad.clear(); // If not enough data, clear pad data to default.
	else pad = arr; // Set pad to given data.
}

void JTagPortCap::padData(const Cosmos::Token &tok, const Cosmos::ConstArrayOfOctet &arr, int,int, Cosmos::CapContext&, bool)
{
	if (tok == tHIPad) _setPad(_hiPad, _hir, arr);
	if (tok == tTIPad) _setPad(_tiPad, _tir, arr);
	if (tok == tHDPad) _setPad(_hdPad, _hdr, arr);
	if (tok == tTDPad) _setPad(_tdPad, _tdr, arr);
}

//--------------------------------------------------------------------------------------------		
void JTagPortCap::scanLen(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	_scanLen = val;
}

void JTagPortCap::rdRslts (const Cosmos::Token&, Cosmos::ArrayOfOctet &arr, int,int, Cosmos::CapContext&)
{
	arr = _rdRslt;
}

void JTagPortCap::getState(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	const Cosmos::TokenCode *tcode(cJTagStates.find(_currState));
	val = (!tcode) ? "Unknown" : tcode->name();
}

//--------------------------------------------------------------------------------------------		
void JTagPortCap::_accessPort(Core::HWContext &hwc, bool openFlg)
{
	if (openFlg) {
		if (!_lock)  // Assure locked before we access port.
			_lock = new Cosmos::Mutex::Lock(_jtag.getMutex());

		if (!_active) {
			_active = true;
			_jtag.init(hwc);
			_reqSpeed = _jtag.setSpeed(hwc, _reqSpeed);
		}
	}
	else if (_lock && !(_portFlgs & MaintainLock)) {
		Cosmos::Mutex::Lock *loc = _lock;
		_lock = 0;
		delete loc;
	}
}

void JTagPortCap::setState(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	const Cosmos::TokenCode *tcode(cJTagStates.find(val.c_str()));
	if (!tcode) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" JTag state not defined"), 
						  ("Request="+val+", Defined="+cJTagStates.list()));

	HWContext &hwc(TesterBusCap::getHWC(cxt));
	_accessPort(hwc, 1);
	if (_currState < 0) _currState = JTagAccess::Reset;
	_jtag.state(hwc, (JTagAccess::State) _currState, (JTagAccess::State) tcode->code());
	_currState = tcode->code();
	_accessPort(hwc, 0);
}

void JTagPortCap::portCmds(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	HWContext &hwc(TesterBusCap::getHWC(cxt));
	for(Cosmos::TokenParser tparse(val.c_str(), ","); !tparse.atEnd(); tparse.next()) {
		const Cosmos::TokenCode *cmd(cPortCmds.find(tparse));
		if (!cmd) 
			COSMOS_USER_THROW(Cosmos::RuntimeError, 
							  (cxt.getAreaName()+" Undefined command."), 
							  ("Request="+tparse.str(true)+", Commands="+cPortCmds.list()));

		if      (*cmd == _cMLck) _portFlgs |= MaintainLock;
		else if (*cmd == _cDoRd) _portFlgs |= DoRdScan;
		else if (*cmd == _cULck) {
			_portFlgs &= ~MaintainLock;
			_accessPort(hwc, 0);
		}
		else if (*cmd == _cDisb) {
			if (_active) {
				_accessPort(hwc, 1);
				_jtag.disable(hwc);
				_active = false;
			}
			_portFlgs = 0;
			_accessPort(hwc, 0);
		}
	}
}

void JTagPortCap::doScan(const Cosmos::Token&, const Cosmos::ConstArrayOfOctet& arr, 
						 int,int, Cosmos::CapContext &cxt, bool)
{
	if (_scanLen <= 0) return;
	if (_scanLen > (arr.size()*8)) {
		std::stringstream detail;
		detail<<"ScanLen("<<_scanLen<<") < AvailableBits("<<(arr.size()*8)<<")";
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Undersized scan data buffer."), detail.str());
	}
	unsigned char *rdata(0);
	if (_portFlgs & DoRdScan) {
		_rdRslt.resize((_scanLen+7)/8);
		rdata = _rdRslt.getBuffer();
	}
	else _rdRslt.clear();

	unsigned char *hpad(0), *tpad(0);
	int hshft(0), tshft(0);
    int nstat(0);
	if (_currState == JTagAccess::IRShift) {
		hshft = _hiPad; hpad = _hir.getBuffer();
		tshft = _tiPad; tpad = _tir.getBuffer();
        nstat = JTagAccess::IRExit1;
	}
	if (_currState == JTagAccess::DRShift) {
		hshft = _hdPad; hpad = _hdr.getBuffer();
		tshft = _tdPad; tpad = _tdr.getBuffer();
        nstat = JTagAccess::DRExit1;
	}

	HWContext &hwc(TesterBusCap::getHWC(cxt));
	_accessPort(hwc, 1);
	if (hpad) {
		_jtag.scan(hwc, 0, 0, hshft, hpad, 0);
		hshft = 0;
	}
	_jtag.scan(hwc, hshft, (tpad?0:tshft), _scanLen, arr.getBuffer(), rdata);
	if (tpad)
		_jtag.scan(hwc, 0, 0, tshft, tpad, 0);
    _currState = nstat;
	_accessPort(hwc, 0);	

	_portFlgs &= ~DoRdScan; // Reset read scan.
}

//--------------------------------------------------------------------------------------------		
void JTagPortCap::selDev(const Cosmos::Token&, int val, Cosmos::CapContext &cxt, bool) 
{
	if (val < 0) _selectedDev = 0; // Default to whole chain.
	else {
		const JTagChain &chain(_jtag.master().getChain(_jtag));
		if (!chain.empty() && (val < chain.size())) _selectedDev = chain[val];
		else {
			std::stringstream detail;
			detail<<_jtag.master().getName()<<"::"<<_jtag.name()<<", dev="<<val<<", size="<<chain.size();
			COSMOS_USER_THROW(Cosmos::RuntimeError, 
							  (cxt.getAreaName()+" Jtag device not available."), detail.str());
		}
	}
}

void JTagPortCap::selDev(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	if (val.empty()) _selectedDev = 0; // Default to whole chain.
	else {
		const JTagChain &chain(_jtag.master().getChain(_jtag));
		for(int i(0); i<chain.size(); ++i)
			if (val == chain[i]->getName()) {
				_selectedDev = chain[i];
				return;
			}
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+" Jtag device not found."), 
						  (_jtag.master().getName()+"::"+_jtag.name()+", Device:"+val));
	}
}

void JTagPortCap::getDev(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	val = _jtag.master().getChain(_jtag).size();
}

void JTagPortCap::getDev(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	if (_selectedDev) val = _selectedDev->getName();
	else {
		const JTagChain &chain(_jtag.master().getChain(_jtag));
		if (chain.size() > 1)   val = "WholeChain";
		else if (chain.empty()) val = "<NoDevice>";
		else val = chain[0]->getName();
	}
}

void JTagPortCap::getDevs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	const JTagChain &chain(_jtag.master().getChain(_jtag));
	arr.resize(chain.size());
	for(int i(0); i<chain.size(); ++i)
		arr[i] = chain[i]->getName();
}

void JTagPortCap::devValid(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
    val = false;
	if (_selectedDev)
        val = _selectedDev->isValid();
}

void JTagPortCap::getIStat(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	if (_selectedDev) val = _selectedDev->iStatus();
	else {
		const JTagChain &chain(_jtag.master().getChain(_jtag));
		if (chain.empty()) val = 0;
		else val = chain[0]->iStatus();
	}
}

void JTagPortCap::getILen(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
    val = 0;
	if (_selectedDev)
        for(int x(0), num(_selectedDev->getNumDev()); x < num; ++x)
            val += _selectedDev->getDevN(x)->getDevControl().instLen();
}

void JTagPortCap::getICDId(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	if (!_selectedDev) val = 0xffffffff; // Default to bypass command.
    else {
        val = 0;
        for(int x(0), offs(0), num(_selectedDev->getNumDev()); x < num; ++x) {
            const JTagDevice::DevControl &dctl(_selectedDev->getDevN(x)->getDevControl());
            val  |= (dctl.iCodeDevId() << offs);
            offs += dctl.instLen();
        }
    }
}

void JTagPortCap::getICUCd(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	if (!_selectedDev) val = 0xffffffff; // Default to bypass command.
    else {
        val = 0;
        for(int x(0), offs(0), num(_selectedDev->getNumDev()); x < num; ++x) {
            const JTagDevice::DevControl &dctl(_selectedDev->getDevN(x)->getDevControl());
            val  |= (dctl.iCodeUserCode() << offs);
            offs += dctl.instLen();
        }
    }
}

void JTagPortCap::setSvf(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	if (!Cosmos::FileUtil::fileExists(val))
		COSMOS_USER_THROW(Cosmos::RuntimeError,
						  (cxt.getAreaName()+" file does not exist"), ("File:"+val));
    _svfFile = val;
    _loadStatus.clear();
}

void JTagPortCap::getSvf(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    val = _svfFile;
}

void JTagPortCap::loadStat(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    val = _loadStatus;
}

//--------------------------------------------------------------------------------------------
namespace {
	class TeeOutput : public std::streambuf {

		Cosmos::Mutex _accessMutex; // Always protect accesses with a mutex
        std::streambuf *_coutBuf; // For original cout stream.
		std::string   &_catchStr;

		enum {BUFFER_SIZE = 1024};
		char _pbuffer[BUFFER_SIZE];

	public:
		TeeOutput(Core::HWContext &hwc, std::string &str, bool doTee):
			_accessMutex(__FILE__),
            _coutBuf(doTee?hwc.getCOut().rdbuf():0),
			_catchStr(str) {
            // Tell our parent (the std::streambuf) about our "put"
			// buffer. The put buffer, for some reason the interface
			// does not need to be told the current location within the buffer,
			// it always assumes that it is at the start of the buffer.
			setp(_pbuffer, &_pbuffer[BUFFER_SIZE]);
		}

		~TeeOutput() {
		}

		int overflow(int c) {
			Cosmos::Mutex::Lock csLock(_accessMutex);
			if (_coutBuf) _coutBuf -> sputn(_pbuffer,BUFFER_SIZE); // Output to the standard output
            _catchStr.append(_pbuffer, BUFFER_SIZE);

			if (c != std::char_traits<char>::eof()) {
				// Reset the buffer and insert the character at the start
				// (hence call setp with &_pbuffer[1] not &_pbuffer[0].
				_pbuffer[0] = c;
				setp(&_pbuffer[1], &_pbuffer[BUFFER_SIZE]);
			}
			return (c);
		}

		int sync() {
			Cosmos::Mutex::Lock csLock(_accessMutex);
			_lclSync();
			return (0);
		}

		void _lclSync() {
			int len = pptr() - _pbuffer;
			//	char *ptr = _pbuffer;

			// Make sure we have something to flush out.
			if (len > 0) {
				if (_coutBuf) _coutBuf-> sputn(_pbuffer,len); // Output to the standard output
                _catchStr.append(_pbuffer, len);
			}
			// Reset the buffer back to the start.
			setp(_pbuffer, &_pbuffer[BUFFER_SIZE]);
		}

		std::streamsize xsputn(const TeeOutput::char_type* sptr, std::streamsize nchars) {
			Cosmos::Mutex::Lock csLock(_accessMutex);
			for(std::streamsize coffs(0); coffs < nchars; ) {
				std::streamsize tomove(nchars - coffs); // amount left to move.
				int spaceavail = epptr() - pptr();
				if (tomove > spaceavail) tomove = spaceavail;
				memcpy(pptr(), &sptr[coffs], tomove);
				pbump(tomove);
				coffs += tomove;
				if (coffs < nchars)
					_lclSync();
			}
			return nchars;
		}

	private: // Disallow copies of any kind.
		TeeOutput(const TeeOutput&);
		TeeOutput &operator=(const TeeOutput&);
	};
}

bool JTagPortCap::_doLoad(Cosmos::CapContext &cxt, bool teeFlg)
{
    JTagDevChain* wholeChain(0);
    JTagDeviceList devList;
    if (_selectedDev) devList.push_back(_selectedDev);
    else {
        const JTagChain &chain(_jtag.master().getChain(_jtag));
        if (chain.empty())
            COSMOS_USER_THROW(Cosmos::RuntimeError, 
                              (cxt.getAreaName()+" Jtag device not available."), 
                              (_jtag.master().getName()+"::"+_jtag.name()+", empty chain."));
        if (chain.size() > 1) {
            wholeChain = new JTagDevChain(chain);
            devList.push_back(wholeChain);
        }
        else
            devList.push_back(chain[0]);
    }

    JTagAccess jacc(TesterBusCap::getHWC(cxt), devList);
    JTagSvfParser::Pointer doParse(new JTagSvfParser(_svfFile));
    if (!doParse->validate()) {
        if (wholeChain) delete wholeChain;
        COSMOS_USER_THROW(Cosmos::RuntimeError, 
                          (cxt.getAreaName()+" Jtag parse error."), ("File:"+_svfFile));
    }

    bool stat(false);
    Core::HWContext &hwc(TesterBusCap::getHWC(cxt));
    {
		TeeOutput teeOut(hwc, _loadStatus, teeFlg);
        std::ostream ostr(&teeOut);
        Core::HWContext::StdCOutPusher push(hwc, ostr);
        stat = doParse->load(&jacc);
    }
    if (teeFlg) hwc.getCOut().flush();
    if (wholeChain) delete wholeChain;
    return stat;
}

void JTagPortCap::loadSvf(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
    setSvf(tSvFil, val, cxt, false);
    _doLoad(cxt, true);
}

void JTagPortCap::loadSvf(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
    val = _doLoad(cxt,false);
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
