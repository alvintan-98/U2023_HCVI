/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RegTestEngine.h" // Assure can compile standalone
#include "testerbus/capconnect/ResourceCap.h" // For access to Resource object.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "cosmlib/thread_support/BasicThread.h" // For cpuUsage method.
#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>
#include <sys/resource.h>

using namespace LTXC;
using Core::TestSupport::RegTestEngine;
using Core::TestSupport::RegTestFactory;

//----------------------------------------------------------------------------------------
namespace {
	enum {
		DatalogAll        = 0x0001,
		TestByPairs       = 0x0002,
		CheckXtalk        = 0x0004,
		CheckPart         = 0x0008,
		CheckWireOr       = 0x0010,
		TestWithPart      = 0x0020,
		ExitOnFail        = 0x0040,
		PauseOnFail       = 0x8000
	};
	int DefaultLogLimit(200);
	//--------------------------------------------------------------
	// RegTest token codes & values: 
	Cosmos::TokenCodeSet flagTCodes;		// CodeSet for the testMode flags.
	const Cosmos::TokenCode _fDlAll ("DatalogAll",  DatalogAll,  flagTCodes);
	const Cosmos::TokenCode _fTBPrs ("TestByPairs", TestByPairs, flagTCodes);
	const Cosmos::TokenCode _fCXtlk ("CheckXTalk",  CheckXtalk,  flagTCodes);
	const Cosmos::TokenCode _fCPart ("CheckPart",   CheckPart,   flagTCodes);
	const Cosmos::TokenCode _fCWireO("CheckWireOr", CheckWireOr, flagTCodes);
	const Cosmos::TokenCode _fTWPart("TestWithPart",TestWithPart,flagTCodes);
	const Cosmos::TokenCode _fEoFail("ExitOnFail",ExitOnFail,flagTCodes);
	const Cosmos::TokenCode _fDPOFl ("PauseOnFail", PauseOnFail, flagTCodes);
	int DefaultTestFlags(TestByPairs | CheckXtalk | CheckPart | CheckWireOr);
	//----------------------------------------------------------------------------
	// RegTest registerType codes & values: 
	Cosmos::TokenCodeSet regTCodes;		// CodeSet for the regTest flags.
	const Cosmos::TokenCode _fRDOly ("DiagOnly",  Core::TestSupport::RegisterObj::DiagOnly,   regTCodes);
	const Cosmos::TokenCode _fRBasT ("Basic",     Core::TestSupport::RegisterObj::BasicTest,  regTCodes);
	const Cosmos::TokenCode _fDExtT ("Extended",  Core::TestSupport::RegisterObj::ExtendTest, regTCodes);
	const Cosmos::TokenCode _f6ExtT ("64Bit",     Core::TestSupport::RegisterObj::Bits64,     regTCodes);
	int DefaultRegTypes(Core::TestSupport::RegisterObj::DiagOnly | 
						Core::TestSupport::RegisterObj::BasicTest |
						Core::TestSupport::RegisterObj::ExtendTest);

	Cosmos::ulong64 getWireOrPat(int patIdx)
	{
		Cosmos::ulong64 patt(0x84218421);
		patt |= (patt<<32);
		// Cosmos::ulong64 patt(0x421842184218421L);
		patt <<= (patIdx & 3);
		return patt;
	}

	//----------------------------------------------------------------------------------------
	// CAP driver registration driver description and token definitions.
	//--------------------------------
    Cosmos::CapImpl::DriverDesc myDesc("\
RegTestEngine: A register access engine for used to read/write data to/from \n\
  HW using the TesterBus defined resource item/group capabilities.\n\
  Multiple engines can be instantiated and setup to execute in parallel (on separate)\n\
  bus segments using independent threads, facilitating a max-data-bandwidth test condition.");

	Cosmos::CapImpl::CallbackToken tRsrc   ("Resource",    "Test Resource");
    Cosmos::CapImpl::CallbackToken tRun    ("Run",         "Run the test");
    Cosmos::CapImpl::CallbackToken tClrStp ("Clear",       "Clear-out the selected registers");
    Cosmos::CapImpl::CallbackToken tStats  ("Status",      "Get pass/fail status");
    Cosmos::CapImpl::CallbackToken tFCount ("FailCount",   "Get FailCount");
	Cosmos::CapImpl::CallbackToken tLogLmt ("LogLimit",    "Error LogLimit");
    Cosmos::CapImpl::CallbackToken tLoopCnt("LoopCount",   "Set TestRun loopCount");
    Cosmos::CapImpl::CallbackToken tRunTime("RunningTime", "TestRun time in seconds");
    Cosmos::CapImpl::CallbackToken tRandSd ("RandomSeed",  "Set the random seed");
    Cosmos::CapImpl::CallbackToken tBusChk ("BusCheck",    "Check for Bus errors on selected resources.");
	Cosmos::CapImpl::CallbackToken tDlgAll ("DatalogAll",  "DatalogAll on/off (test-flag quick access)");
	Cosmos::CapImpl::CallbackToken tExitOnF ("ExitOnFail", "ExitOnFail on/off (test-flag quick access)");
	Cosmos::CapImpl::CallbackToken tOutLog ("OutputLog",   "OutputLog");
    Cosmos::CapImpl::CallbackToken tTFlgs  ("TestFlags",   flagTCodes.list("Test control flags: ",true).c_str());
    Cosmos::CapImpl::CallbackToken tStrtHr ("StartHour",   "Start time, in hours to corrolate across tests.");
    Cosmos::CapImpl::CallbackToken tEndTime("EndTime",     "End time, in seconds, relatve to startHour");
    Cosmos::CapImpl::CallbackToken tCpuUsed("CpuUsage",    "Amount of CPU time used");
    Cosmos::CapImpl::CallbackToken tRdBytes("RdBytes",     "Number of bytes read");
    Cosmos::CapImpl::CallbackToken tWrBytes("WrBytes",     "Number of bytes written");
    Cosmos::CapImpl::CallbackToken tSRType ("Select.RegTypes",  regTCodes.list("RegType for testing: ",true).c_str());
    Cosmos::CapImpl::CallbackToken tSEType ("Select.ExcludeTypes", regTCodes.list("Types to exclude from testing: ",true).c_str());
    Cosmos::CapImpl::CallbackToken tSMods  ("Select.Modules",   "Modules to test selected RegType on");	
    Cosmos::CapImpl::CallbackToken tSBuss  ("Select.BusName", "Non-resource bus(s) to test selected RegType on");	
    Cosmos::CapImpl::CallbackToken tSRegs  ("Select.Registers", "Register to test");	
    Cosmos::CapImpl::CallbackToken tDspTbl ("DisplayTables", "Display the controltables.");

    Cosmos::CapImpl::CallbackToken tRRName("Register.Name",      "Select register data to view.");
    Cosmos::CapImpl::CallbackToken tRTFlgs("Register.TypeFlags", "Register type flags");
    Cosmos::CapImpl::CallbackToken tRPName("Register.Partner",   "Register partner name");

	// Static object to force factory creation (& registration) at Dll load time.
	// NOTE:: Must be defined AFTER all dependent CallbackTokens are instanciated.
	RegTestFactory _regTstFactory;

	Cosmos::Mutex _rootMu;
	unsigned int _randSeed = 0;
	unsigned int _syncErrCode = 0;
	bool endTestBool = false;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
RegTestFactory::RegTestFactory():
    CapFactory("DiagSupport.RegisterTest")
{
	if (this != &_regTstFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::RegTestFactory() only supports singleton existence.",
					 "Multiple existence requested");

	Cosmos::CapDriverAnyCallback<RegTestEngine,RegTestFactory> *rsrcCb;
	add(rsrcCb = new Cosmos::CapDriverAnyCallback<RegTestEngine,RegTestFactory>(tRsrc,this));
	rsrcCb->addArea(&RegTestEngine::setRsrc, 0);
	rsrcCb->addS(&RegTestEngine::setRsrc, &RegTestEngine::getRsrc);

    add(new Cosmos::CapDriverInvokeCallback<RegTestEngine,RegTestFactory>(tRun,    this, &RegTestEngine::doRegTest));
    add(new Cosmos::CapDriverInvokeCallback<RegTestEngine,RegTestFactory>(tClrStp, this, &RegTestEngine::clearSetup));
    add(new Cosmos::CapDriverBCallback<RegTestEngine,RegTestFactory>     (tStats,  this, 0, &RegTestEngine::getFailFlg));
    add(new Cosmos::CapDriverICallback<RegTestEngine,RegTestFactory>     (tFCount, this, 0, &RegTestEngine::getFailCnt));
    add(new Cosmos::CapDriverDCallback<RegTestEngine,RegTestFactory>     (tStrtHr, this, 0, &RegTestEngine::getStrtHr));
    add(new Cosmos::CapDriverDCallback<RegTestEngine,RegTestFactory>     (tEndTime,this, 0, &RegTestEngine::getEndTime));
    add(new Cosmos::CapDriverDCallback<RegTestEngine,RegTestFactory>     (tCpuUsed,this, 0, &RegTestEngine::getCpuUsed));
    add(new Cosmos::CapDriverDCallback<RegTestEngine,RegTestFactory>     (tRdBytes,this, 0, &RegTestEngine::getRdBytes));
    add(new Cosmos::CapDriverDCallback<RegTestEngine,RegTestFactory>     (tWrBytes,this, 0, &RegTestEngine::getWrBytes));
    add(new Cosmos::CapDriverICallback<RegTestEngine,RegTestFactory>     (tRandSd, this, &RegTestEngine::setRandSd, 0));
    add(new Cosmos::CapDriverICallback<RegTestEngine,RegTestFactory>     (tLogLmt, this, &RegTestEngine::setLLim,   &RegTestEngine::getLLim));
    add(new Cosmos::CapDriverBCallback<RegTestEngine,RegTestFactory>     (tDlgAll, this, &RegTestEngine::setDlogFlg,&RegTestEngine::getDlogFlg));
    add(new Cosmos::CapDriverBCallback<RegTestEngine,RegTestFactory>     (tExitOnF, this, &RegTestEngine::setExitFFlg,&RegTestEngine::getExitFFlg));
    add(new Cosmos::CapDriverSCallback<RegTestEngine,RegTestFactory>     (tOutLog, this, &RegTestEngine::setOutput, &RegTestEngine::getRsltLog));
    add(new Cosmos::CapDriverSCallback<RegTestEngine,RegTestFactory>     (tTFlgs,  this, &RegTestEngine::setTFlags, &RegTestEngine::getTFlags));
    add(new Cosmos::CapDriverSCallback<RegTestEngine,RegTestFactory>     (tSRType, this, &RegTestEngine::setSRType, &RegTestEngine::getSRType));
    add(new Cosmos::CapDriverSCallback<RegTestEngine,RegTestFactory>     (tSEType, this, &RegTestEngine::setSEType, &RegTestEngine::getSEType));
    add(new Cosmos::CapDriverSCallback<RegTestEngine,RegTestFactory>     (tSMods,  this, &RegTestEngine::setSMods,  &RegTestEngine::getSMods));
    add(new Cosmos::CapDriverSCallback<RegTestEngine,RegTestFactory>     (tSBuss,  this, &RegTestEngine::setSBusNam,&RegTestEngine::getSBusNam));
    add(new Cosmos::CapDriverSCallback<RegTestEngine,RegTestFactory>     (tSRegs,  this, &RegTestEngine::setSRName, &RegTestEngine::getSRName));
    add(new Cosmos::CapDriverSCallback<RegTestEngine,RegTestFactory>     (tDspTbl, this, &RegTestEngine::setDispTbl,&RegTestEngine::getDispTbl));
    add(new Cosmos::CapDriverICallback<RegTestEngine,RegTestFactory>     (tLoopCnt,this, &RegTestEngine::setLoopCnt,&RegTestEngine::getLoopCnt));
    add(new Cosmos::CapDriverICallback<RegTestEngine,RegTestFactory>     (tRunTime,this, &RegTestEngine::setRunTime,&RegTestEngine::getRunTime));
    add(new Cosmos::CapDriverSCallback<RegTestEngine,RegTestFactory>     (tBusChk, this, &RegTestEngine::doBusChk,  &RegTestEngine::getBusChk));

    add(new Cosmos::CapDriverSCallback<RegTestEngine,RegTestFactory>     (tRRName, this, &RegTestEngine::setRegOName, &RegTestEngine::getRegOName));
    add(new Cosmos::CapDriverSCallback<RegTestEngine,RegTestFactory>     (tRTFlgs, this, 0, &RegTestEngine::getRegTFlags));
    add(new Cosmos::CapDriverSCallback<RegTestEngine,RegTestFactory>     (tRPName, this, 0, &RegTestEngine::getRegPartName));
}

RegTestFactory::~RegTestFactory()
{
}

void RegTestFactory::doInit(Cosmos::CapContext&)
{
}

void RegTestFactory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &RegTestFactory::getDescription() const
{
    return myDesc;
}

RegTestEngine *RegTestFactory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	RegTestEngine *drv(static_cast<RegTestEngine*>(cxt.getDriver(this)));
	if (!drv) cxt.setDriver(this, drv = new RegTestEngine(cxt)); // Create driver for this context.
    return drv;
}

void RegTestFactory::randomSeed(Cosmos::ulong64 val)
{
	Cosmos::Mutex::Lock lock(_rootMu);
	_randSeed = (unsigned int) val;
}

Cosmos::ulong64 RegTestFactory::randomData() 
{
	union {
		Cosmos::ulong64 full;
		unsigned short  part[4];
	} regData;				// Use splitter method to create random data pattern.
	Cosmos::Mutex::Lock lock(_rootMu);
	regData.part[0] = rand_r(&_randSeed);
	regData.part[1] = rand_r(&_randSeed);
	regData.part[2] = rand_r(&_randSeed);
	regData.part[3] = rand_r(&_randSeed);
	return regData.full;
}

bool RegTestFactory::endTest()
{
	return endTestBool;
}

void RegTestFactory::setEndTest(bool val)
{
	endTestBool= val;
}

//--------------------------------------------------------------------------------------
RegTestEngine::SyncCode::~SyncCode()
{
}

RegTestEngine::SyncCode::SyncCode():
	_code(0)
{
}

RegTestEngine::SyncCode::SyncCode(const RegTestEngine::SyncCode &rhs):
	_code(rhs._code)
{
}

RegTestEngine::SyncCode &RegTestEngine::SyncCode::operator=(const RegTestEngine::SyncCode &rhs)
{
	if (this != &rhs) _code = rhs._code;
	return *this;
}

unsigned int RegTestEngine::SyncCode::activate()
{
	if (_code == 0) {
		Cosmos::Mutex::Lock lock(_rootMu);
		_code = ++_syncErrCode;
	}
	return _code;
}

void RegTestEngine::SyncCode::clear()
{
	_code = 0;
}

unsigned int RegTestEngine::SyncCode::value() const
{
	return _code;
}

namespace LTXC { namespace Core { namespace TestSupport {
	std::ostream &operator<<(std::ostream &ostr, RegTestEngine::SyncCode &rhs)
	{
		if (rhs._code > 0) {
			ostr<<" Sync"<<std::hex<<rhs._code<<std::dec;
			rhs.clear();
		}
		return ostr;
	}
}}}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
RegTestEngine::RegTestItem::RegTestItem(RegTestEngine::RegTestGroup &pGrp, const Core::ResourceItem &rItm):
	_parGroup(pGrp), _rItem(rItm), _writeVal(0), _readVal(0), _expect(0), _flags(0)
{
}

RegTestEngine::RegTestItem::~RegTestItem()
{
}

Cosmos::long64 RegTestEngine::RegTestItem::getSelfKey() const
{
	union { 
		Cosmos::long64 whole;
		int            itbl[2];
	} key;
	const RegisterObj &rObj(getRegObj());
	Cosmos::Token tok(rObj.getBusName().c_str());
	key.itbl[1] = _rItem.getRsrcNum() + ((int) tok.key());
	key.itbl[0] = rObj.getAddr();
	return key.whole;
}

Cosmos::long64 RegTestEngine::RegTestItem::getPairKey() const
{
	unsigned int pAddr(getRegObj().getPartnerAddr());
	if (!pAddr) return 0;
	union { 
		Cosmos::long64 whole;
		int            itbl[2];
	} key;
	key.itbl[1] = _rItem.getRsrcNum();
	key.itbl[0] = pAddr;
	return key.whole;
}

const Core::TestSupport::RegisterObj &RegTestEngine::RegTestItem::getRegObj() const
{
	return _parGroup.getRegObj();
}

void RegTestEngine::RegTestItem::initForTest(int tFlags, const Core::ResourceId *grpId)
{	
	if ((grpId) && (tFlags & TestWithPart)) _self = grpId;
	else  _self  = &_rItem;
	_flags = 0;
}

void RegTestEngine::RegTestItem::setExpect(Cosmos::ulong64 val)
{	
	if (getRegObj().getTypeFlags() & RegisterObj::InvertRd)
		val = ~val;
	_expect = val & getRegObj().getMask();
}

void RegTestEngine::RegTestItem::write(Core::Register &reg, Cosmos::ulong64 val)
{ 
	
	_wRsrc = *_self;
	const RegisterObj &rObj(getRegObj());
	rObj.selectBus(reg,_wRsrc);
	rObj.dataWrite(reg, val);
	_writeVal = val & rObj.getMask();
	if (rObj.getTypeFlags() & RegisterObj::InvertRd)
		_expect = ~_writeVal & rObj.getMask();
	else _expect = _writeVal;
}

bool RegTestEngine::RegTestItem::verify(Core::Register &reg)
{ 
	_rRsrc = *_self;
	const RegisterObj &rObj(getRegObj());
	rObj.selectBus(reg,_rRsrc);
	_readVal = rObj.dataRead(reg);
	if (!(_readVal ^ _expect)) return false; // Matched expected.
	_flags |= FailedMark;
	return true;
}

bool RegTestEngine::RegTestItem::needsUpd(const Core::Resource &rsrc)
{ 
	return rsrc.getSiteRsrcs().hasIntersect(_rItem.getMask()) && rsrc.hasIntersect(_rItem);
}

void RegTestEngine::RegTestItem::writeUpd(const Core::Resource &rsrc, Cosmos::ulong64 val)
{ 
	_wRsrc = rsrc;
	_writeVal = val & getRegObj().getMask();
	if (needsUpd(rsrc)) _expect = _writeVal;
}

bool RegTestEngine::RegTestItem::verifyUpd(const Core::Resource &rsrc, Cosmos::ulong64 val)
{ 
	_rRsrc = rsrc;
	_readVal  = val & getRegObj().getMask();
	if (!(_readVal ^ _expect)) return false; // Matched expected.
	_flags |= FailedMark;
	return true;
}

namespace {
	int getRBusIndex(const Core::InstrumentBusSM::RegBusTable &bTbl, Core::RegisterBus &bus) {
		for(unsigned int i(0); i < bTbl.size(); ++i)
			if (bTbl[i] == &bus) return i;
		return -1;
	}
}

std::ostream &RegTestEngine::RegTestItem::printBusId(std::ostream &ostr, const Resource &rsrc) const
{
	Core::RegisterBus *rbus(rsrc.currRegisterBus());
	const Core::InstrumentInfo *iInfo(rsrc.currInstrInfo());
	if (iInfo && !getRegObj().getBusName().empty())
		rbus = &iInfo->getInstr().getRegisterBusByName(getRegObj().getBusName());

	Cosmos::BitMask bmsk;
	rsrc.constructMask(bmsk);
	int rz(6);
	int rbase(0);
	if (rbus) {
		int bIdx(-1);
		if (iInfo) {
			bIdx = getRBusIndex(iInfo->getInstr().getBus().getRegBuses(), *rbus);
			if (bIdx >= 0) {
				ostr <<"S"<<std::setfill('0')<<std::setw(2)<<iInfo->getSlotId()
					 <<"."<<bIdx<<std::setfill(' ');
				rz = 5;
			}
				
		}
		rbase = rbus->getBaseRsrc();
		if (bIdx < 0) 
			ostr <<"B"<<std::setfill('0')<<std::setw(3)<<rbus->getUid()<<std::setfill(' ');
	}
	else ostr << "NULL";

	if (bmsk.isSingle()) ostr<<std::setw(rz)<<bmsk.first()-rbase;
	else if (bmsk.isMulti()) ostr<<std::setw(rz)<<"Grp";
	else ostr<<std::setw(rz)<<"Noop";

	return ostr;
}

//-----------------------------------------------------------------------------
/* Print RegTestItem info into a stream operator as: 
============== printWrite ======================   =========================== printRead ===============================================
BusId Rsrc   Func Name          =====Write======   BusId Rsrc   Func Name          ======Read======  =====Expect=====   ======Diff======
S12.3 1000 020406 a234567890123 -d64-d48-d32-d16 |  12.3 1000 020406 alujsououfoeu -d64-d48-d32-d16  -d64-d48-d32-d16 | -d64-d48-d32-d16 
*/
std::ostream &RegTestEngine::RegTestItem::printWr(std::ostream &str) const
{
	const RegisterObj &rObj(getRegObj());
	const std::string &name(rObj.getName());
	int nibs(rObj.getNibbles());
	printBusId(str, _wRsrc);
	str <<std::hex<<std::setw(7)<<rObj.getAddr()<<' ';
	// Self print the name to force truncation.
	for(unsigned int i = 0; (i < 13); i++) str << ((i >= name.length()) ? ' ' : name[i]);
	str <<std::setw(17-nibs)<<' '
		<<std::setfill('0')
		<<std::setw(nibs)<<_writeVal
		<<" | "
		<<std::setfill(' ')<<std::dec;
	return str;
}

std::ostream &RegTestEngine::RegTestItem::printRd(std::ostream &str) const
{
	Cosmos::ulong64 diff = _expect ^ _readVal;
	const RegisterObj &rObj(getRegObj());
	const std::string &name(rObj.getName());
	int nibs(rObj.getNibbles());
	printBusId(str, _rRsrc);
	str <<std::hex<<std::setw(7)<<rObj.getAddr()<<' ';
	// Self print the name to force truncation.
	for(unsigned int i = 0; (i < 13); i++) str << ((i >= name.length()) ? ' ' : name[i]);
	str <<std::setw(17-nibs)<<' '<<std::setfill('0')
		<<std::setw(nibs)<<_readVal<<std::setfill(' ')
		<<std::setw(18-nibs)<<' '<<std::setfill('0')
		<<std::setw(nibs)<<_expect<<std::setfill(' ')
		<<" |";
	if (diff)
		str <<std::setw(17-nibs)<<' '<<std::setfill('0')
			<<std::setw(nibs)<<diff<<std::setfill(' ');

	str <<std::setfill(' ')<<std::dec;
	return str;
}

std::ostream &RegTestEngine::RegTestItem::print(std::ostream &str) const
{
	str <<std::hex<<std::setfill('0')
		<<"  0x"<<std::setw(8)<<getSelfKey()
		<<std::dec<<std::setfill(' ')
		<<" = "<<getRegObj()<<" / "<<_rItem<<std::endl;
	return str;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
RegTestEngine::SelectedReg::SelectedReg(Core::HWContext &hwc, const Core::TestSupport::RegisterObj &pObj):
	_myReg(pObj)
{
	const ResourceItem *rItem(&ResourceManager::Reference().getNullResourceItem());
	Resource rsrc(pObj.getRsrcId());
	rsrc &= hwc.getResource();
	while(true) {
		rItem = &_myReg.getNextRsrcItem(rsrc, *rItem);
		if (rItem->getMask().empty()) break;
		_rsrcList += rItem->getRsrcNum();
	}
}

RegTestEngine::SelectedReg::~SelectedReg()
{
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
RegTestEngine::RegTestGroup::RegTestGroup(const RegTestGroup &rhs):
	_myReg(rhs._myReg), _testRsrc(rhs._testRsrc), _rsrcList(rhs._rsrcList)
{
	for(RegItemList::const_iterator itr(rhs._itemList.begin()); itr != rhs._itemList.end(); ++itr) 
		_itemList.push_back(new RegTestItem(*this, (*itr)->getRsrcItem()));
}

RegTestEngine::RegTestGroup::RegTestGroup(): _myReg(0)
{
}

RegTestEngine::RegTestGroup::~RegTestGroup()
{
	for(RegItemList::iterator itr(_itemList.begin()); itr != _itemList.end(); ++itr) 
		delete (*itr);
}

void RegTestEngine::RegTestGroup::accum(const SelectedReg *sReg)
{
	if (!_myReg) _myReg = &sReg->getRegObj();
	else if (_myReg->getAddr() != sReg->getRegObj().getAddr())
		COSMOS_THROW(Cosmos::RuntimeError, "RegTestGroup() accum of non-matched function#'s.","");

	for(Cosmos::BitMask::iterator itr(sReg->getRsrcList().begin()); !itr.atEnd(); ++itr) {
		if (!_rsrcList[*itr]) {
			_rsrcList += *itr;
			const ResourceItem &rItem(ResourceManager::Reference().getResourceItem(*itr));
			_itemList.push_back(new RegTestItem(*this, rItem));
		}
	}
}

void RegTestEngine::RegTestGroup::init(const Core::ResourceId &rId)
{
	_testRsrc = rId;
}

const Core::TestSupport::RegisterObj &RegTestEngine::RegTestGroup::getRegObj() const
{
	if (_myReg) return *_myReg;
	COSMOS_THROW(Cosmos::RuntimeError, "RegTestGroup() get of uninitialized regObject.","");
}

void RegTestEngine::RegTestGroup::write(const Core::Resource &rsrc, 
										Core::Register &reg, Cosmos::ulong64 val)
{
	const RegisterObj &rObj(getRegObj());
	rObj.selectBus(reg, rsrc);
	rObj.dataWrite(reg, val);
	for(RegItemList::iterator itr(_itemList.begin()); itr != _itemList.end(); ++itr) 
		(*itr)->writeUpd(rsrc, val);
}

bool RegTestEngine::RegTestGroup::verify(const Core::Resource &rsrc, Core::Register &reg)
{
	const RegisterObj &rObj(getRegObj());
	rObj.selectBus(reg, rsrc);
	Cosmos::ulong64 rVal(rObj.dataRead(reg));
	bool failed(false);
	for(RegItemList::iterator itr(_itemList.begin()); itr != _itemList.end(); ++itr) 
		if ((*itr)->needsUpd(rsrc)) failed |= (*itr)->verifyUpd(rsrc, rVal);
	return failed;
}

void RegTestEngine::RegTestGroup::initForTest(Core::HWContext &hwc) const
{
	const RegisterObj &rObj(getRegObj());
	Register &reg(hwc.getRegister());
	rObj.selectBus(reg, _testRsrc);
	rObj.initForTest(reg);
}

void RegTestEngine::RegTestGroup::restoreAfterTest(Core::HWContext &hwc) const
{
	const RegisterObj &rObj(getRegObj());
	Register &reg(hwc.getRegister());
	rObj.selectBus(reg, _testRsrc);
	rObj.restoreAfterTest(reg);
}

std::ostream &RegTestEngine::RegTestGroup::print(std::ostream &str) const
{
	str <<"Grp:"<<getRegObj()<<" / "<<_testRsrc.getName()<<", Rsrcs:"<<_rsrcList<<std::endl;
	for(RegItemList::const_iterator itr(_itemList.begin()); itr != _itemList.end(); ++itr) 
		(*itr)->print(str);
	return str;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
RegTestEngine::RegTestEngine(Cosmos::CapContext &cxt):
	CapDriver(_regTstFactory), _drvName("testEng"), _hwContext(TesterBusCap::getHWC(cxt)), 
	_oStream(0), _sStream(0), _doitCount(0), _runningTime(0), _logLimit(0), _wrCount(0), _rdCount(0), 
	_failCount(0), _testFailCount(0), _refHourMark(0), _endTime(0), _cpuUsage(0),
	_regTypes(0), _excludeTypes(0), _updCount(0), _bldCount(0), 
	_numInstrs(0), _numFuncs(0), _numRsrcs(0), _errSync(0), _selReg(0)
{
	_regTypes  = DefaultRegTypes;
	_testFlags = DefaultTestFlags;
	_logLimit  = DefaultLogLimit;
	_oStream = &_hwContext.getCOut();
}

RegTestEngine::~RegTestEngine()
{
	if (_sStream) delete _sStream;
	for(SelectedList::iterator itr(_selectedList.begin()); itr != _selectedList.end(); ++itr)
		delete (*itr);
}

//--------------------------------------------------------------------------------------
void RegTestEngine::_pauseIfFailed(bool fflg)
{
	if (fflg && (_testFlags & PauseOnFail)) {
		std::cout << "**** Pausing on Fail, Hit return to continue:";
		std::string input;
		std::cin >> input;
	}
}

bool RegTestEngine::_doDlog(bool failed, Cosmos::ulong64 expect, SyncCode &syncCode)
{
	if (failed) {
		_failCount++;
		if (_errSync)
			_hwContext.getRegister().write(_errSync->getAddr(), syncCode.activate());
	}
	if (_testFlags & DatalogAll) return true;
	if (!failed) return false;
	if (_failCount == _logLimit)
		(*_oStream) <<std::endl << "******** Logging disabled, logLimit "<< std::dec<<_logLimit <<" reached.";
	if (_failCount >= _logLimit) return false;
	return true;
}

std::ostream &RegTestEngine::_printHeader()
{
	std::ostream &ostr(*_oStream);
	if (!_needHeader.empty()) {
		ostr << std::endl << _needHeader << std::endl
			 << "-----+----+------+-------------+----------------+|+"
			 << "-----+----+------+-------------+----------------++----------------+|"
			 << std::endl
			 << "BusId Rsrc   Func Name          ===Write Data=== | "
			 << "BusId Rsrc   Func Name          ====ReadData====  ===ExpectData=== | ======Diff======"
			 << std::endl
			 << "-----+----+------+-------------+----------------+|+"
			 << "-----+----+------+-------------+----------------++----------------+|"
			 << std::endl;

		_needHeader = ""; // Set to empty without releasing memory.
	}
	return ostr;
}

//------------------------------------------------------------------------------------------------
bool RegTestEngine::_writeAndVerifyData(RegTestItem *rTst1, Cosmos::ulong64 data1,
										RegTestItem *rTst2, Cosmos::ulong64 data2)
{
	Register &reg(_hwContext.getRegister());
	if (rTst1) rTst1->write(reg, data1), ++_wrCount, ++_rdCount;
	if (rTst2) rTst2->write(reg, data2), ++_wrCount, ++_rdCount; 

	bool fflg1(rTst1 && rTst1->verify(reg));
	bool fflg2(rTst2 && rTst2->verify(reg));
	bool failed(fflg1 || fflg2);
	SyncCode syncCode;
	if (_doDlog(failed, (fflg1 ? rTst1->getExpect() : 
						 fflg2 ? rTst2->getExpect() : 0), syncCode)) {
		bool dlogAll(_testFlags & DatalogAll);
		std::ostream &ostr(_printHeader());
	    if (fflg1 || (dlogAll && (rTst1))) rTst1->printRd(rTst1->printWr(ostr)) << syncCode << std::endl;
	    if (fflg2 || (dlogAll && (rTst2))) rTst2->printRd(rTst2->printWr(ostr)) << syncCode << std::endl;
	    _pauseIfFailed(failed);
	}
	if (fflg1) rTst1->updExpect();
	if (fflg2) rTst2->updExpect();
	return failed;
}

bool RegTestEngine::_regFill_1s_Pattern(RegTestItem *rTst1, RegTestItem *rTst2)
{
	bool failed(false);
	Cosmos::ulong64 testMask(0);
	if (rTst1) testMask |= rTst1->getRegObj().getMask();
	if (rTst2) testMask |= rTst2->getRegObj().getMask();

	Cosmos::ulong64 testPatt = ~testMask;
	Cosmos::ulong64 nextPatt =  testPatt;
	Cosmos::ulong64 lastPatt = ~testPatt;
	while(nextPatt != lastPatt) { // Fill 1's into field of 0's Right to Left
		failed |= _writeAndVerifyData (rTst1,  nextPatt, rTst2, ~nextPatt);
		testPatt <<= 1;
		testPatt |= 1;
		lastPatt = nextPatt;
		nextPatt = testPatt & testMask;
	}
	return failed;
}

bool RegTestEngine::_regFill_0s_Pattern(RegTestItem *rTst1, RegTestItem *rTst2)
{
	bool failed(false);
	Cosmos::ulong64 testMask(0);
	if (rTst1) testMask |= rTst1->getRegObj().getMask();
	if (rTst2) testMask |= rTst2->getRegObj().getMask();

	Cosmos::ulong64 testPatt =  testMask;
	Cosmos::ulong64 nextPatt =  testPatt;
	Cosmos::ulong64 lastPatt = ~testPatt;
	while(nextPatt != lastPatt) { // Fill 0's into field of 1's Right to Left
		failed |= _writeAndVerifyData (rTst1,  nextPatt, rTst2, ~nextPatt);
		testPatt <<= 1;
		lastPatt = nextPatt;
		nextPatt = testPatt & testMask;
	}
	return failed;
}

//--------------------------------------------------------------------------------------
bool RegTestEngine::_checkForXtalk (const std::string &name, RegTestItem *rTst1, RegTestItem *rTst2, bool pwrite)
{
	Register &reg(_hwContext.getRegister());
	bool failed(false);
	bool dlogAll(_testFlags & DatalogAll);
	if (dlogAll) _needHeader = name;
	bool pairPrint = !(pwrite || dlogAll);
	if (rTst2) pwrite = 0;
	for(RegItemMap::iterator itr(_regMap.begin()); itr != _regMap.end(); ++itr) {
		bool fflg(itr->second->verify(reg)); ++_rdCount;
		failed |= fflg;
		SyncCode syncCode;
		if (_doDlog(fflg, itr->second->getExpect(), syncCode)) {
			if (pairPrint && fflg) {
				pairPrint = false;
				std::ostream &ostr(_printHeader());
				if (rTst1) rTst1->printWr(ostr) << syncCode << std::endl;
				if (rTst2) rTst2->printWr(ostr) << syncCode << std::endl;
			}
			if (fflg || dlogAll) {
				std::ostream &ostr(_printHeader());
				if (pwrite) rTst1->printWr(ostr);
				else ostr << " cross talk write                                | ";
				itr->second->printRd(ostr) << syncCode << std::endl;
				_pauseIfFailed(fflg);
			}
		}
		if (fflg) itr->second->updExpect();
	}
	return failed;
}

bool RegTestEngine::_doRandomFill()
{
	Register &reg(_hwContext.getRegister());
	bool failed(false);
	_needHeader = "  Random Data Fill & Verify";
	for(RegItemMap::iterator itr(_regMap.begin()); itr != _regMap.end(); ++itr)
		itr->second->write(reg, RegTestFactory::randomData()), ++_wrCount;

	for(RegItemMap::iterator itr(_regMap.begin()); itr != _regMap.end(); ++itr) {
		RegTestItem *rTst(itr->second); ++_rdCount;
		bool fflg = rTst->verify(reg);
	    failed |= fflg;
		SyncCode syncCode;
	    if (_doDlog(fflg, rTst->getExpect(), syncCode)) 
			rTst->printRd(rTst->printWr(_printHeader())) << syncCode << std::endl;

		_pauseIfFailed(fflg);
		if (fflg) rTst->updExpect();
	}
	return failed;
}

//------------------------------------------------------------------------------------------------
bool RegTestEngine::_groupRead(const Core::TestSupport::RegisterObj &rObj, const Core::Resource &rsrc, 
							   const std::string &rName, Cosmos::ulong64 expect, RegTestEngine::RegTestItem *wrTst)
{
	Register &reg(_hwContext.getRegister());
	bool failed(false);

	rObj.selectBus(reg, rsrc); ++_rdCount;
	Cosmos::ulong64 rVal(rObj.dataRead(reg));
	if (wrTst) {
		failed |= wrTst->verifyUpd(rsrc, rVal);
		SyncCode syncCode;
		if (_doDlog(failed, wrTst->getExpect(), syncCode))
			wrTst->printRd(wrTst->printWr(_printHeader())) << syncCode << std::endl;
		if (failed) wrTst->updExpect();
	}
	else {
		Cosmos::ulong64 diff = rVal ^ expect;
		failed |= (diff != 0);
		SyncCode syncCode;
		if (_doDlog(failed, expect, syncCode)) {
			const std::string &name(rObj.getName());
			int nibs(rObj.getNibbles());
			std::ostream &ostr(_printHeader());

			ostr << "  Wired-Or Read, Rsrcs[";
			// Self print the rsrcName to force truncation.
			unsigned int i(0);
			for(i=0; ((i < 35) && (i < rName.length())); i++) ostr <<rName[i];
			ostr <<']'<<std::setw(36-i)<<' '<<":"
				 <<std::hex<<std::setw(7)<<rObj.getAddr()<<' ';
			// Self print the name to force truncation.
			for(i=0; (i < 13); i++) ostr << ((i >= name.length()) ? ' ' : name[i]);
			ostr <<std::setw(17-nibs)<<' '<<std::setfill('0')
				 <<std::setw(nibs)<<rVal<<std::setfill(' ')
				 <<std::setw(18-nibs)<<' '<<std::setfill('0')
				 <<std::setw(nibs)<<expect<<std::setfill(' ')
				 <<" |";
			if (diff)
				ostr <<std::setw(17-nibs)<<' '<<std::setfill('0')
					 <<std::setw(nibs)<<diff;
			ostr <<std::setfill(' ')<<std::dec
				 << syncCode << std::endl;
		}
	}
	_pauseIfFailed(failed);
	return failed;
}

//------------------------------------------------------------------------------------------------
bool RegTestEngine::_testRegPattern()
{
	const std::string name = "  Register Pattern Test";
	bool failed(false);
	bool dlogAll(_testFlags & DatalogAll);
	_needHeader=name;
	if (_testFlags & TestByPairs)
		for(PairTbl::iterator itr(_pairTbl.begin()); itr != _pairTbl.end(); ++itr) {
			RegTestItem *rTst1(_regMap[itr->first]);
			RegTestItem *rTst2(_regMap[itr->second]);

			if (dlogAll && _needHeader.empty()) _needHeader=name;
			failed |= _regFill_1s_Pattern (rTst1, rTst2);
			if (_testFlags & CheckXtalk) 
				failed |= _checkForXtalk ("     Checking for pattern crossTalk", rTst1, rTst2, 0);

			if (dlogAll && _needHeader.empty()) _needHeader=name;
			failed |= _regFill_0s_Pattern (rTst1, rTst2);
			if (_testFlags & CheckXtalk) 
				failed |= _checkForXtalk ("     Checking for pattern crossTalk", rTst1, rTst2, 0);

			if (_testFlags & CheckXtalk) // Restore reg pair with Random Data for crosstalk by others.
				failed |= _writeAndVerifyData(rTst1, RegTestFactory::randomData(), 
											  rTst2, RegTestFactory::randomData());
			rTst1->markPattTested();
			rTst2->markPattTested(); 
		}

	// Test remaining registers that were not tested in pairs.
	for(RegItemMap::iterator itr(_regMap.begin()); itr != _regMap.end(); ++itr) 
		if (!itr->second->pattTested()) {
			RegTestItem *rTst(itr->second);

			if (dlogAll && _needHeader.empty()) _needHeader=name;
			failed |= _regFill_1s_Pattern (rTst, 0);
			if (_testFlags & CheckXtalk) 
				failed |= _checkForXtalk ("     Checking for pattern crossTalk", rTst, 0, 0);

			if (dlogAll && _needHeader.empty()) _needHeader=name;
			failed |= _regFill_0s_Pattern (rTst, 0);
			if (_testFlags & CheckXtalk) 
				failed |= _checkForXtalk ("     Checking for pattern crossTalk", rTst, 0, 0);

			if (_testFlags & CheckXtalk) // Restore reg pair with Random Data for crosstalk by others.
				failed |= _writeAndVerifyData (rTst, RegTestFactory::randomData(), 0, 0);
			rTst->markPattTested();
		}
	return failed;
}

//------------------------------------------------------------------------------------------------
bool RegTestEngine::_testParticipateSelf()
{
	Register &reg(_hwContext.getRegister());
	bool failed(false);
	bool lclheader(true);
	_needHeader = "  Register Participate Test, Self";
	for(RegItemMap::iterator itr(_regMap.begin()); itr != _regMap.end(); ++itr) {
		RegTestItem *rTst(itr->second);
		RegTestGroup &pGrp(rTst->getRegGroup());
		Resource rsrc(*_selfPartMap[&rTst->getRsrcItem()]);
		pGrp.write(rsrc, reg, RegTestFactory::randomData()); ++_wrCount;
		failed |= _checkForXtalk ("     Participate self checking, including crossTalk", rTst, 0, 1);
	}
	return (failed);
}

bool RegTestEngine::_testParticipateOthers()
{
	Register &reg(_hwContext.getRegister());
	bool failed(false);
	_needHeader = "  Register Participate Test, Others";
	Resource rsrc;
	for(RegItemMap::iterator itr(_regMap.begin()); itr != _regMap.end(); ++itr) {
		RegTestItem *rTst(itr->second);
		RegTestGroup &pGrp(rTst->getRegGroup());
		rsrc  = *_groupPartMap[pGrp.getRsrcList()];
		rsrc -= rTst->getRsrcItem();
		if (rsrc.empty()) continue;
		pGrp.write(rsrc, reg, RegTestFactory::randomData()); ++_wrCount;
		failed |= _checkForXtalk ("     Participate others checking, including crossTalk", rTst, 0, 1);
	}
	return failed;
}

bool RegTestEngine::_testParticipateWireOrRead()
{
	bool dlogAll(_testFlags & DatalogAll);
	bool failed(false);
	bool first(true);
	_needHeader = "  Register Participate Test, Wire OR'd read";
	for(RegGroupMap::iterator gItr(_groupMap.begin()); gItr != _groupMap.end(); ++gItr) {
		RegTestGroup &regGrp(gItr->second);
		const Resource &grpRsrcs(regGrp.getTestRsrc());
		const RegItemList &regList(regGrp.getTestItems());
		int tFlags = regGrp.getRegObj().getTypeFlags();
		if ((tFlags & RegisterObj::NoWireOrRd) ||
			(regList.size() <= 1)) continue; // No capability to test WireOR read with single resource registers.

		if (dlogAll && !first) _needHeader = "  Register Participate Test, Wire OR'd read";
		first= false;
								// First clear all registers in group.
		for(RegItemList::const_iterator itr(regList.begin()); itr != regList.end(); ++itr)
			failed |= _writeAndVerifyData(*itr, 0, 0, 0);

								// GroupRead, verify all zero's
		failed |= _groupRead(regGrp.getRegObj(), grpRsrcs, "AllRsrcs", 0, 0);
		
								// One-by-one update 1 register in group with data and groupRead it.
		for(RegItemList::const_iterator itr(regList.begin()); itr != regList.end(); ++itr) {
			RegTestItem *reg(*itr);
			Cosmos::ulong64 wrData = RegTestFactory::randomData();
			failed |= _writeAndVerifyData(reg, wrData, 0, 0);
			failed |= _groupRead(regGrp.getRegObj(), grpRsrcs, "AllRsrcs", wrData, reg);
			failed |= _writeAndVerifyData(reg, 0, 0, 0); // Restore to zero for next rsrc.
		}

		int patIdx = 0;			// Update all registers in group with pattern.
		for(RegItemList::const_iterator itr(regList.begin()); itr != regList.end(); ++itr)
			failed |= _writeAndVerifyData(*itr, getWireOrPat(patIdx++), 0, 0);

		Resource rsrc;
		RegTestItem *prevReg(0); // Now do a group read in two-by two pairs.
		for(RegItemList::const_iterator itr(regList.begin()); itr != regList.end(); ++itr) {
			RegTestItem *reg(*itr);
			if (prevReg) {
				std::stringstream orD_rsrcs;
				orD_rsrcs <<std::hex<<std::setfill('0')
						  <<std::setw(4)<<reg->getRsrcItem().getRsrcNum()<<'|'
						  <<std::setw(4)<<prevReg->getRsrcItem().getRsrcNum()
						  <<std::dec<<std::setfill(' ');

				rsrc  = reg->getRsrcItem();
				rsrc |= prevReg->getRsrcItem();

				failed |= _groupRead(regGrp.getRegObj(), rsrc, orD_rsrcs.str(),
									 (reg->getExpect() | prevReg->getExpect()), 0);
			}
			prevReg = reg;
		}
								// Restore Random data to registers.
		for(RegItemList::const_iterator itr(regList.begin()); itr != regList.end(); ++itr)
			failed |= _writeAndVerifyData(*itr, RegTestFactory::randomData(), 0, 0);
	}
	return failed;
}

//------------------------------------------------------------------------------------------------
void RegTestEngine::_rebuildTables()
{
	if (_bldCount == _updCount) return;

	std::set<int> instIds;
	std::set<int> funcIds;
	std::set<int> rsrcIds;
	_regMap.clear(); // Clear run-tables for rebuild.
	_pairTbl.clear();
	unsigned int gCnt(1);

	// First find errSync register we will use.  It is first one detected.
	_errSync = 0;
	for(InstrTypeRsrcIter tItr(_hwContext.getResource()); !tItr.atEnd() && !_errSync; ++tItr) {
		const RegisterSet &rList(InstrItemRsrcIter(*tItr).getInstrument().getRegTestSet());
		for(RegisterSet::const_iterator rItr(rList.begin()); rItr != rList.end() && !_errSync; ++rItr)
			if (rItr->getTypeFlags() & RegisterObj::WrErrSync) _errSync = &(*rItr);
	}

	// Clear current setup and rebuild accumulated list.
	_groupMap.clear();
	for(SelectedList::iterator itr(_selectedList.begin()); itr != _selectedList.end(); ++itr)
		_groupMap[&(*itr)->getRegObj()].accum(*itr);

	for(RegGroupMap::iterator gItr(_groupMap.begin()); gItr != _groupMap.end(); ++gItr) {
		const RegItemList &regList(gItr->second.getTestItems());
		funcIds.insert(gItr->second.getRegObj().getAddr());
		for(RegItemList::const_iterator itr(regList.begin()); itr != regList.end(); ++itr) {
			const ResourceItem &rItem((*itr)->getRsrcItem());
			// Insert the RegTestItem into the regMap which is used as 
			//  the main control table the register test is run from.
			_regMap[(*itr)->getSelfKey()] = (*itr);

			rsrcIds.insert(rItem.getRsrcNum());
			instIds.insert(rItem.getInstrTypeInfo().getTypeId());

			SelfPartMap::iterator pItr(_selfPartMap.find(&rItem));
			if (pItr == _selfPartMap.end()) {
				int rNum(rItem.getRsrcNum()); // New RsrcItem, make a new self participate location for it.
				Cosmos::BitMask tMsk;
				tMsk += 0x100;	// Add in the Thif resource so it is not a single value location,
				tMsk += rNum;	//  this will assure that a participate location is made.
				std::stringstream sstr;
				sstr << getName()<<"RG_"<<std::hex<<rNum<<std::dec;
				_selfPartMap[&rItem] = &ResourceManager::Reference().createResourceGroup(sstr.str(), tMsk);
			}
		}
		const Cosmos::BitMask &gMsk(gItr->second.getRsrcList());
		GroupPartMap::iterator mItr(_groupPartMap.find(gMsk));
		if (mItr == _groupPartMap.end()) {
			// New RsrcGroup, make a new participate location for it.
			std::stringstream sstr;
			sstr << getName()<<'T'<<_hwContext.getRegister().getThreadInfo().getId()<<"_Grp"<<gCnt; ++gCnt;
			_groupPartMap[gMsk] = &ResourceManager::Reference().createResourceGroup(sstr.str(), gMsk);
		}
		gItr->second.init(*_groupPartMap[gMsk]);
	}
	_numInstrs = instIds.size();
	_numFuncs  = funcIds.size();
	_numRsrcs  = rsrcIds.size();

	// Build Pair table for valid test-pair registers.
	for(RegItemMap::iterator itr(_regMap.begin()); itr != _regMap.end(); ++itr) {
		RegItemMap::iterator pItr(_regMap.find(itr->second->getPairKey()));
		if (pItr != _regMap.end()) {
			Cosmos::long64 a1(itr->first);
			Cosmos::long64 a2(pItr->first);
			if (a1 > a2) a2 = a1, a1 = pItr->first;
			_pairTbl.insert(PairTbl::value_type(a1,a2));
		}
	}
	_bldCount = _updCount;
}

//------------------------------------------------------------------------------------------------
Cosmos::CpuTickTime RegTestEngine::_displaySetupInfo(std::ostream &ostr)
{
	Cosmos::CpuTickTime tMark;
	_refHourMark = tMark.time() / 3600;
	ostr <<std::endl
		 <<"RegTest: StartHour:"<<Cosmos::RealValue(_refHourMark)
		 <<", HwId#"<<_hwContext.getRegister().getThreadInfo().getId()
		 <<", SiteMask= "<<_hwContext.getRegister().getSites()
		 <<", RegTypes: 0x"<<std::hex<<_regTypes<<", 0x"<<_excludeTypes<<std::dec
		 <<std::endl
		 <<"  #Instruments= "<<_numInstrs
		 <<", #Functions= "<<_numFuncs
		 <<", #Resources= "<<_numRsrcs
		 <<", #Items= "<<_regMap.size();

	Cosmos::BitMask testRsrcs;
	for(RegItemMap::iterator itr(_regMap.begin()); itr != _regMap.end(); ++itr)
		testRsrcs += itr->second->getRsrcItem().getRsrcNum();
	ostr <<", TestRsrcs:"<<testRsrcs
		 <<std::endl;

	return tMark;
}

//-----------------------------------------------------------------------------
bool RegTestEngine::_checkBusStatus(std::ostream &ostr)
{
	TesterBus::ErrorStatus errStat;
	if (!TesterBusIf().checkAndClearStatus(errStat, "RegTest")) 
		return false; // No errors, nothing to do.

	ostr<<"RegTest:System bus errors"<<std::endl;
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

//-----------------------------------------------------------------------------
bool RegTestEngine::_doTest(const Cosmos::CpuTickTime &refTMark)
{
	double startTime = Cosmos::CpuTickTime().time(refTMark);
	double fillTime = startTime;
	bool failed = false;
	_wrCount    = 0;
	_rdCount    = 0;
	_failCount  = 0;

	if (_testFlags & CheckXtalk) failed |= _doRandomFill();
	double pattTime = Cosmos::CpuTickTime().time(refTMark);
	fillTime = pattTime - fillTime;

	failed |= _testRegPattern ();
	double partTime = Cosmos::CpuTickTime().time(refTMark);
	pattTime = partTime - pattTime;

	if (_testFlags & CheckPart) {
		failed |= _testParticipateSelf();
		failed |= _testParticipateOthers();
		if (_testFlags & CheckWireOr)
			failed |= _testParticipateWireOrRead();
	}
	double testTime = Cosmos::CpuTickTime().time(refTMark);
	partTime = testTime - partTime;
	testTime = testTime - startTime;

	if (failed || !_runningTime) {
		*_oStream << std::endl
				  <<"  StartTime="<<Cosmos::SecondsValue(startTime)
				  <<", TotalTime="<<Cosmos::SecondsValue(testTime)
				  <<", Wr/Rd/FailCounts: "<<_wrCount<<","<<_rdCount<<","<<_failCount;
		if (_testFlags & CheckXtalk)
			*_oStream <<", Fill="<<Cosmos::SecondsValue(fillTime);
		*_oStream <<", TestTime="<<Cosmos::SecondsValue(pattTime);
		if (_testFlags & CheckPart)
			*_oStream <<", Part="<<Cosmos::SecondsValue(partTime);
		*_oStream << std::endl;
	}

	return failed;
}

//-----------------------------------------------------------------------------
void RegTestEngine::_setTestRsrc(const Core::Resource &rsrc)
{
	if (rsrc.empty())
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  "RegTestEngine.set(Resource) empty resource given",
						  ("Rsrc= "+rsrc.getName()));
	_hwContext.forceResource(rsrc);
}

void RegTestEngine::setRsrc(const Cosmos::Token&, Cosmos::CapContext &value, Cosmos::CapContext &cxt)
{
	const Core::Resource *rsrc(TesterBus::Cap::ResourceCap::Factory::find(value));
	if (!rsrc) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+"setArea(Resource) resource not available"),
						  ("AreaName= "+value.getAreaName()));
	_setTestRsrc(*rsrc);
}

void RegTestEngine::setRsrc(const Cosmos::Token&, const std::string &name, Cosmos::CapContext &cxt, bool vflg)
{
	bool validRsrc;
	Core::Resource rsrc(name, &validRsrc);
	if (!validRsrc)
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+"set(Resource) undefined resource given"),
						  ("Resource= "+name));
	_setTestRsrc(rsrc);
}

void RegTestEngine::getRsrc(const Cosmos::Token&, std::string &name, Cosmos::CapContext &cxt)
{
	_hwContext.getResource().getName();
}

//------------------------------------------------------------------------------------------------
void RegTestEngine::doRegTest(const Cosmos::Token&, Cosmos::CapContext&)
{
	_rebuildTables();

	std::ostream &ostr(*_oStream);
    unsigned int totalWrites = 0;
    unsigned int totalReads  = 0;
    unsigned int totalFails  = 0;
	_testFailCount = 0;
	bool exitOnFail = (_testFlags & ExitOnFail) ? true:false;

	for(RegGroupMap::iterator itr(_groupMap.begin()); itr != _groupMap.end(); ++itr)
		itr->second.initForTest(_hwContext);
	for(RegItemMap::iterator itr(_regMap.begin()); itr != _regMap.end(); ++itr)
		itr->second->initForTest(_testFlags, _selfPartMap[&itr->second->getRsrcItem()]);

	Cosmos::CpuTickTime refTMark(_displaySetupInfo(ostr));
	double cpuRef(Cosmos::BasicThread::getCpuUsage());

	int loopCount = 0;
	do {
		bool failed = _doTest(refTMark);
		totalWrites += _wrCount;   // Accumulate individual run counts.
		totalReads  += _rdCount;
		totalFails  += _failCount;
		if (failed) {
			++_testFailCount;
			if (loopCount > 1)
				ostr << std::endl
					 <<"    LoopCount="<<loopCount
					 <<", FailedLoops="<<_testFailCount
					 <<", RegistersFailed="<<totalFails
					 <<std::endl;
			if (exitOnFail || _testFailCount > 1000)
				RegTestFactory::setEndTest(true);
		}
	}
	while(!RegTestFactory::endTest() && 
		  ((++loopCount < _doitCount) ||
		   (Cosmos::CpuTickTime().time(refTMark) < _runningTime)));
	_endTime   = Cosmos::CpuTickTime().time(refTMark);
	_wrCount   = totalWrites; // Restore counts to total for all runs.
	_rdCount   = totalReads;
	_failCount = totalFails;
	_cpuUsage  = Cosmos::BasicThread::getCpuUsage() - cpuRef;

	for(RegGroupMap::iterator itr(_groupMap.begin()); itr != _groupMap.end(); ++itr)
		itr->second.restoreAfterTest(_hwContext);

	ostr <<std::endl
		 <<"  Register Test: " << ((_testFailCount)?"****FAILED****":"++++Passed++++")
		 <<", Total: #Writes="<<_wrCount
		 <<", #Reads=" <<_rdCount;
	if (_failCount > 0) ostr<<", FailedReads="<<_failCount;
	if (loopCount  > 1) ostr<<", LoopCount="<<loopCount;
	Cosmos::BitMask failedRsrcs;
	for(RegItemMap::iterator itr(_regMap.begin()); itr != _regMap.end(); ++itr)
		if (itr->second->failed()) 
			failedRsrcs += itr->second->getRsrcItem().getRsrcNum();
	if (failedRsrcs.any())
		ostr<<", Failed Rsrc's:"<<failedRsrcs;
	ostr<<std::endl;
}

//------------------------------------------------------------------------------------------------
void RegTestEngine::_dispTables(std::ostream &ostr)
{
	_rebuildTables();

	_displaySetupInfo(ostr);
	ostr <<std::endl
		 <<"RegGroupList: NumItems="<<_groupMap.size()<<std::endl;
	for(RegGroupMap::iterator gItr(_groupMap.begin()); gItr != _groupMap.end(); ++gItr)
		gItr->second.print(ostr)<<std::endl;

	ostr <<std::endl
		 <<"RegMap: NumItems="<<_regMap.size()<<std::endl;
	for(RegItemMap::iterator itr(_regMap.begin()); itr != _regMap.end(); ++itr)
		ostr<<std::hex<<std::setfill('0')
			<<"  0x"<<std::setw(12)<<itr->first
			<<std::hex<<std::setfill(' ')
			<<"  "<<itr->second->getRegObj()<<std::endl;

	ostr <<std::endl
		 <<"PairTbl: NumItems="<<_pairTbl.size()<<std::endl;
	for(PairTbl::iterator itr(_pairTbl.begin()); itr != _pairTbl.end(); ++itr) 
		ostr<<std::hex<<std::setfill('0')
			<<"  0x"<<std::setw(12)<<itr->first
			<<" / 0x"<<std::setw(12)<<itr->second
			<<std::dec<<std::setfill(' ')
			<<std::endl;

	ostr <<std::endl
		 <<"SelfPartTbl: NumItems="<<_selfPartMap.size()<<std::endl;
	for(SelfPartMap::iterator itr(_selfPartMap.begin()); itr != _selfPartMap.end(); ++itr) 
		ostr<<"  "<<*(itr->first)
			<<" == "<<*(itr->second)
			<<std::endl;

	ostr <<std::endl
		 <<"GroupPartTbl: NumItems="<<_groupPartMap.size()<<std::endl;
	for(GroupPartMap::iterator itr(_groupPartMap.begin()); itr != _groupPartMap.end(); ++itr) 
		ostr<<"  "<<itr->first
			<<" == "<<*(itr->second)
			<<std::endl;

	ostr <<std::endl;
}

void RegTestEngine::setDispTbl(const Cosmos::Token&, const std::string&,  Cosmos::CapContext&, bool)
{
	_dispTables(_hwContext.getCOut());
}

void RegTestEngine::getDispTbl(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	_dispTables(sstr);
	val = sstr.str();
}

//------------------------------------------------------------------------------------------------
void RegTestEngine::clearSetup(const Cosmos::Token&, Cosmos::CapContext&)
{
	RegTestFactory::setEndTest(false);
	++_updCount;				// Mark update.
	_regMap.clear();			// Clear all tables for rebuild.
	_pairTbl.clear();
	_groupMap.clear();

	for(SelectedList::iterator itr(_selectedList.begin()); itr != _selectedList.end(); ++itr)
		delete (*itr);
	_selectedList.clear();
}

void RegTestEngine::getFailFlg(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = (_testFailCount > 0);
}

void RegTestEngine::getFailCnt(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _failCount;
}

void RegTestEngine::getStrtHr(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _refHourMark;
}

void RegTestEngine::getEndTime(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _endTime;
}

void RegTestEngine::getCpuUsed(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _cpuUsage;
}

void RegTestEngine::getRdBytes(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _rdCount*4;
}

void RegTestEngine::getWrBytes(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _wrCount*4;
}

void RegTestEngine::setRandSd (const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	RegTestFactory::randomSeed(val);
}

//------------------------------------------------------------------------------------------------
void RegTestEngine::setLLim(const Cosmos::Token&, int val,  Cosmos::CapContext&, bool)
{
	_logLimit = val;
}

void RegTestEngine::getLLim(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _logLimit;
}

//--------------------------------------------------------------------------------------
void RegTestEngine::setDlogFlg(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	if (val) _testFlags |=  DatalogAll;
	else     _testFlags &= ~DatalogAll;
}

void RegTestEngine::getDlogFlg(const Cosmos::Token&, bool &val, Cosmos::CapContext&) 
{
	val = _testFlags & DatalogAll;
}

//--------------------------------------------------------------------------------------
void RegTestEngine::setExitFFlg(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	if (val) _testFlags |=  ExitOnFail;
	else     _testFlags &= ~ExitOnFail;
}

void RegTestEngine::getExitFFlg(const Cosmos::Token&, bool &val, Cosmos::CapContext&) 
{
	val = (_testFlags & ExitOnFail) ? true : false;
}

//--------------------------------------------------------------------------------------
void RegTestEngine::setOutput(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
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
			_hwContext.getCOut() <<"RegTest:: Opened logFile: "<<val<<std::endl;
			_oStream = &_logFile;
		}
		else 
			_hwContext.getCOut() <<"RegTest:: Cannot open logFile: " <<val<< std::endl;
	}
}

void RegTestEngine::getRsltLog(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	RegTestFactory::setEndTest(false); // Reset end test mark, we are done, collecting log.
	val.clear();
	if (_sStream == 0) return;
	val = static_cast<std::stringstream*>(_sStream)->str();
	delete _sStream; // No other way to flush from what I can see, so re-create.
	_oStream = _sStream = new std::stringstream;
}

//-------------------------------------------------------------------------------
void RegTestEngine::setLoopCnt(const Cosmos::Token&, int val,  Cosmos::CapContext&, bool)
{
	_doitCount = val; 
}

void RegTestEngine::getLoopCnt(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _doitCount;
}

//-------------------------------------------------------------------------------
void RegTestEngine::setRunTime(const Cosmos::Token&, int val,  Cosmos::CapContext&, bool)
{
	_runningTime = val; 
}

void RegTestEngine::getRunTime(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _runningTime;
}

//-------------------------------------------------------------------------------
void RegTestEngine::doBusChk(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	if (!_checkBusStatus(*_oStream)) 
		(*_oStream) << " No Bus errors detected" <<std::endl;
}

void RegTestEngine::getBusChk(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	if (!_checkBusStatus(sstr))
		sstr << " No Bus errors detected" <<std::endl;
	val = sstr.str();
}

//-------------------------------------------------------------------------------
void RegTestEngine::setTFlags(const Cosmos::Token &t, const std::string &val, Cosmos::CapContext&, bool)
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

void RegTestEngine::getTFlags(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val.clear();
	for(int msk = 1, i = 32; --i>=0; msk<<=1)
		if (_testFlags & msk) {
			if (!val.empty()) val += ',';
			val += flagTCodes.name(msk);
		}
}

//-------------------------------------------------------------------------------
void RegTestEngine::setSRType(const Cosmos::Token &t, const std::string &val, Cosmos::CapContext&, bool)
{
	_regTypes = 0;
	size_t b = 0, e = val.length();
	while(b < e) {
		size_t n = val.find_first_of(',',b);
		if (n == std::string::npos) n = e;
		if (b < n) {
			const Cosmos::TokenCode *tcode(regTCodes.find(val.substr(b,(n-b)).c_str()));
			if (tcode) _regTypes |= tcode->code();
			else
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (getName()+":setS("+t.str(true)+"): invalid selection"),	
							 (val.substr(b,(n-b))+", valid choices: "+regTCodes.list()));
		}
		b = n+1;
	}
}

void RegTestEngine::getSRType(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val.clear();
	for(int msk = 1, i = 32; --i>=0; msk<<=1)
		if (_regTypes & msk) {
			if (!val.empty()) val += ',';
			val += regTCodes.name(msk);
		}
}

//-------------------------------------------------------------------------------
void RegTestEngine::setSEType(const Cosmos::Token &t, const std::string &val, Cosmos::CapContext&, bool)
{
	_excludeTypes = 0;
	size_t b = 0, e = val.length();
	while(b < e) {
		size_t n = val.find_first_of(',',b);
		if (n == std::string::npos) n = e;
		if (b < n) {
			const Cosmos::TokenCode *tcode(regTCodes.find(val.substr(b,(n-b)).c_str()));
			if (tcode) _excludeTypes |= tcode->code();
			else
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (getName()+":setS("+t.str(true)+"): invalid selection"),	
							 (val.substr(b,(n-b))+", valid choices: "+regTCodes.list()));
		}
		b = n+1;
	}
}

void RegTestEngine::getSEType(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val.clear();
	for(int msk = 1, i = 32; --i>=0; msk<<=1)
		if (_excludeTypes & msk) {
			if (!val.empty()) val += ',';
			val += regTCodes.name(msk);
		}
}

//-------------------------------------------------------------------------------
void RegTestEngine::setSMods(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	Cosmos::TokenParser bVals(_busNames.c_str(), ","); // Turn user selected BusNames into a tokenSet.
	bVals.tokenize();
	bool emptyMatch(bVals.empty() || bVals.matchAny());
	Cosmos::TokenParser tVals(val.c_str(), ","); // Turn user selection into a tokenSet.
	if (!tVals.tokenize()) return; // No tokens in selection.
	++_updCount;				// Mark update.
	// Now run through all the registers for the selected instrument types 
	//  and match up the selected Modules and RegisterTestTypes.
	for(InstrTypeRsrcIter tItr(_hwContext.getResource()); !tItr.atEnd(); ++tItr) {
		HWContext::ResourcePusher pusher(_hwContext, *tItr);
		const RegisterSet &rList(InstrItemRsrcIter(*tItr).getInstrument().getRegTestSet());
		for(RegisterSet::const_iterator rItr(rList.begin()); rItr != rList.end(); ++rItr)
			if (tVals.contains(rItr->getModName().c_str()) && 
				(rItr->getBusName().empty() ? emptyMatch : bVals.contains(rItr->getBusName().c_str())) &&
				((rItr->getTypeFlags() & _regTypes) != 0) &&
				((rItr->getTypeFlags() & _excludeTypes) == 0))
				if ((rItr->getTypeFlags() & RegisterObj::DoNotTest) == 0) { // Never test a DoNotTest register.
					SelectedReg *sreg(new SelectedReg(_hwContext, *rItr));
					if (sreg->getRsrcList().any()) _selectedList.push_back(sreg);
					else delete sreg;
				}
	}
}

void RegTestEngine::getSMods(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	Cosmos::TokenParser bVals(_busNames.c_str(), ","); // Turn user selected BusNames into a tokenSet.
	bVals.tokenize();
	bool emptyMatch(bVals.empty() || bVals.matchAny());
	std::set<std::string> nset;
	for(InstrTypeRsrcIter tItr(_hwContext.getResource()); !tItr.atEnd(); ++tItr) {
		const RegisterSet &rList(InstrItemRsrcIter(*tItr).getInstrument().getRegTestSet());
		for(RegisterSet::const_iterator rItr(rList.begin()); rItr != rList.end(); ++rItr)
			if (rItr->getBusName().empty() ? emptyMatch : bVals.contains(rItr->getBusName().c_str()))
				if ((rItr->getTypeFlags() & RegisterObj::DoNotTest) == 0) { // Never test a DoNotTest register.
					SelectedReg sreg(_hwContext, *rItr);
					if (sreg.getRsrcList().any()) // Only include modules selected by current resource.
						nset.insert(rItr->getModName());
				}
	}
	val.clear();
	for(std::set<std::string>::iterator itr(nset.begin()); itr != nset.end(); ++itr) {
		if (!val.empty()) val += ',';
		val += *itr;
	}
}

//-------------------------------------------------------------------------------
void RegTestEngine::setSRName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	Cosmos::TokenParser bVals(_busNames.c_str(), ","); // Turn user selected BustNames into a tokenSet.
	bVals.tokenize();
	bool emptyMatch(bVals.empty() || bVals.matchAny());
	Cosmos::TokenParser tVals(val.c_str(), ","); // Turn user selection into a tokenSet.
	if (!tVals.tokenize()) return; // No tokens in selection.
	++_updCount;				// Mark update.
	// Now run through all the registers for the selected instrument types 
	//  and match up the selected RegisterNames, 
	//  ignore Register Type selection since the registers are selected directly.
	for(InstrTypeRsrcIter tItr(_hwContext.getResource()); !tItr.atEnd(); ++tItr) {
		HWContext::ResourcePusher pusher(_hwContext, *tItr);
		const RegisterSet &rList(InstrItemRsrcIter(*tItr).getInstrument().getRegTestSet());
		for(RegisterSet::const_iterator rItr(rList.begin()); rItr != rList.end(); ++rItr)
			if (tVals.contains(rItr->getName().c_str()) && 
				(rItr->getBusName().empty() ? emptyMatch : bVals.contains(rItr->getBusName().c_str())))
				if ((rItr->getTypeFlags() & RegisterObj::DoNotTest) == 0) { // Never test a DoNotTest register.
					SelectedReg *sreg(new SelectedReg(_hwContext, *rItr));
					if (sreg->getRsrcList().any()) _selectedList.push_back(sreg);
					else delete sreg;
				}
	}
}

void RegTestEngine::getSRName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	Cosmos::TokenParser bVals(_busNames.c_str(), ","); // Turn user selected BusNames into a tokenSet.
	bVals.tokenize();
	bool emptyMatch(bVals.empty() || bVals.matchAny());
	std::set<std::string> nset;
	for(InstrTypeRsrcIter tItr(_hwContext.getResource()); !tItr.atEnd(); ++tItr) {
		const RegisterSet &rList(InstrItemRsrcIter(*tItr).getInstrument().getRegTestSet());
		for(RegisterSet::const_iterator rItr(rList.begin()); rItr != rList.end(); ++rItr)
			if (rItr->getBusName().empty() ? emptyMatch : bVals.contains(rItr->getBusName().c_str()))
				if ((rItr->getTypeFlags() & RegisterObj::DoNotTest) == 0) { // Never test a DoNotTest register.
					SelectedReg sreg(_hwContext, *rItr);
					if (sreg.getRsrcList().any()) // Only include registers selected by current resource.
						nset.insert(rItr->getName());
			}
	}
	val.clear();
	for(std::set<std::string>::iterator itr(nset.begin()); itr != nset.end(); ++itr) {
		if (!val.empty()) val += ',';
		val += *itr;
	}
}

//------------------------------------------------------------------------------------------------
void RegTestEngine::setSBusNam(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_busNames = val;
}

void RegTestEngine::getSBusNam(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::set<std::string> nset;
	for(InstrTypeRsrcIter tItr(_hwContext.getResource()); !tItr.atEnd(); ++tItr) {
		const RegisterSet &rList(InstrItemRsrcIter(*tItr).getInstrument().getRegTestSet());
		for(RegisterSet::const_iterator rItr(rList.begin()); rItr != rList.end(); ++rItr)
			if (!rItr->getBusName().empty()) // Only include busNames for direct access bus's
				if ((rItr->getTypeFlags() & RegisterObj::DoNotTest) == 0) { // Never test a DoNotTest register.
					SelectedReg sreg(_hwContext, *rItr);
					if (sreg.getRsrcList().any()) // Only include registers selected by current resource.
						nset.insert(rItr->getBusName());
				}
	}
	val.clear();
	for(std::set<std::string>::iterator itr(nset.begin()); itr != nset.end(); ++itr) {
		if (!val.empty()) val += ',';
		val += *itr;
	}
}

//------------------------------------------------------------------------------------------------
void RegTestEngine::setRegOName(const Cosmos::Token &t, const std::string &val, Cosmos::CapContext&, bool)
{
	std::set<std::string> nset;
	const RegisterSet &rSet(InstrItemRsrcIter(_hwContext.getResource()).getInstrument().getRegTestSet());
	Cosmos::Token tval(val.c_str());
	_selReg=0;
	for(RegisterSet::const_iterator itr(rSet.begin()); itr != rSet.end(); ++itr)
		if (tval == Cosmos::Token(itr->getName().c_str())) {
			_selReg = &(*itr);
			return;
		}
		else nset.insert(itr->getName());

	std::string eStr;
	for(std::set<std::string>::iterator itr(nset.begin()); itr != nset.end(); ++itr) {
		if (!eStr.empty()) eStr += ',';
		eStr += *itr;
	}
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+":setS("+t.str(true)+"): invalid selection"),
				 (val+", valid choices: "+eStr));
}

void RegTestEngine::getRegOName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = (!_selReg ? "**Undefined**" : _selReg->getName());
}

void RegTestEngine::getRegTFlags(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	int flgs = (!_selReg ? 0 : _selReg->getTypeFlags());
	val.clear();
	if (flgs & RegisterObj::DiagOnly   ) { if (!val.empty()) val+=',';  val+= "DiagOnly"; }
	if (flgs & RegisterObj::BasicTest  ) { if (!val.empty()) val+=',';  val+= "BasicTest"; }
	if (flgs & RegisterObj::ExtendTest ) { if (!val.empty()) val+=',';  val+= "ExtendTest"; }
	if (flgs & RegisterObj::HardWired  ) { if (!val.empty()) val+=',';  val+= "HardWired"; }
	if (flgs & RegisterObj::Bits64     ) { if (!val.empty()) val+=',';  val+= "64Bit"; }
	if (flgs & RegisterObj::DoNotTest  ) { if (!val.empty()) val+=',';  val+= "DoNotTest"; }
	if (flgs & RegisterObj::WriteOnly  ) { if (!val.empty()) val+=',';  val+= "WriteOnly"; }
	if (flgs & RegisterObj::ReadOnly   ) { if (!val.empty()) val+=',';  val+= "ReadOnly"; }
	if (flgs & RegisterObj::AddrPointer) { if (!val.empty()) val+=',';  val+= "AddrPointer"; }
	if (flgs & RegisterObj::MemoryPort ) { if (!val.empty()) val+=',';  val+= "MemoryPort"; }
	if (flgs & RegisterObj::FEffected  ) { if (!val.empty()) val+=',';  val+= "FEffected"; }
	if (flgs & RegisterObj::RelayCtrl  ) { if (!val.empty()) val+=',';  val+= "RelayCtrl"; }
}

void RegTestEngine::getRegPartName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val.clear();
	if (!_selReg || _selReg->getPartnerAddr() == 0) return;
	unsigned int padd = _selReg->getPartnerAddr();
	const RegisterSet &rSet(InstrItemRsrcIter(_hwContext.getResource()).getInstrument().getRegTestSet());
	for(RegisterSet::const_iterator itr(rSet.begin()); itr != rSet.end(); ++itr)
		if (itr->getAddr() == padd) {
			val = itr->getName();
			break;
		}
}

//------------------------------------------------------------------------------------------------
