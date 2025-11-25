/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "HydTestEngine.h" // Assure can compile standalone.
#include "testerbus/capconnect/ResourceCap.h" // For access to Resource object.
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/thread_support/BasicThread.h" // For cpuUsage method.
#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>
#include <fstream>
#include <sys/resource.h>


using namespace LTXC;
using Core::TestSupport::HydTestEngine;
using Core::TestSupport::HydTestFactory;

//----------------------------------------------------------------------------------------
namespace {
	enum {
		DatalogAll        = 0x0001,
		ExitOnFail        = 0x0002,
		ResequenceOnErr   = 0x0010,
		FixedPatData      = 0x0020,
		DmaWrite          = 0x0040,
		DmaRead           = 0x0080,
		DmaBoth           = 0x00C0,
		DoWriteOnly       = 0x0100,
		DoReadOnly        = 0x0200,
		NoBackground      = 0x0400,
		RereadOnRdFail    = 0x0800,
		ReusePattern      = 0x1000,
		NoReadVerify      = 0x2000,
		InlineVerify      = 0x4000,
		LogSeqFailData    = 0x8000
	};
	//--------------------------------------------------------------
	// HydTest token codes & values: 
	Cosmos::TokenCodeSet flagTCodes;		// CodeSet for the testMode flags.
	const Cosmos::TokenCode _fDlAll ("DatalogAll",      DatalogAll,      flagTCodes);
	const Cosmos::TokenCode _fEOFl  ("ExitOnFail",      ExitOnFail,      flagTCodes);
	const Cosmos::TokenCode _fRSOE  ("ResequenceOnErr", ResequenceOnErr, flagTCodes);
	const Cosmos::TokenCode _fFPD   ("FixedPatData",    FixedPatData,    flagTCodes);
	const Cosmos::TokenCode _fDDmaW ("DmaWrite",        DmaWrite,        flagTCodes);
	const Cosmos::TokenCode _fDDmaR ("DmaRead",         DmaRead,         flagTCodes);
	const Cosmos::TokenCode _fDDmaB ("DmaOn",           DmaBoth,         flagTCodes);
	const Cosmos::TokenCode _fWOnly ("WriteOnly",       DoWriteOnly,     flagTCodes);
	const Cosmos::TokenCode _fROnly ("ReadOnly",        DoReadOnly,      flagTCodes);
	const Cosmos::TokenCode _fNoBack("NoBackground",    NoBackground,    flagTCodes);
	const Cosmos::TokenCode _fDRROF ("ReReadOnFail",    RereadOnRdFail,  flagTCodes);
	const Cosmos::TokenCode _fRUPAT ("ReusePattern",    ReusePattern,    flagTCodes);
	const Cosmos::TokenCode _fNoVrfy("NoReadVerify",    NoReadVerify,    flagTCodes);
	const Cosmos::TokenCode _fInlVfy("InLineVerify",    InlineVerify,    flagTCodes);
	const Cosmos::TokenCode _fLgSqFl("LogSeqFailData",  LogSeqFailData,  flagTCodes);
	int DefaultTestFlags(ResequenceOnErr | DmaWrite | DmaRead | RereadOnRdFail);

	//----------------------------------------------------------------------------------------
	// CAP driver registration driver description and token definitions.
	//--------------------------------
    Cosmos::CapImpl::DriverDesc myDesc("\
HydTestEngine: A test engine for used to DMA chunks of data to/from HW memory/lfsr registers.\n\
  Multiple engines can be instantiated and setup to execute in parallel (on separate)\n\
  bus segments using independent threads, facilitating a max-data-bandwidth test condition.");

	Cosmos::CapImpl::CallbackToken tRsrc   ("Resource",    "Test Resource");
    Cosmos::CapImpl::CallbackToken tRun    ("Run",         "Run the test");
    Cosmos::CapImpl::CallbackToken tClrStp ("Clear",       "Clear-out the selected Hydrants");
    Cosmos::CapImpl::CallbackToken tStats  ("Status",      "Get pass/fail status");
    Cosmos::CapImpl::CallbackToken tFCount ("FailCount",   "Get FailCount");
	Cosmos::CapImpl::CallbackToken tLogLmt ("LogLimit",    "Error LogLimit");
    Cosmos::CapImpl::CallbackToken tLoopCnt("LoopCount",   "TestRun loopCount");
    Cosmos::CapImpl::CallbackToken tRunTime("RunningTime", "TestRun time in seconds");
    Cosmos::CapImpl::CallbackToken tRandSd ("RandomSeed",  "Set the random seed");
    Cosmos::CapImpl::CallbackToken tBusChk ("BusCheck",    "Check for Bus errors on selected resources.");
	Cosmos::CapImpl::CallbackToken tOutLog ("OutputLog",   "OutputLog");
	Cosmos::CapImpl::CallbackToken tDlgAll ("DatalogAll",  "DatalogAll on/off (test-flag quick access)");
	Cosmos::CapImpl::CallbackToken tExitOnF("ExitOnFail",  "ExitOnFail on/off (test-flag quick access)");
    Cosmos::CapImpl::CallbackToken tTFlgs  ("TestFlags",   flagTCodes.list("Test control flags: ",true).c_str());
    Cosmos::CapImpl::CallbackToken tStrtHr ("StartHour",   "Start time, in hours to corrolate across tests.");
    Cosmos::CapImpl::CallbackToken tEndTime("EndTime",     "End time, in seconds, relatve to startHour");
    Cosmos::CapImpl::CallbackToken tCpuUsed("CpuUsage",    "Amount of CPU time used");
    Cosmos::CapImpl::CallbackToken tRdBytes("RdBytes",     "Number of bytes read");
    Cosmos::CapImpl::CallbackToken tWrBytes("WrBytes",     "Number of bytes written");
    Cosmos::CapImpl::CallbackToken tSSAdSd ("Select.AddrSeed",  "Set test start addr/seed for the 'to-be' selected Hydrants");
    Cosmos::CapImpl::CallbackToken tSTSize ("Select.TestSize",  "Set test block size for the 'to-be' selected hydrants");
    Cosmos::CapImpl::CallbackToken tSBuss  ("Select.BusName",   "Non-resource bus(s) to test selected Hydrant on");	
    Cosmos::CapImpl::CallbackToken tSMHyds ("Select.Hydrant",   "Select Hydrant to test, using defined addrSeed/size");	

    Cosmos::CapImpl::CallbackToken tHName ("Hydrant.Name",     "Select hydrant data to view.");
    Cosmos::CapImpl::CallbackToken tHType ("Hydrant.Type",     "Hydrant type: LFSR / Memory");
    Cosmos::CapImpl::CallbackToken tHPSize("Hydrant.PageSize", "Num 32bit words that must be accessed together");
    Cosmos::CapImpl::CallbackToken tHMSize("Hydrant.MaxSize",  "Hydrant depth in 32bit words.");

	std::string _debugFileName;
	std::set<std::string> _loggedNames; // Only log once per name.

	// Static object to force factory creation (& registration) at Dll load time.
	// NOTE:: Must be defined AFTER all dependent CallbackTokens are instanciated.
	HydTestFactory _hydTstFactory;

	//--------------------------------------------
	//--------------------------------------------
	// Debug assist methods.
	//------------------------
	// file write of captured data.
	bool writeDataFile(const std::string &name, bool exp, const Cosmos::ConstArrayOfInt &data) 
	{
		if (_debugFileName.empty()) return false;	// Not enabled.

		std::string fname(_debugFileName+"."+name);
		if (!_loggedNames.insert(fname).second)
			return false;		// Already written for this session.

		std::ofstream ostr(fname.c_str());
		if (ostr) 
			for(int i(0); i<data.size(); ) {
				ostr<<"["<<std::setw(7)<<i<<"]"<<std::hex<<std::setfill('0');
				for(int j(8); i<data.size() && --j>=0; ++i) 
					ostr<<" "<<std::setw(8)<<data[i];
				ostr<<std::dec<<std::setfill(' ')<<std::endl;
			}
		return true;
	}
	// creation and write of expect data.
	void createExpect(const std::string &name, unsigned int patSize, unsigned int sizeMask, unsigned int baseData, 
					  const Core::TestSupport::BaseHydControlReg *lfsrCtl, bool fixed)
	{
		Cosmos::ArrayOfInt expData(patSize);
		unsigned int patBase(baseData);
		unsigned int chgPoint(sizeMask+1);
		if (!fixed && (patSize > chgPoint)) {
			patBase  += (patSize-chgPoint) & ~sizeMask;
			baseData  = patBase;
			if (patSize & sizeMask) {
				baseData += chgPoint;
				chgPoint  = (patSize & sizeMask) -1;
			}
			else
				chgPoint  = sizeMask;
		}
		for(unsigned int patIdx(0); patIdx < patSize; ++patIdx) {
			expData[patIdx] = baseData;
			if (lfsrCtl) baseData = lfsrCtl->nextValue(baseData);
			else if (!fixed) {
				baseData++;
				if ((patIdx & sizeMask) == chgPoint) {
					baseData  = patBase;
					baseData |= patIdx+1 & sizeMask;
				}
			}
		}
		writeDataFile(name+".exp", true, expData);
	}
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
HydTestFactory::HydTestFactory():
    CapFactory("DiagSupport.HydrantTest")
{
	if (this != &_hydTstFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::HydTestFactory() only supports singleton existence.",
					 "Multiple existence requested");

	Cosmos::EnvAccess::getStr(_debugFileName, "HYDRANT_ERROR_FILE");

	Cosmos::CapDriverAnyCallback<HydTestEngine,HydTestFactory> *rsrcCb;
	add(rsrcCb = new Cosmos::CapDriverAnyCallback<HydTestEngine,HydTestFactory>(tRsrc,this));
	rsrcCb->addArea(&HydTestEngine::setRsrc, 0);
	rsrcCb->addS(&HydTestEngine::setRsrc, &HydTestEngine::getRsrc);

    add(new Cosmos::CapDriverInvokeCallback<HydTestEngine,HydTestFactory>(tRun,    this, &HydTestEngine::doBusSmash));
    add(new Cosmos::CapDriverInvokeCallback<HydTestEngine,HydTestFactory>(tClrStp, this, &HydTestEngine::clearSetup));
    add(new Cosmos::CapDriverBCallback<HydTestEngine,HydTestFactory>     (tStats,  this, 0, &HydTestEngine::getFailFlg));
    add(new Cosmos::CapDriverICallback<HydTestEngine,HydTestFactory>     (tFCount, this, 0, &HydTestEngine::getFailCnt));
    add(new Cosmos::CapDriverDCallback<HydTestEngine,HydTestFactory>     (tStrtHr, this, 0, &HydTestEngine::getStrtHr));
    add(new Cosmos::CapDriverDCallback<HydTestEngine,HydTestFactory>     (tEndTime,this, 0, &HydTestEngine::getEndTime));
    add(new Cosmos::CapDriverDCallback<HydTestEngine,HydTestFactory>     (tCpuUsed,this, 0, &HydTestEngine::getCpuUsed));
    add(new Cosmos::CapDriverDCallback<HydTestEngine,HydTestFactory>     (tRdBytes,this, 0, &HydTestEngine::getRdBytes));
    add(new Cosmos::CapDriverDCallback<HydTestEngine,HydTestFactory>     (tWrBytes,this, 0, &HydTestEngine::getWrBytes));
    add(new Cosmos::CapDriverICallback<HydTestEngine,HydTestFactory>     (tRandSd, this, &HydTestEngine::setRandSd, 0));
    add(new Cosmos::CapDriverICallback<HydTestEngine,HydTestFactory>     (tLogLmt, this, &HydTestEngine::setLLim,   &HydTestEngine::getLLim));
    add(new Cosmos::CapDriverBCallback<HydTestEngine,HydTestFactory>     (tDlgAll, this, &HydTestEngine::setDlogFlg,&HydTestEngine::getDlogFlg));
    add(new Cosmos::CapDriverBCallback<HydTestEngine,HydTestFactory>     (tExitOnF, this, &HydTestEngine::setExitFFlg,&HydTestEngine::getExitFFlg));
    add(new Cosmos::CapDriverSCallback<HydTestEngine,HydTestFactory>     (tOutLog, this, &HydTestEngine::setOutput, &HydTestEngine::getRsltLog));
    add(new Cosmos::CapDriverSCallback<HydTestEngine,HydTestFactory>     (tTFlgs,  this, &HydTestEngine::setTFlags, &HydTestEngine::getTFlags));
    add(new Cosmos::CapDriverSCallback<HydTestEngine,HydTestFactory>     (tSBuss,  this, &HydTestEngine::setSBusNam,&HydTestEngine::getSBusNam));
    add(new Cosmos::CapDriverSCallback<HydTestEngine,HydTestFactory>     (tSMHyds, this, &HydTestEngine::setSHName, &HydTestEngine::getSHName));
    add(new Cosmos::CapDriverICallback<HydTestEngine,HydTestFactory>     (tSSAdSd, this, &HydTestEngine::setAddSeed, 0));
    add(new Cosmos::CapDriverICallback<HydTestEngine,HydTestFactory>     (tSTSize, this, &HydTestEngine::setTstSize, 0));
    add(new Cosmos::CapDriverICallback<HydTestEngine,HydTestFactory>     (tLoopCnt,this, &HydTestEngine::setLoopCnt,&HydTestEngine::getLoopCnt));
    add(new Cosmos::CapDriverICallback<HydTestEngine,HydTestFactory>     (tRunTime,this, &HydTestEngine::setRunTime,&HydTestEngine::getRunTime));
    add(new Cosmos::CapDriverSCallback<HydTestEngine,HydTestFactory>     (tBusChk, this, &HydTestEngine::doBusChk,  &HydTestEngine::getBusChk));

    add(new Cosmos::CapDriverSCallback<HydTestEngine,HydTestFactory>     (tHName,  this, &HydTestEngine::setHName, &HydTestEngine::getHName));
    add(new Cosmos::CapDriverSCallback<HydTestEngine,HydTestFactory>     (tHType,  this, 0, &HydTestEngine::getHydType));
    add(new Cosmos::CapDriverICallback<HydTestEngine,HydTestFactory>     (tHPSize, this, 0, &HydTestEngine::getHydPSize));
    add(new Cosmos::CapDriverICallback<HydTestEngine,HydTestFactory>     (tHMSize, this, 0, &HydTestEngine::getHydMSize));
}

HydTestFactory::~HydTestFactory()
{
}

void HydTestFactory::doInit(Cosmos::CapContext&)
{
}

void HydTestFactory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &HydTestFactory::getDescription() const
{
    return myDesc;
}

HydTestEngine *HydTestFactory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	HydTestEngine *drv(static_cast<HydTestEngine*>(cxt.getDriver(this)));
	if (!drv) cxt.setDriver(this, drv = new HydTestEngine(cxt)); // Create driver for this context.
    return drv;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
HydTestEngine::TimeAccum::TimeAccum():
	_num(0), _sum(0), _max(0), _min(100e24)
{
}

HydTestEngine::TimeAccum::~TimeAccum() 
{
}

void HydTestEngine::TimeAccum::init() 
{
	_num = 0; 
	_sum = 0;
	_max = 0; 
	_min = 100e24; 
}

void HydTestEngine::TimeAccum::accum(double time)
{
	_sum += time; 
	++_num;
	if (time > _max) _max = time;
	if (time > _min) _min = time;
}

namespace LTXC { namespace Core { namespace TestSupport {
	std::ostream &operator<<(std::ostream &ostr, const HydTestEngine::TimeAccum &rhs) {
		if (rhs._num > 0) {
			double avg = rhs._sum/rhs._num;
			ostr << Cosmos::SecondsValue(avg);
			if ((rhs._max - rhs._min) > (avg/2))
				ostr <<" (["<<rhs._num<<"]/Min/Max:"<<Cosmos::SecondsValue(rhs._min)
					 <<"/"<<Cosmos::SecondsValue(rhs._min)<<")";
		}
		else ostr << "NullTime";
		return ostr;
	}
}}}

//-------------------------------------------------------------------------------
HydTestEngine::UtilStats::UtilStats(): 
	_oTime(0), _wTime(0), _rTime(0), _wBytes(0), _rBytes(0)
{
}

HydTestEngine::UtilStats::~UtilStats() 
{
}

void HydTestEngine::UtilStats::init(const Cosmos::CpuTickTime &ref)
{
	_currTime = ref;
	_oTime = _wTime = _rTime = _wBytes = _rBytes = 0;
}

void HydTestEngine::UtilStats::markStart()
{
	Cosmos::CpuTickTime now;
	_oTime += now.time(_currTime);
	_currTime = now;
}

double HydTestEngine::UtilStats::markWrite(unsigned int bytes)
{
	Cosmos::CpuTickTime now;
	double val(now.time(_currTime));
	_wTime  += val;
	_wBytes += bytes;
	_currTime = now;
	return val;
}

double HydTestEngine::UtilStats::markRead(unsigned int bytes)
{
	Cosmos::CpuTickTime now;
	double val(now.time(_currTime));
	_rTime  += val;
	_rBytes += bytes;
	_currTime = now;
	return val;
}

void HydTestEngine::UtilStats::close(const Cosmos::CpuTickTime &ref)
{
	_oTime += ref.time(_currTime);
	_currTime = ref;
}

namespace LTXC { namespace Core { namespace TestSupport {
	std::ostream &operator<<(std::ostream &ostr, const HydTestEngine::UtilStats &rhs) {
		if (rhs._oTime > 0.0000001) {
			double utime = rhs._rTime + rhs._wTime;
			double ttime = rhs._oTime + utime;
			ostr <<"Utilized:"<<Cosmos::RealValue(utime/ttime * 100.0) // Utilized percentage.
				 <<"%, Total:"<<Cosmos::SecondsValue(ttime);
			if (rhs._wBytes > 0.001)
				ostr<<", WriteTime:"<<Cosmos::SecondsValue(rhs._wTime)
					<<", "<<Cosmos::RealValue(rhs._wBytes/rhs._wTime)<<"Bs";
			if (rhs._rBytes > 0.001)
				ostr<<", ReadTime:"<<Cosmos::SecondsValue(rhs._rTime)
					<<", "<<Cosmos::RealValue(rhs._rBytes/rhs._rTime)<<"Bs";
		}
		else ostr << "Not used";
		return ostr;
	}
}}}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
void HydTestEngine::RegData::write(Core::Register &reg, unsigned int val)
{
	_myReg.selectBus(reg, _rItem);
	_myReg.dataWrite(reg, val);
	_expVal = val & ((unsigned int) _myReg.getMask());
}

bool HydTestEngine::RegData::verify(Core::Register &reg, std::ostream &ostr, bool dlogAll)
{
	_myReg.selectBus(reg, _rItem);
	unsigned int rVal((unsigned int)_myReg.dataRead(reg));
	unsigned int rDif(rVal ^ _expVal);

	if (dlogAll || rDif) {
		ostr <<"    RegRead: "<<_myReg.getName()<<":"<<_rItem
			 <<std::hex<<std::setfill('0')
			 <<":: 0x"<<std::setw(8)<<rVal
			 <<" ^ 0x"<<std::setw(8)<<_expVal
			 <<" = 0x"<<std::setw(8)<<rDif
			 <<std::dec<<std::setfill(' ');

		if (rDif) ostr << "  **Failed**";
		ostr << std::endl;
	}
	return rDif != 0;
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
void HydTestEngine::HydFailInfo::print(std::ostream &ostr) const
{
	ostr<<"    "
		<<(_dataErr?"Data":"Addr")<<"Err: Read["<<std::setw(7)<<_index 
		<<std::hex<<std::setfill('0')
		<<"] 0x"<<std::setw(8)<<_actData
		<<", Exp 0x"<<std::setw(8)<<_expData
		<<", Diff ";
	if (_dataErr)  ostr <<"0x"<<std::setw(8)<<(_actData ^ _expData);
	ostr<<std::dec<<std::setfill(' ');
	if (!_dataErr) ostr <<"  "<<std::setw(8)<<(_actData - _expData);
	ostr<<std::endl;
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
HydTestEngine::RsrcItemResult::RsrcItemResult(const Core::ResourceItem &rItm):
	_rItem(rItm), _rdBuff(0), _allocSize(0) 
{
	init();
}

HydTestEngine::RsrcItemResult::~RsrcItemResult() 
{
	if (_rdBuff) delete[](_rdBuff);
}

void HydTestEngine::RsrcItemResult::init() 
{
	_rdTime = 0;
	_actWsize = _actRsize = _rdErrCnt = 0;

	// Clear without releasing any accumulated memory.
	for(int i(_errTbl.size()); (--i >= 0); )
		_errTbl.pop_back();
}

void HydTestEngine::RsrcItemResult::chkBuff(unsigned int size)
{
	if (size < 16) size = 16;
	if (_allocSize > size) return;
	if (_rdBuff) delete[](_rdBuff);
	_rdBuff = new int[size];
	_allocSize = size;
}

//-------------------------------------------------------------------------------
void HydTestEngine::RsrcItemResult::dispWrErr(std::ostream &ostr, int reqSize, bool lfsr)
{
	int diff = reqSize - _actWsize;
	if (lfsr) 
		ostr <<"  "<<_rItem
			 <<": LFSR write check error, wrote="<<std::setw(7)<<reqSize
			 <<" words. **Failed**"
			 <<std::endl;
	else 
		ostr <<"  "<<_rItem
			 <<": Req="<<std::setw(7)<<reqSize
			 <<", Act="<<std::setw(7)<<_actWsize
			 <<", Dif="<<std::setw(7)<<diff
			 <<" **Failed**"
			 <<std::endl;
}

void HydTestEngine::RsrcItemResult::dispRdErr(std::ostream &ostr, int reqSize)
{
	int diff = reqSize - _actRsize;
	ostr <<"  "<<_rItem
		 <<": Time "<<Cosmos::SecondsValue(_rdTime)
		 <<", Req="<<std::setw(7)<<reqSize
		 <<", Act="<<std::setw(7)<<_actRsize
		 <<", Dif="<<std::setw(7)<<diff
		 << " **Failed** DataVerify detected " <<_rdErrCnt << " errors. ****"
		 << std::endl;
	for(HydTestEngine::HydFailTbl::iterator itr(_errTbl.begin()); itr != _errTbl.end(); ++itr) 
		itr->print(ostr);
}

unsigned int HydTestEngine::RsrcItemResult::verifyHydrant(int rdSize, unsigned int baseData, 
														  int flags, DataGetter &dget)
{
	Cosmos::ulong64 mask(dget.getMask());
	unsigned int baseMask(0xffff0000);
	if (!(baseMask & mask)) baseMask = 0xfffffc00;
	const BaseHydControlReg *lfsrCtl(dget.lfsrControl());
	int eState = 1; // Err state, 1 = semi pattern match, 0 = data err.
	int logCnt = 0; // num errors logged for buffer. 16 max;
	int errCnt = 0;
	// Clear without releasing any accumulated memory.
	for(int i(_errTbl.size()); (--i >= 0); )
		_errTbl.pop_back();

	unsigned int patBase(baseData);
	unsigned int sizeMask(dget.maxMemSize());
	int chgPoint(sizeMask+1);
	if (!(flags & FixedPatData) && (rdSize > chgPoint)) {
		patBase  += (rdSize-chgPoint) & ~sizeMask;
		baseData  = patBase;
		if (rdSize & sizeMask) {
			baseData += chgPoint;
			chgPoint  = (rdSize & sizeMask) -1;
		}
		else
			chgPoint  = sizeMask;
	}

	for(int patIdx(0); patIdx < rdSize; ++patIdx) {
		unsigned int rData = dget.getData() & static_cast<unsigned int>(mask);
		unsigned int eData = baseData       & static_cast<unsigned int>(mask);
		if (rData != eData) {
			if (!errCnt) dget.genErrSync();	// Gen sync on first detected error.
			errCnt++;
			if (lfsrCtl) {
				if (flags & ResequenceOnErr)
					baseData = rData; // Set baseData to read value to continue sequence.
				if (logCnt++ < 16)
					_errTbl.push_back(HydFailInfo(true, patIdx, eData, rData));
			}
			else if (((baseData ^ rData) & baseMask) == 0) { 
				if (logCnt++ < 16)  // Out of sync with pattern, data not really corrupt.
					_errTbl.push_back(HydFailInfo(false, patIdx, eData, rData));

				if (flags & ResequenceOnErr)
					baseData = rData; // Set baseData to read value to continue sequence.

				eState = 1;		// Allow timeOut/DataErr checks to log data.
			}
			else if (eState) {	// Only allow 1 dataErr section without re-syncing to pattern.
				if (logCnt++ < 16)
					_errTbl.push_back(HydFailInfo(true, patIdx, eData, rData));

				if (!(flags & LogSeqFailData))
					eState = 0;	// Only allow 1 dataErr section without re-syncing to pattern.
			}
		}
		else eState = 1;

		if (lfsrCtl) baseData = lfsrCtl->nextValue(baseData);
		else if (!(flags & FixedPatData)) {
			baseData++;
			if ((int)(patIdx & sizeMask) == chgPoint) {
				baseData  = patBase;
				baseData |= patIdx+1 & sizeMask;
			}
		}
	}
	_rdErrCnt = errCnt;

	return errCnt;
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
HydTestEngine::SelectedHyd::SelectedHyd(Core::HWContext &hwc, 
										const Core::TestSupport::TestHydrant &hyd, 
										int start, int size):
	_myHyd(hyd), _addrSeed(start), _reqSize(size)
{
	if (hyd.isLfsr())  // Always let LFSR controller determine initial/expect value.
		_addrSeed = hyd.getControl().nextValue(start);

	const ResourceItem *rItm(&ResourceManager::Reference().getNullResourceItem());
	Resource rsrc(hyd.getRsrcId());
	rsrc &= hwc.getResource();
	while(true) {
		rItm = &hyd.getNextRsrcItem(rsrc, *rItm);
		if (rItm->getMask().empty()) break;
		_rsrcList += rItm->getRsrcNum();
	}
}

HydTestEngine::SelectedHyd::~SelectedHyd()
{
}

Cosmos::long64 HydTestEngine::SelectedHyd::getTestKey() const
{
	union { 
		Cosmos::long64 whole;
		int            itbl[2];
	} key;
	const RegisterObj &rObj(_myHyd.writePort());
	Cosmos::Token tok(rObj.getBusName().c_str());
	key.itbl[1] = _rsrcList.first() + ((int) tok.key());
	key.itbl[0] = rObj.getAddr();
	return key.whole;
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
HydTestEngine::HydTestItem::HydTestItem(const HydTestItem &rhs):
	_testPort(rhs._testPort), _syncReg(rhs._syncReg), _testRsrc(rhs._testRsrc), 
	_rsrcList(rhs._rsrcList), _addrSeed(rhs._addrSeed), _reqSize(rhs._reqSize), 
	_allocSize(0), _wrBuff(0), _baseData(0), _flags(0), _rdErrs(0), _wrErrs(0)
{
	for(ResultTbl::const_iterator itr(rhs._rsltTbl.begin()); itr != rhs._rsltTbl.end(); ++itr) 
		_rsltTbl.push_back(new RsrcItemResult((*itr)->getRsrcItem()));
}

HydTestEngine::HydTestItem::HydTestItem():
	_testPort(0), _syncReg(0), _addrSeed(0), _reqSize(0), 
	_allocSize(0), _wrBuff(0), _baseData(0), _flags(0), _rdErrs(0), _wrErrs(0)
{
}

HydTestEngine::HydTestItem::~HydTestItem()
{
	for(HydTestEngine::ResultTbl::iterator itr(_rsltTbl.begin()); itr != _rsltTbl.end(); ++itr)
		delete(*itr);
	if (_wrBuff) delete[](_wrBuff);
}

void HydTestEngine::HydTestItem::accum(const SelectedHyd *sHyd)
{
	if (!_testPort) {
		_testPort = &sHyd->getTestHyd();
		_reqSize  = sHyd->getSize(); // Always transfer requested size, letting HW over-write.
		_addrSeed = sHyd->getAddrSeed() & getPort().maxMemSize();
	}
	else if (getPort().writePort().getAddr() != sHyd->getTestHyd().writePort().getAddr())
		COSMOS_THROW(Cosmos::RuntimeError, "HydTestEngine() accum of non-matched function#'s.", "");

	for(Cosmos::BitMask::iterator itr(sHyd->getRsrcList().begin()); !itr.atEnd(); ++itr) {
		if (!_rsrcList[*itr]) {
			_rsrcList += *itr;
			const ResourceItem &rItem(ResourceManager::Reference().getResourceItem(*itr));
			_rsltTbl.push_back(new RsrcItemResult(rItem));
		}
	}
}

void HydTestEngine::HydTestItem::init(const Core::ResourceId &rId)
{
	_testRsrc = rId;
	_syncReg = 0;
}

void HydTestEngine::HydTestItem::setSync(const Core::TestSupport::RegisterObj *sReg)
{
	_syncReg = sReg;
}

const Core::TestSupport::TestHydrant &HydTestEngine::HydTestItem::getPort() const
{
	if (_testPort) return *_testPort;
	COSMOS_THROW(Cosmos::RuntimeError, "HydTestItem() get of uninitialized HydTestItem.","");
}

void HydTestEngine::HydTestItem::chkBuff(unsigned int size)
{
	if (size < 16) size = 16;
	if (_allocSize > size) return;
	if (_wrBuff) delete[](_wrBuff);
	_wrBuff = new int[size];
	_allocSize = size;
}

void HydTestEngine::HydTestItem::initForTest(Core::HWContext &hwc, unsigned int baseData, 
											 int loopCount, int testFlags, std::ostream &ostr)
{
	_flags = testFlags;
	_wTime.init();
	_rTime.init();
	_rdErrs = 0;
	_wrErrs = 0;
	_syncCode.clear();

	if ((loopCount == 0) || (!(_flags & ReusePattern))) {
		const BaseHydControlReg *lfsrCtl(getPort().lfsrControl());
		if (lfsrCtl) {
			if (_flags & FixedPatData) baseData = _addrSeed;
            else baseData = lfsrCtl->nextValue(baseData); // Always let LFSR controller determine initial/expect value.
			_addrSeed = baseData;
		}
		else if (!(_flags & FixedPatData)) {
			Cosmos::ulong64 mask(getPort().writePort().getMask());
			unsigned int baseMask(0xffff0000);
			if (!(baseMask & mask)) baseMask = 0xfffffc00;
			baseData &= baseMask;
		}
		_baseData = baseData;

		if (!(_flags & DoReadOnly)) {
			chkBuff(_reqSize);
			int *buff = _wrBuff;
			if (lfsrCtl)
				for  (int i=_reqSize; --i >= 0; *buff++ = baseData = lfsrCtl->nextValue(baseData));
			else if (_flags & FixedPatData) 
				for  (int i=_reqSize; --i >= 0; *buff++ = baseData);
			else for (int i=_reqSize; --i >= 0; *buff++ = baseData++);
			_wSize = _reqSize;
		}
	}
	if (!(_flags & DoWriteOnly)) {
		for(HydTestEngine::ResultTbl::iterator itr(_rsltTbl.begin()); itr != _rsltTbl.end(); ++itr) {
			(*itr)->chkBuff(_reqSize);
			(*itr)->init();
		}
	}
}

//-------------------------------------------------------------------------------
void HydTestEngine::HydTestItem::setupForTest(Core::HWContext &hwc)
{
	const RegisterObj &rObj(getPort().writePort());
	Register &reg(hwc.getRegister());
	rObj.selectBus(reg, _testRsrc);
	rObj.initForTest(reg);
}

void HydTestEngine::HydTestItem::restoreAfterTest(Core::HWContext &hwc)
{
	const RegisterObj &rObj(getPort().writePort());
	Register &reg(hwc.getRegister());
	rObj.selectBus(reg, _testRsrc);
	rObj.restoreAfterTest(reg);
}

//-------------------------------------------------------------------------------
void HydTestEngine::HydTestItem::setAddrSeed(Core::HWContext &hwc, bool wflg)
{
	Register &reg(hwc.getRegister());
	getPort().writePort().selectBus(reg, _testRsrc);
	getPort().initForTest(reg, _addrSeed, wflg);
}

//-------------------------------------------------------------------------------
void HydTestEngine::HydTestItem::writeHydrant(Core::HWContext &hwc, UtilStats &uStats)
{
	Register &reg(hwc.getRegister());
	const Cosmos::ConstArrayOfLongLong lData((Cosmos::long64*)_wrBuff, _wSize/2, false);
	const Cosmos::ConstArrayOfInt wData(_wrBuff, _wSize, false);
	uStats.markStart();
	const RegisterObj &writePort(getPort().writePort());
	writePort.selectBus(reg, _testRsrc);
	if (getPort().getControl().needsControlledWr(_flags & DmaWrite)) 
		getPort().getControl().doControlledWr(reg, (_flags & DmaWrite), wData);
	else if (getPort().getControl().isBlkMem()) {
		unsigned int maxSize(getPort().getControl().maxMemSize()+1);
		if (_flags & DmaWrite) {
			int blkStart(_addrSeed%maxSize);
			for(int i(0); i < wData.size(); ) {
				int blkEnd(blkStart + wData.size()-i);
				if (blkEnd > maxSize) blkEnd = maxSize;
				int blkSize(blkEnd - blkStart);
				const Cosmos::ConstArrayOfInt wblk(&wData[i], blkSize, false);
				reg.postMemBlkWrite(writePort.getAddr()+blkStart*4, wblk);
				reg.isProcessed();
				i += blkSize;
				blkStart = 0;
			}
		}
		else {
			for(int i(0); i < wData.size(); ++i)
				reg.write(writePort.getAddr()+((_addrSeed+i)%maxSize)*4, wData[i]); 
		}
	}
	else {
		if (_flags & DmaWrite) 
			reg.dmaWrite(writePort.getAddr(), wData);
		else if (_wSize & 1) {
			for(int i(0); i < wData.size(); ++i)
				reg.write(writePort.getAddr(), wData[i]); 
		}
		else {
			for(int i(0); i < lData.size(); ++i)
				reg.write64(writePort.getAddr(), lData[i]); 
		}
	}
	_wTime.accum(uStats.markWrite(_wSize*4));
}

bool HydTestEngine::HydTestItem::checkWrite(Core::HWContext &hwc)
{
	_wrErrs = 0;
	Register &reg(hwc.getRegister());
	const BaseHydControlReg *lfsrCtl(getPort().lfsrControl());
	for(HydTestEngine::ResultTbl::iterator itr(_rsltTbl.begin()); itr != _rsltTbl.end(); ++itr) {
		RsrcItemResult *rslt(*itr);
		getPort().writePort().selectBus(reg, rslt->getRsrcItem());
		if (lfsrCtl) {
			if (!lfsrCtl->getErrorStatus(reg)) rslt->setWsize(_reqSize);
			else {
				rslt->setWsize(0); // Write error detected.
				_wrErrs++;
				if (_syncReg) reg.write(_syncReg->getAddr(), _syncCode.activate());
			}
		}
		else {
			rslt->setWsize(getPort().getWordAccessCount(reg, _addrSeed, _reqSize));
			if (rslt->getWsize() != _reqSize) {
				_wrErrs++;
				if (_syncReg) reg.write(_syncReg->getAddr(), _syncCode.activate());
			}
		}
	}
	return _wrErrs != 0;
}

void HydTestEngine::HydTestItem::displayWrite(std::ostream &ostr)
{
	ostr <<" Write "<<std::left<<std::setw(18)<<getPort().getName()<<std::right
		 <<":"<<_testRsrc.getName()
		 <<", Time="<<_wTime
		 <<", Size="<<std::setw(7)<<_reqSize
		 <<", BaseData0x"<<std::hex<<_baseData<<std::dec
		 <<_syncCode;
	if (!_wrErrs) ostr<<", PassRsrcs:"<<_rsrcList<<std::endl;
	else {
		Cosmos::BitMask passMask;
		for(HydTestEngine::ResultTbl::iterator itr(_rsltTbl.begin()); itr != _rsltTbl.end(); ++itr)
			if((*itr)->getWsize() == _reqSize) passMask += (*itr)->getRsrcItem().getMask();
		if (passMask.any()) ostr<<", PassRsrcs:"<<passMask;
		ostr<<std::endl;
		for(HydTestEngine::ResultTbl::iterator itr(_rsltTbl.begin()); itr != _rsltTbl.end(); ++itr)
			if((*itr)->getWsize() != _reqSize) (*itr)->dispWrErr(ostr, _reqSize, getPort().isLfsr());
	}
}

//-------------------------------------------------------------------------------
namespace {
	class BuffGetter : public HydTestEngine::DataGetter {
		const Core::TestSupport::RegisterObj *_sReg;
		Core::Register &_rRef;
		int *_buff;
	public:
		BuffGetter(const Core::TestSupport::TestHydrant &h, int *b, Core::Register &r, 
				   const Core::TestSupport::RegisterObj *sReg):
			DataGetter(h), _sReg(sReg), _rRef(r), _buff(b) {}
		~BuffGetter() {}
		unsigned int getData() { return *_buff++; }
		void genErrSync() {		// Generate error Sync pulse.
			if (_sReg) _rRef.write(_sReg->getAddr(), _syncCode.activate()); }
	private: // Disallow copies of any kind.
		BuffGetter(const BuffGetter&);
		BuffGetter &operator=(const BuffGetter&);
	};

	class R32Getter : public HydTestEngine::DataGetter {
		const Core::TestSupport::RegisterObj *_sReg;
		Core::Register &_rRef;
		int *_buff;
	public:
		R32Getter(const Core::TestSupport::TestHydrant &h, int *b, Core::Register &r, 
				  const Core::TestSupport::RegisterObj *sReg):
			DataGetter(h), _sReg(sReg), _rRef(r), _buff(b) {}
		~R32Getter() {}
		unsigned int getData() { 
			unsigned int v(_rRef.read(_hyd.readPort().getAddr())); 
			*_buff++ = v;
			return v;
		}
		// Generate error Sync pulse.
		void genErrSync() {
			if (_sReg) _rRef.write(_sReg->getAddr(), _syncCode.activate()); }
	private: // Disallow copies of any kind.
		R32Getter(const R32Getter&);
		R32Getter &operator=(const R32Getter&);
	};

	class R64Getter : public HydTestEngine::DataGetter {
		const Core::TestSupport::RegisterObj *_sReg;
		Core::Register &_rRef;
		unsigned int _prev;
		bool _avail;
		int *_buff;
	public:
		R64Getter(const Core::TestSupport::TestHydrant &h, int *b, Core::Register &r, 
				  const Core::TestSupport::RegisterObj *sReg):
			DataGetter(h), _sReg(sReg), _rRef(r), _prev(0), _avail(false), _buff(b) {}
		~R64Getter() {}
		unsigned int getData() { 
			unsigned int v(_prev);
			if (_avail) _avail = false;
			else {
				_avail = true;
				union {
					int itbl[2];
					Cosmos::ulong64 whole;
				} split;
				split.whole = _rRef.read64(_hyd.readPort().getAddr()); 
				_prev = split.itbl[1];
				v     = split.itbl[0];
			}
			*_buff++ = v;
			return v;
		}
		// Generate error Sync pulse.
		void genErrSync() {
			if (_sReg) _rRef.write(_sReg->getAddr(), _syncCode.activate()); }
	private: // Disallow copies of any kind.
		R64Getter(const R64Getter&);
		R64Getter &operator=(const R64Getter&);
	};
}

void HydTestEngine::HydTestItem::readHydrant(Core::HWContext &hwc, HydTestEngine::UtilStats &uStats)
{
	_rdErrs = 0; // Set for no readErrors.
	_syncCode.clear();
	Register &reg(hwc.getRegister());
	for(HydTestEngine::ResultTbl::iterator itr(_rsltTbl.begin()); itr != _rsltTbl.end(); ++itr) {
		RsrcItemResult *rslt(*itr);
		Cosmos::ArrayOfLongLong lData((Cosmos::long64*)rslt->accessRdBuf(), _reqSize/2, false);
		Cosmos::ArrayOfInt rData(rslt->accessRdBuf(), _reqSize, false);
		uStats.markStart();
		const RegisterObj &readPort(getPort().readPort());
		readPort.selectBus(reg, rslt->getRsrcItem());
		if (getPort().getControl().needsControlledRd(_flags & DmaRead)) 
			getPort().getControl().doControlledRd(reg, (_flags & DmaRead), rData);
		else if (getPort().getControl().isBlkMem()) {
			unsigned int maxSize(getPort().getControl().maxMemSize()+1);
			if (_flags & DmaRead) {
				int blkStart(_addrSeed%maxSize);
				for(int i(0); i < rData.size(); ) {
					int blkEnd(blkStart + rData.size()-i);
					if (blkEnd > maxSize) blkEnd = maxSize;
					int blkSize(blkEnd - blkStart);
					Cosmos::ArrayOfInt rblk(&rData[i], blkSize, false);
					reg.postMemBlkRead(readPort.getAddr()+blkStart*4, rblk);
					reg.isProcessed();
					i += blkSize;
					blkStart = 0;
				}
			}
			else {
				for(int i(0); i < rData.size(); ++i)
					rData[i] = reg.read(readPort.getAddr()+((_addrSeed+i)%maxSize)*4);
			}
		}
		else {
			if (_flags & DmaRead) reg.dmaRead(readPort.getAddr(), rData);
			else if (_reqSize & 1) {
				if (_flags & InlineVerify) {
					R32Getter getter(getPort(), rslt->accessRdBuf(), reg, _syncReg);
					_rdErrs += rslt->verifyHydrant(_reqSize, _baseData, _flags, getter);
					_syncCode = getter.syncCode();
				}
				else 
					for(int i(0); i < rData.size(); ++i)
						rData[i] = reg.read(readPort.getAddr());
			}
			else {
				if (_flags & InlineVerify) {
					R64Getter getter(getPort(), rslt->accessRdBuf(), reg, _syncReg);
					_rdErrs += rslt->verifyHydrant(_reqSize, _baseData, _flags, getter);
					_syncCode = getter.syncCode();
				}
				else 
					for(int i(0); i < lData.size(); ++i)
						lData[i] = reg.read64(readPort.getAddr());
			}
		}

		double rtime(uStats.markRead(_reqSize*4));
		rslt->setRtime(rtime);
		_rTime.accum(rtime);
		rslt->setRsize(getPort().getWordAccessCount(reg, _addrSeed, _reqSize));
	}
}

bool HydTestEngine::HydTestItem::checkRead(Core::HWContext &hwc)
{
	Register &reg(hwc.getRegister());
	if ((_flags & DmaRead) || !(_flags & InlineVerify))
		for(HydTestEngine::ResultTbl::iterator itr(_rsltTbl.begin()); itr != _rsltTbl.end(); ++itr) {
			RsrcItemResult *rslt(*itr);
			getPort().readPort().selectBus(reg, rslt->getRsrcItem());
			BuffGetter getter(getPort(), (*itr)->accessRdBuf(), reg, _syncReg);
			_rdErrs += (*itr)->verifyHydrant(_reqSize, _baseData, _flags, getter);
			_syncCode = getter.syncCode();
			if (_rdErrs) { // Check for save of the error data on original read, don't bother on re-reads.
				Cosmos::ArrayOfInt rData(rslt->accessRdBuf(), _reqSize, false);
				if (writeDataFile(rslt->getRsrcItem().getName(), false, rData))
					createExpect(rslt->getRsrcItem().getName(), rData.size(), getter.maxMemSize(), 
								 _baseData, getter.lfsrControl(), (_flags & FixedPatData));
			}
		}

	return _rdErrs != 0;
}

void HydTestEngine::HydTestItem::rereadCheck(Core::HWContext &hwc, HydTestEngine::UtilStats &uStats, std::ostream &ostr)
{
	if (!_rdErrs) return;  // Passing, no re-read needed.

	setAddrSeed(hwc, false); // Restore address for whole group.

	_rdErrs = 0;
	_syncCode.clear();
	ostr << std::endl << "ReReading " << getPort().getName() << " memory" << std::endl;
	Register &reg(hwc.getRegister());
	for(HydTestEngine::ResultTbl::iterator itr(_rsltTbl.begin()); itr != _rsltTbl.end(); ++itr) {
		RsrcItemResult *rslt(*itr);
		if (!rslt->hasRdFail()) continue; // Only re-read on failing rsrcs.

		Cosmos::ArrayOfLongLong lData((Cosmos::long64*)rslt->accessRdBuf(), _reqSize/2, false);
		Cosmos::ArrayOfInt rData(rslt->accessRdBuf(), _reqSize, false);
		uStats.markStart();

		const RegisterObj &readPort(getPort().readPort());
		readPort.selectBus(reg, rslt->getRsrcItem());
		if (getPort().getControl().needsControlledRd(_flags & DmaRead)) 
			getPort().getControl().doControlledRd(reg, (_flags & DmaRead), rData);
		else if (getPort().getControl().isBlkMem()) {
			unsigned int maxSize(getPort().getControl().maxMemSize()+1);
			if (_flags & DmaRead) {
				int blkStart(_addrSeed%maxSize);
				for(int i(0); i < rData.size(); ) {
					int blkEnd(blkStart + rData.size()-i);
					if (blkEnd > maxSize) blkEnd = maxSize;
					int blkSize(blkEnd - blkStart);
					Cosmos::ArrayOfInt rblk(&rData[i], blkSize, false);
					reg.postMemBlkRead(readPort.getAddr()+blkStart*4, rblk);
					reg.isProcessed();
					i += blkSize;
					blkStart = 0;
				}
			}
			else {
				for(int i(0); i < rData.size(); ++i)
					rData[i] = reg.read(readPort.getAddr()+((_addrSeed+i)%maxSize)*4);
			}
		}
		else {
			if (_flags & DmaRead) reg.dmaRead(readPort.getAddr(), rData);
			else if (_reqSize & 1) {
				for(int i(0); i < rData.size(); ++i)
					rData[i] = reg.read(readPort.getAddr());
			}
			else {
				for(int i(0); i < lData.size(); ++i)
					lData[i] = reg.read64(readPort.getAddr());
			}
		}
		double rtime(uStats.markRead(_reqSize*4));
		rslt->setRtime(rtime);
		_rTime.accum(rtime);
		rslt->setRsize(getPort().getWordAccessCount(reg, _addrSeed, _reqSize));

		{
			BuffGetter getter(getPort(), rslt->accessRdBuf(), reg, _syncReg);
			_rdErrs += rslt->verifyHydrant(_reqSize, _baseData, _flags, getter);
			_syncCode = getter.syncCode();
		}
	}
	displayRead(ostr);
}

void HydTestEngine::HydTestItem::displayRead(std::ostream &ostr)
{
	ostr << " Read  "<<std::left<<std::setw(18)<<getPort().getName()<<std::right<<":";
	if (!_rdErrs)
		ostr <<_testRsrc.getName()
			 <<", Time="<<_rTime
			 <<", Size="<<std::setw(7)<<_reqSize
			 <<", PassRsrcs:"<<_rsrcList
			 <<std::endl;
	else {
		Cosmos::BitMask passMask;
		for(HydTestEngine::ResultTbl::iterator itr(_rsltTbl.begin()); itr != _rsltTbl.end(); ++itr)
			if(!(*itr)->hasRdFail()) passMask += (*itr)->getRsrcItem().getMask();
		if (passMask.any()) 
			ostr <<_testRsrc.getName()
				 <<", Time="<<_rTime
				 <<", Size="<<std::setw(7)<<_reqSize
				 <<", PassRsrcs:"<<passMask
				 <<_syncCode<<std::endl;
		ostr<<std::endl;
		for(HydTestEngine::ResultTbl::iterator itr(_rsltTbl.begin()); itr != _rsltTbl.end(); ++itr)
			if((*itr)->hasRdFail()) (*itr)->dispRdErr(ostr, _reqSize);
	}
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
HydTestEngine::HydTestEngine(Cosmos::CapContext &cxt):
	CapDriver(_hydTstFactory), _drvName("testEng"), _hwContext(TesterBusCap::getHWC(cxt)), 
	_oStream(0), _sStream(0), _doitCount(0), _runningTime(0),_logLimit(0), _failCount(0), 
	_testFailCount(0), _refHourMark(0), _endTime(0), _cpuUsage(0), _updCount(0), _bldCount(0), 
	_errSyncReg(0), _toTestAddrSeed(0), _toTestDataSize(4096), _selHyd(0)
{
	_testFlags = DefaultTestFlags;
	_oStream = &_hwContext.getCOut();
}

HydTestEngine::~HydTestEngine()
{
	for(RegDataList::iterator itr(_regList.begin()); itr != _regList.end(); ++itr)
		delete(*itr);
	for(SelectedList::iterator itr(_selectedList.begin()); itr != _selectedList.end(); ++itr)
		delete(*itr);
}

void HydTestEngine::_doFailFlag(bool failed)
{
	if (failed) {
		//XXXX GenSync XXXX 
		//xxxx _parentContext.getRegister().write(CPURWDIAG2, 0xbadc0de3L);
	}	
}

//-------------------------------------------------------------------------------
void HydTestEngine::_rebuildTables()
{
	if (_bldCount == _updCount) return;

	// Clear current setup and rebuild accumulated list.
	for(RegDataList::iterator itr(_regList.begin()); itr != _regList.end(); ++itr)
		delete(*itr);
	_regList.clear();
	_testMap.clear();
	_errSyncReg = 0;
	for(SelectedList::iterator itr(_selectedList.begin()); itr != _selectedList.end(); ++itr)
		_testMap[(*itr)->getTestKey()].accum(*itr);

	unsigned int gCnt(1);
	std::set<unsigned int> currRegs;
	for(HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr) {

		// New RsrcGroup, make a new participate location for it.
		const Cosmos::BitMask &gMsk(itr->second.getRsrcList());
		std::stringstream sstr;
		sstr << getName()<<'T'<<_hwContext.getRegister().getThreadInfo().getId()<<"_Grp"<<gCnt; ++gCnt;
		itr->second.init(ResourceManager::Reference().createResourceGroup(sstr.str(), gMsk));

		const Resource &tRsrcs(itr->second.getTestRsrc());
		const RegisterSet &rList(tRsrcs.getInstrument().getRegTestSet());
		const RegisterObj *syncReg(0);
		for(RegisterSet::const_iterator rItr(rList.begin()); rItr != rList.end(); ++rItr) {
			if (!(_testFlags & NoBackground)) {
				if ((rItr->getTypeFlags() & RegisterObj::DiagOnly) != 0) {
					const ResourceItem *rItm(&ResourceManager::Reference().getNullResourceItem());
					const RegisterObj &rObj(*rItr);
					unsigned int rAdd(rObj.getAddr());
					rAdd &= 0x3fffc;
					rAdd <<= 14;
					while(true) {
						rItm = &rObj.getNextRsrcItem(tRsrcs, *rItm);
						if (rItm->getMask().empty()) break;
						unsigned int key = rAdd & rItm->getRsrcNum();
						if (currRegs.count(key)) break;  // Already in list.
						_regList.push_back(new RegData(rObj, *rItm));
						currRegs.insert(key);
					}
				}
			}
			if ((rItr->getTypeFlags() & RegisterObj::WrErrSync) != 0)
				syncReg = &(*rItr);
		}
		if (syncReg) {
			itr->second.setSync(syncReg);
			if (!_errSyncReg) _errSyncReg = syncReg;
		}
	}
	_bldCount = _updCount;
}

//-------------------------------------------------------------------------------
Cosmos::CpuTickTime HydTestEngine::_displayTestSetup(std::ostream &ostr)
{
	Cosmos::CpuTickTime tMark;
	_refHourMark = tMark.time() / 3600;
	ostr <<std::endl
		 <<"HydTest: StartHour:"<<Cosmos::RealValue(_refHourMark)
		 <<", HwId#"<<_hwContext.getRegister().getThreadInfo().getId()
		 <<", SiteMask= "<<_hwContext.getRegister().getSites()
		 <<std::endl;
	return tMark;
}

void HydTestEngine::_setBackGround()
{
	Register &reg(_hwContext.getRegister());
	for(RegDataList::iterator itr(_regList.begin()); itr != _regList.end(); ++itr)
		(*itr)->write(reg, (unsigned int) RegTestFactory::randomData());
}

void HydTestEngine::_clearBackGround()
{
	Register &reg(_hwContext.getRegister());
	for(RegDataList::iterator itr(_regList.begin()); itr != _regList.end(); ++itr)
		(*itr)->write(reg, 0);
}

bool HydTestEngine::_verifyBackGround(std::stringstream &ostr)
{
	bool dlogAll(_testFlags & DatalogAll);
	Register &reg(_hwContext.getRegister());
	bool fail= false;
	for(RegDataList::iterator itr(_regList.begin()); itr != _regList.end(); ++itr)
	{
		fail |= (*itr)->verify(reg, ostr, dlogAll);
		_doFailFlag(fail);
	}
	return fail;
}

//-----------------------------------------------------------------------------
bool HydTestEngine::_checkBusStatus(std::ostream &ostr)
{
	TesterBus::ErrorStatus errStat;
	if (!TesterBusIf().checkAndClearStatus(errStat, "HydTest")) 
		return false; // No errors, nothing to do.

	ostr<<"HydTest:System bus errors"<<std::endl;
	for(TesterBus::ErrorStatus::MsgMap::const_iterator sitr(errStat.msgMap().begin()),
			seitr(errStat.msgMap().end()); sitr != seitr; ++sitr)
		for(TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()),
				meItr(sitr->second.end()); mitr != meItr; ++mitr) {
			if (sitr->first<0) ostr<<" System: 0x";
			else ostr<<" Slot["<<sitr->first<<"]: 0x";
			ostr<<std::hex<<mitr->first<<std::dec<<" "<<mitr->second<<std::endl;
		}
	return true;
}

//-------------------------------------------------------------------------------
bool HydTestEngine::_doTest(const Cosmos::CpuTickTime &refTMark, int loopCount)
{
	double tTime = Cosmos::CpuTickTime().time(refTMark);
	std::stringstream ostr; 
	bool dlogAll(_testFlags & DatalogAll);
	bool rdFail = false;
	bool failed = false;

	_setBackGround();
	for(HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr)
		itr->second.initForTest(_hwContext, (unsigned int) RegTestFactory::randomData(), 
								loopCount, _testFlags, ostr);

	if (!(_testFlags & DoReadOnly)) {
		if ((failed) || (dlogAll)) ostr << std::endl << "Starting Memory dump." << std::endl;
		for(HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr)
			itr->second.setAddrSeed(_hwContext, true);
		failed |= _verifyBackGround(ostr);
		for(HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr)
			itr->second.writeHydrant(_hwContext, _utilStats);
		if (!_regList.empty()) {
			// If we have a backGround register list, check the first register immediately 
			//  after the memory dumps to assure the bus is not locked up.
			if (_regList[0]->verify(_hwContext.getRegister(), ostr, dlogAll)) {
				failed = true;
				_doFailFlag(true);
			}
		}
		if ((failed) || (dlogAll)) ostr << "Done with Memory dump." << std::endl;

		failed |= _verifyBackGround(ostr);
		if ((failed) || (dlogAll)) ostr << std::endl;
		for (HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr)
			failed |= itr->second.checkWrite(_hwContext);
	}

	if (!(_testFlags & DoWriteOnly)) {
		if ((failed) || (dlogAll)) ostr << "Checking memory read." << std::endl;
		for(HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr)
			itr->second.setAddrSeed(_hwContext, false);
		failed |= _verifyBackGround(ostr);
		for(HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr)
			itr->second.readHydrant(_hwContext, _utilStats);
		if ((failed) || (dlogAll)) ostr << "Done with memory read." << std::endl;

		failed |= _verifyBackGround(ostr);
	}
	_clearBackGround();			// Set registers back to 0 and check.
	failed |= _verifyBackGround(ostr);

	tTime = Cosmos::CpuTickTime().time(refTMark) - tTime;
	ostr << " TestTime: "<<Cosmos::SecondsValue(tTime) << std::endl;

	if (!(_testFlags & DoReadOnly))
		for(HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr) 
			itr->second.displayWrite(ostr); // Display hydrant Write info.

	if (!(_testFlags & DoWriteOnly)) {
		if (!(_testFlags & NoReadVerify))
			for(HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr)
				if (itr->second.checkRead(_hwContext)) {
					failed = rdFail = true; ++_failCount;
					_doFailFlag(true);
				}

		for(HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr)
			itr->second.displayRead(ostr); // Display hydrant Read info.

		if (rdFail && (_testFlags & RereadOnRdFail)) {
			// For any items with read fails, try to re-read upto 2 times.
			for(HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr)
				itr->second.rereadCheck(_hwContext, _utilStats, ostr);
			for (HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr)
				itr->second.rereadCheck(_hwContext, _utilStats, ostr);
		}
	}
	if (failed) ++_failCount;
	if (failed || !_runningTime)
		*_oStream << ostr.str();
	return failed;
}

//-----------------------------------------------------------------------------
void HydTestEngine::_setTestRsrc(const Core::Resource &rsrc)
{
	if (rsrc.empty())
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  "HydTestEngine.set(Resource) empty resource given",
						  ("Rsrc= "+rsrc.getName()));
	_hwContext.forceResource(rsrc);
}

void HydTestEngine::setRsrc(const Cosmos::Token&, Cosmos::CapContext &value, Cosmos::CapContext &cxt)
{
	const Core::Resource *rsrc(TesterBus::Cap::ResourceCap::Factory::find(value));
	if (!rsrc) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+"setArea(Resource) resource not available"),
						  ("AreaName= "+value.getAreaName()));
	_setTestRsrc(*rsrc);
}

void HydTestEngine::setRsrc(const Cosmos::Token&, const std::string &name, Cosmos::CapContext &cxt, bool vflg)
{
	bool validRsrc;
	Core::Resource rsrc(name, &validRsrc);
	if (!validRsrc)
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+"set(Resource) undefined resource given"),
						  ("Resource= "+name));
	_setTestRsrc(rsrc);
}

void HydTestEngine::getRsrc(const Cosmos::Token&, std::string &name, Cosmos::CapContext &cxt)
{
	name = _hwContext.getResource().getName();
}

//-------------------------------------------------------------------------------
void HydTestEngine::doBusSmash(const Cosmos::Token&, Cosmos::CapContext&)
{
	_rebuildTables();

	std::ostream &ostr(*_oStream);
	_testFailCount = 0;
	bool exitOnFail = (_testFlags & ExitOnFail) ? true:false;

	Cosmos::CpuTickTime refTMark(_displayTestSetup(ostr));
	double cpuRef(Cosmos::BasicThread::getCpuUsage());
	_utilStats.init(refTMark);

	for(HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr) 
		itr->second.setupForTest(_hwContext);

	_failCount = 0;				// Clear overall failCounter.
	int loopCount = 0;
	do {
		bool failed = _doTest(refTMark, loopCount);
		if (failed) {
			++_testFailCount;
			if (loopCount > 1)
				ostr << std::endl
					 <<"    LoopCount="<<loopCount
					 <<", FailedLoops="<<_testFailCount
					 <<std::endl;
			if (exitOnFail || _testFailCount > 1000)
				RegTestFactory::setEndTest(true);
		}
	}
	while(!RegTestFactory::endTest() && ((++loopCount < _doitCount) || (Cosmos::CpuTickTime().time(refTMark) < _runningTime))) ;
	Cosmos::CpuTickTime eTime;
	_endTime = eTime.time(refTMark);
	_utilStats.close(eTime);
	_cpuUsage = Cosmos::BasicThread::getCpuUsage() - cpuRef;

	for(HydTestMap::iterator itr(_testMap.begin()); itr != _testMap.end(); ++itr) 
		itr->second.restoreAfterTest(_hwContext);

	ostr <<std::endl
		 <<"  HydTest: " << ((_testFailCount)?"****FAILED****":"++++Passed++++");
	if (loopCount  > 1) ostr<<", LoopCount="<<loopCount;
	ostr<<", "<<_utilStats;
	ostr<<std::endl;
}

//-------------------------------------------------------------------------------
void HydTestEngine::clearSetup(const Cosmos::Token&, Cosmos::CapContext&)
{
	RegTestFactory::setEndTest(false);
	++_updCount;				// Mark update.
	for(RegDataList::iterator itr(_regList.begin()); itr != _regList.end(); ++itr)
		delete(*itr);
	_regList.clear();
	_testMap.clear();
	_errSyncReg = 0;
	for(SelectedList::iterator itr(_selectedList.begin()); itr != _selectedList.end(); ++itr)
		delete(*itr);
	_selectedList.clear();
}

void HydTestEngine::getFailFlg(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = (_testFailCount > 0);
}

void HydTestEngine::getFailCnt(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _failCount;
}

void HydTestEngine::getStrtHr(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _refHourMark;
}

void HydTestEngine::getEndTime(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _endTime;
}

void HydTestEngine::getCpuUsed(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _cpuUsage;
}

void HydTestEngine::getRdBytes(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _utilStats.readBytes();
}

void HydTestEngine::getWrBytes(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _utilStats.writeBytes();
}

void HydTestEngine::setRandSd (const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	RegTestFactory::randomSeed(val);
}

//------------------------------------------------------------------------------------------------
void HydTestEngine::setLLim(const Cosmos::Token&, int val,  Cosmos::CapContext&, bool)
{
	_logLimit = val;
}

void HydTestEngine::getLLim(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _logLimit;
}

//--------------------------------------------------------------------------------------
void HydTestEngine::setDlogFlg(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	if (val) _testFlags |=  DatalogAll;
	else     _testFlags &= ~DatalogAll;
}

void HydTestEngine::getDlogFlg(const Cosmos::Token&, bool &val, Cosmos::CapContext&) 
{
	val = _testFlags & DatalogAll;
}

//--------------------------------------------------------------------------------------
void HydTestEngine::setExitFFlg(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	if (val) _testFlags |=  ExitOnFail;
	else     _testFlags &= ~ExitOnFail;
}

void HydTestEngine::getExitFFlg(const Cosmos::Token&, bool &val, Cosmos::CapContext&) 
{
	val = (_testFlags & ExitOnFail) ? true: false;
}

//--------------------------------------------------------------------------------------
void HydTestEngine::setOutput(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (_logFile.is_open()) _logFile.close();
	_oStream = &_hwContext.getCOut();

	if (val == "-") {
		if (_sStream != 0) delete _sStream;
		_oStream = _sStream = new std::stringstream;
	}
	else if (!val.empty()) {
		_logFile.open(val.c_str());
		if(_logFile.is_open()) {
			_hwContext.getCOut() <<"HydTest:: Opened logFile: "<<val<<std::endl;
			_oStream = &_logFile;
		}
		else 
			_hwContext.getCOut() <<"HydTest:: Cannot open logFile: " <<val<< std::endl;
	}
}

void HydTestEngine::getRsltLog(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	RegTestFactory::setEndTest(false); // Reset end test mark, we are done, collecting log.
	val.clear();
	if (_sStream == 0) return;
	val = static_cast<std::stringstream*>(_sStream)->str();
	delete _sStream; // No other way to flush from what I can see, so re-create.
	_oStream = _sStream = new std::stringstream;
}

//-------------------------------------------------------------------------------
void HydTestEngine::setTFlags(const Cosmos::Token &t, const std::string &val, Cosmos::CapContext&, bool)
{
	_testFlags = 0;
	size_t b = 0, e = val.length();
	while(b < e) {
		size_t n = val.find_first_of(',',b);
		if (n == std::string::npos) n = e;
		if (b < n) {
			const Cosmos::TokenCode *tcode(flagTCodes.find(val.substr(b,(n-b)).c_str()));
			if (tcode) _testFlags |= tcode->code();
			else
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (getName()+":setS("+t.str(true)+"): invalid selection"),
							 (val.substr(b,(n-b))+", valid choices: "+flagTCodes.list()));
		}
		b = n+1;
	}
}

void HydTestEngine::getTFlags(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val.clear();
	for(int msk = 1, i = 32; --i>=0; msk<<=1)
		if (_testFlags & msk) {
			if (!val.empty()) val += ',';
			val += flagTCodes.name(msk);
		}
}

//-------------------------------------------------------------------------------
void HydTestEngine::setAddSeed(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	_toTestAddrSeed = val;
}

void HydTestEngine::setTstSize(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	_toTestDataSize = val;
}

//-------------------------------------------------------------------------------
void HydTestEngine::setLoopCnt(const Cosmos::Token&, int val,  Cosmos::CapContext&, bool)
{
	_doitCount = val; 
}

void HydTestEngine::getLoopCnt(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _doitCount;
}

//-------------------------------------------------------------------------------
void HydTestEngine::setRunTime(const Cosmos::Token&, int val,  Cosmos::CapContext&, bool)
{
	_runningTime = val; 
}

void HydTestEngine::getRunTime(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _runningTime;
}

//-------------------------------------------------------------------------------
void HydTestEngine::doBusChk(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	if (!_checkBusStatus(*_oStream)) 
		(*_oStream) << " No Bus errors detected" <<std::endl;
}

void HydTestEngine::getBusChk(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	if (!_checkBusStatus(sstr))
		sstr << " No Bus errors detected" <<std::endl;
	val = sstr.str();
}

//------------------------------------------------------------------------------------------------
void HydTestEngine::setSBusNam(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_busNames = val;
}

void HydTestEngine::getSBusNam(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::set<std::string> nset;
	for(InstrTypeRsrcIter tItr(_hwContext.getResource()); !tItr.atEnd(); ++tItr) {
		const HydrantSet &hList(InstrItemRsrcIter(*tItr).getInstrument().getTestHydrants());
		for(HydrantSet::const_iterator hItr(hList.begin()); hItr != hList.end(); ++hItr)
			if (!hItr->getBusName().empty())
				nset.insert(hItr->getBusName());
	}
	val.clear();
	for(std::set<std::string>::iterator itr(nset.begin()); itr != nset.end(); ++itr) {
		if (!val.empty()) val += ',';
		val += *itr;
	}
}

//-------------------------------------------------------------------------------
void HydTestEngine::setSHName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	Cosmos::TokenParser bVals(_busNames.c_str(), ","); // Turn user selected BusNames into a tokenSet.
	bVals.tokenize();
	bool emptyMatch(bVals.empty() || bVals.matchAny());
	Cosmos::TokenParser tVals(val.c_str(), ","); // Turn user selection into a tokenSet.
	if (!tVals.tokenize()) return; // No tokens in selection.
	++_updCount;				// Mark update.
	// Now run through all the TestHydrants for the selected instrument types 
	//  and match up the selected RegisterNames, 
	//  ignore Register Type selection since the registers are selected directly.
	for(InstrTypeRsrcIter tItr(_hwContext.getResource()); !tItr.atEnd(); ++tItr) {
		HWContext::ResourcePusher pusher(_hwContext, *tItr);
		const HydrantSet &hList(InstrItemRsrcIter(*tItr).getInstrument().getTestHydrants());
		for(HydrantSet::const_iterator hItr(hList.begin()); hItr != hList.end(); ++hItr)
			if (tVals.contains(hItr->getName().c_str()) &&
				(hItr->getBusName().empty() ? emptyMatch : bVals.contains(hItr->getBusName().c_str()))) {
				SelectedHyd *shyd(new SelectedHyd(_hwContext, *hItr, _toTestAddrSeed, _toTestDataSize));
				if (shyd->getRsrcList().any()) _selectedList.push_back(shyd);
				else delete shyd;
			}
	}
}

void HydTestEngine::getSHName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	Cosmos::TokenParser bVals(_busNames.c_str(), ","); // Turn user selected BusNames into a tokenSet.
	bVals.tokenize();
	bool emptyMatch(bVals.empty() || bVals.matchAny());
	std::set<std::string> nset;
	for(InstrTypeRsrcIter tItr(_hwContext.getResource()); !tItr.atEnd(); ++tItr) {
		const HydrantSet &hList(InstrItemRsrcIter(*tItr).getInstrument().getTestHydrants());
		for(HydrantSet::const_iterator hItr(hList.begin()); hItr != hList.end(); ++hItr) 
			if (hItr->getBusName().empty() ? emptyMatch : bVals.contains(hItr->getBusName().c_str())) {
				SelectedHyd shyd(_hwContext, *hItr, _toTestAddrSeed, _toTestDataSize);
				if (shyd.getRsrcList().any())
					nset.insert(hItr->getName());
			}
	}
	val.clear();
	for(std::set<std::string>::iterator itr(nset.begin()); itr != nset.end(); ++itr) {
		if (!val.empty()) val += ',';
		val += *itr;
	}
}

//------------------------------------------------------------------------------------------------
void HydTestEngine::setHName(const Cosmos::Token &t, const std::string &val, Cosmos::CapContext&, bool)
{
	std::set<std::string> nset;
	const HydrantSet &hList(InstrItemRsrcIter(_hwContext.getResource()).getInstrument().getTestHydrants());
	Cosmos::Token tval(val.c_str());
	_selHyd=0;
	for(HydrantSet::const_iterator hItr(hList.begin()); hItr != hList.end(); ++hItr)
		if (tval == Cosmos::Token(hItr->getName().c_str())) {
			_selHyd = &(*hItr);
			return;
		}
		else nset.insert(hItr->getName());

	std::string eStr;
	for(std::set<std::string>::iterator itr(nset.begin()); itr != nset.end(); ++itr) {
		if (!eStr.empty()) eStr += ',';
		eStr += *itr;
	}
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+":setS("+t.str(true)+"): invalid selection"), (val+", valid choices: "+eStr));
}

void HydTestEngine::getHName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = (!_selHyd ? "**Undefined**" : _selHyd->getName());
}

void HydTestEngine::getHydType(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = (!_selHyd ? "**Undefined**" : _selHyd->isLfsr() ? "LFSR" : "Memory");
}

void HydTestEngine::getHydPSize(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = (!_selHyd ? 0 : _selHyd->minAccessSize());
}

void HydTestEngine::getHydMSize(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = (!_selHyd ? 0 : _selHyd->maxMemSize());
}

//------------------------------------------------------------------------
