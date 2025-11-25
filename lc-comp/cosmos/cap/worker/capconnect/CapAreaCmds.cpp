/*************************************************************************\    
* (c) Copyright 2009-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "AllCommands.h" // Assure can build standalone
#include "cap/worker/server/CapWorker.h"
#include "cap/worker/driver/CapFactory.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include <string>
#include <iomanip>


using namespace LTXC;
//-------------------------------------------------------------------------------------------
namespace {

	class AreaDvr;
	class AreaCmds : public Cosmos::CommonCapFactory {
		Cosmos::Mutex _globalMutex;
		std::string _sval;
		double _dval;
		int _ival;

		void setReadMode   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getReadMode   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

		void getPerfTime   (const Cosmos::Token&, double&, Cosmos::CapContext&);
		void getPerfLsb    (const Cosmos::Token&, double&, Cosmos::CapContext&);
		void getPerfCount  (const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);

		void setTraceFile  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getTraceFile  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void setTraceEnable(const Cosmos::Token&, bool,   Cosmos::CapContext&, bool);
		void getTraceEnable(const Cosmos::Token&, bool &, Cosmos::CapContext&);

		void setAltThreadAccess(const Cosmos::Token&, bool,   Cosmos::CapContext&, bool);

		void setDmyI(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		void getDmyI(const Cosmos::Token&, int&, Cosmos::CapContext&);
		void setDmyD(const Cosmos::Token&, double, Cosmos::CapContext&, bool);
		void getDmyD(const Cosmos::Token&, double&, Cosmos::CapContext&);
		void setDmyS(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDmyS(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

		// SystemDebug analysis callbacks.
		void getSharedCxtRefCnt(const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getSharedCxtId    (const Cosmos::Token&, Cosmos::long64 &, Cosmos::CapContext&);

		Cosmos::CapImpl::DriverDesc _myDescription;

	public:
		AreaCmds();
		~AreaCmds() {};

		const Cosmos::CapImpl::DriverDesc &getDescription() const {
			return _myDescription; };

		AreaCmds *factoryTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*) { return this; }
		AreaDvr  *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

	private: // Disallow any copies.
		AreaCmds(const AreaCmds&);
		AreaCmds &operator=(const AreaCmds&);
	};

	class AreaDvr : public Cosmos::CapDriver {
		std::string _astr;
		bool _dStrEnabled;

		int _aIdx;
		int _aLen;
		Cosmos::ArrayOfInt _iArr;
		Cosmos::ArrayOfDouble _dArr;
		Cosmos::ArrayOfString _sArr;

	public:
		~AreaDvr() {};
		AreaDvr(AreaCmds &parent, Cosmos::CapContext&);

		void enDStr    (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDStr   (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
		void getAreaId (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getOsTId  (const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);

		void setDmyI(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		void getDmyI(const Cosmos::Token&, int&, Cosmos::CapContext&);
		void setDmyD(const Cosmos::Token&, double, Cosmos::CapContext&, bool);
		void getDmyD(const Cosmos::Token&, double&, Cosmos::CapContext&);
		void setDmyS(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDmyS(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

		void setDarIdx(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		void getDarLen(const Cosmos::Token&, int&, Cosmos::CapContext&);
		void setDarI(const Cosmos::Token&, const Cosmos::ConstArrayOfInt&, int,int, Cosmos::CapContext&, bool);
		void setDarD(const Cosmos::Token&, const Cosmos::ConstArrayOfDouble&, int,int, Cosmos::CapContext&, bool);
		void setDarS(const Cosmos::Token&, const Cosmos::ConstArrayOfString&, int,int, Cosmos::CapContext&, bool);
		void getDarI(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
		void getDarD(const Cosmos::Token&, Cosmos::ArrayOfDouble&, int,int, Cosmos::CapContext&);
		void getDarS(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

	private: // Disallow copies of any kind.
		AreaDvr(const AreaDvr&);
		AreaDvr &operator=(const AreaDvr&);
	};

	//------------------------------------------------------------------------------
	Cosmos::TokenCodeSet rModeCodes;	// CodeSet for ReadModes
	const Cosmos::TokenCode _rModeAny ("Any",   Cosmos::CapContext::ReadModeANY,   rModeCodes,
									   "Return value from first available resource (Default)");
	const Cosmos::TokenCode _rModeOr  ("OR",    Cosmos::CapContext::ReadModeOR,    rModeCodes,
									   "Logical-OR '||', Token Union (S), valid for L,LL,O,B,S,BA");
	const Cosmos::TokenCode _rModeAnd ("AND",   Cosmos::CapContext::ReadModeAND,   rModeCodes,
									   "Logical-AND '&&' / Token Intersect (S), valid for L,LL,B,S");
	const Cosmos::TokenCode _rModeBOr ("BitOR", Cosmos::CapContext::ReadModeBITOR, rModeCodes,
									   "BitwiseOR '|', valid for L,LL,O");
	const Cosmos::TokenCode _rModeBAnd("BitAND",Cosmos::CapContext::ReadModeBITAND,rModeCodes,
									   "BitwiseAND '&', valid for L,LL,O");
	const Cosmos::TokenCode _rModeMin ("MIN",   Cosmos::CapContext::ReadModeMIN,   rModeCodes,
									   "Min value, valid for L,LL,O,D");
	const Cosmos::TokenCode _rModeMax ("MAX",   Cosmos::CapContext::ReadModeMAX,   rModeCodes,
									   "Max value, valid for L,LL,O,D");
	const Cosmos::TokenCode _rModeAdd ("ADD",   Cosmos::CapContext::ReadModeADD,   rModeCodes,
									   "Sum of values, valid for L,LL,O,D");

	//------------------------------------------------------------------------------
	Cosmos::CapImpl::CallbackToken tRdMode   ("CapArea.ReadMode",   "Accumulation mode across multi-object calls for following read operation", rModeCodes);
	Cosmos::CapImpl::CallbackToken tTraceFile("CapArea.TraceFile",  "Set local area trace file, with default On after enable. Set to empty string to close.");
	Cosmos::CapImpl::CallbackToken tTraceEn  ("CapArea.TraceEnable","Set local area Trace enable On/Off.");

	Cosmos::CapImpl::CallbackToken tPerfTime ("CapArea.PerfTime");
	Cosmos::CapImpl::CallbackToken tPerfLsb  ("CapArea.PerfLsb");
	Cosmos::CapImpl::CallbackToken tPerfCnt  ("CapArea.PerfCount");

	Cosmos::CapImpl::CallbackToken tThreadAcc("CapArea.AllowAlternateThreadAccess", "Set flag for alternate area access");
	Cosmos::CapImpl::CallbackToken tAreaId   ("CapArea.AreaId",      "Get the Id of this area instance");
	Cosmos::CapImpl::CallbackToken tOsTId    ("CapArea.OsThreadId",  "Get the Os ThreadId of this area");
	Cosmos::CapImpl::CallbackToken tGetDStr  ("CapArea.DebugString", "Enable/Get debug string build up of prior commands");
	Cosmos::CapImpl::CallbackToken tShrCxtRC ("CapArea.Analysis.SharedContext.RefCount", "Get SharedContext refCount.");
	Cosmos::CapImpl::CallbackToken tShrCxtId ("CapArea.Analysis.SharedContext.Id",       "Get SharedContext Id.");
	
	Cosmos::CapImpl::CallbackToken tPerfDmyFI("CapArea.Fac.TestI", "No-op I factory interface for Perf testing.");
	Cosmos::CapImpl::CallbackToken tPerfDmyFD("CapArea.Fac.TestD", "No-op D factory interface for Perf testing.");
	Cosmos::CapImpl::CallbackToken tPerfDmyFS("CapArea.Fac.TestS", "No-op S factory interface for Perf testing.");
	Cosmos::CapImpl::CallbackToken tPerfDmyDI("CapArea.Dvr.TestI", "No-op I driver interface for Perf testing.");
	Cosmos::CapImpl::CallbackToken tPerfDmyDD("CapArea.Dvr.TestD", "No-op D driver interface for Perf testing.");
	Cosmos::CapImpl::CallbackToken tPerfDmyDS("CapArea.Dvr.TestS", "No-op S driver interface for Perf testing.");
 	Cosmos::CapImpl::CallbackToken tPerfDaIdx("CapArea.Dvr.Index", "No-op Array value index. Read returns last array size.");

	AreaCmds   *self(0); // Instanciate (register) the calls.

	Cosmos::CpuTickTime dllTime; // Record the instantiation time as the start time.
}

//-------------------------------------------------------------------------------------------
void Cosmos::CapImpl::CapAreaCmdsInitialize()
{ // Called at DLL init time prior to anything else, no need for locking.
	self = new AreaCmds();
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
AreaCmds::AreaCmds(): 
	CommonCapFactory("AreaCmds"), // AreaCmds are on the ITA Common token tree.
	_globalMutex(__FILE__), _dval(0), _ival(0)
{
	add(new Cosmos::CapFactorySCallback<AreaCmds> (tRdMode,   this, &AreaCmds::setReadMode   , &AreaCmds::getReadMode));

	add(new Cosmos::CapFactoryDCallback <AreaCmds>(tPerfTime, this, 0, &AreaCmds::getPerfTime));
	add(new Cosmos::CapFactoryLLCallback<AreaCmds>(tPerfCnt,  this, 0, &AreaCmds::getPerfCount));
	add(new Cosmos::CapFactoryDCallback <AreaCmds>(tPerfLsb,  this, 0, &AreaCmds::getPerfLsb));

	add(new Cosmos::CapFactorySCallback<AreaCmds> (tTraceFile,this, &AreaCmds::setTraceFile  , &AreaCmds::getTraceFile));
	add(new Cosmos::CapFactoryBCallback<AreaCmds> (tTraceEn  ,this, &AreaCmds::setTraceEnable, &AreaCmds::getTraceEnable));
	add(new Cosmos::CapFactoryICallback<AreaCmds> (tShrCxtRC, this, 0, &AreaCmds::getSharedCxtRefCnt));
	add(new Cosmos::CapFactoryLLCallback<AreaCmds>(tShrCxtId, this, 0, &AreaCmds::getSharedCxtId));
	add(new Cosmos::CapFactoryBCallback<AreaCmds>(tThreadAcc,this, &AreaCmds::setAltThreadAccess, 0));

	add(new Cosmos::CapDriverSCallback<AreaDvr,AreaCmds>(tGetDStr,this, &AreaDvr::enDStr, &AreaDvr::getDStr));
	add(new Cosmos::CapDriverICallback<AreaDvr,AreaCmds>(tAreaId ,this, 0, &AreaDvr::getAreaId));
	add(new Cosmos::CapDriverLLCallback<AreaDvr,AreaCmds>(tOsTId  ,this, 0, &AreaDvr::getOsTId));

	add(new Cosmos::CapFactoryICallback<AreaCmds> (tPerfDmyFI, this, &AreaCmds::setDmyI, &AreaCmds::getDmyI));
	add(new Cosmos::CapFactoryDCallback<AreaCmds> (tPerfDmyFD, this, &AreaCmds::setDmyD, &AreaCmds::getDmyD));
	add(new Cosmos::CapFactorySCallback<AreaCmds> (tPerfDmyFS, this, &AreaCmds::setDmyS, &AreaCmds::getDmyS));

	add(new Cosmos::CapDriverICallback<AreaDvr,AreaCmds>(tPerfDaIdx, this, &AreaDvr::setDarIdx, &AreaDvr::getDarLen));
	add(new Cosmos::CapDriverICallback<AreaDvr,AreaCmds>(tPerfDmyDI, this, &AreaDvr::setDmyI, &AreaDvr::getDmyI, &AreaDvr::setDarI, &AreaDvr::getDarI));
	add(new Cosmos::CapDriverDCallback<AreaDvr,AreaCmds>(tPerfDmyDD, this, &AreaDvr::setDmyD, &AreaDvr::getDmyD, &AreaDvr::setDarD, &AreaDvr::getDarD));
	add(new Cosmos::CapDriverSCallback<AreaDvr,AreaCmds>(tPerfDmyDS, this, &AreaDvr::setDmyS, &AreaDvr::getDmyS, &AreaDvr::setDarS, &AreaDvr::getDarS));
}

//--------------------------------------------------------------------------------------------
AreaDvr *AreaCmds::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	AreaDvr *dvr = static_cast<AreaDvr*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new AreaDvr(*this, cxt));
	return dvr;
}

//--------------------------------------------------------------------------------------------
void AreaCmds::setReadMode(const Cosmos::Token &t, const std::string &value, Cosmos::CapContext &cxt, bool validate)
{
	const Cosmos::TokenCode *tcode(rModeCodes.find(value.c_str()));
	if (tcode) cxt.getParentWorker().setReadMode(tcode->code());
	else if (validate)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("CommonArea:setS("+getName()+'.'+t.str(true)+"): invalid selection"),
					 ("given: "+value+", valid choices: "+rModeCodes.list()));
}

void AreaCmds::getReadMode(const Cosmos::Token &t, std::string &value, Cosmos::CapContext &cxt)
{
	value = rModeCodes.name(cxt.getParentWorker().getReadMode());
}

void AreaCmds::getPerfLsb(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = Cosmos::CpuTickTime().getTickRate();
}

void AreaCmds::getPerfCount(const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext&)
{
	val = Cosmos::CpuTickTime().count();
}

void AreaCmds::getPerfTime(const Cosmos::Token &token, double &val, Cosmos::CapContext&)
{
	val = Cosmos::CpuTickTime().time();
}

//-----------------------------------------------------------------------------
void AreaCmds::setDmyI(const Cosmos::Token&, int v, Cosmos::CapContext&, bool validate) {
	Cosmos::Mutex::Lock lock(_globalMutex);
	if (!validate) _ival = v;
}

void AreaCmds::getDmyI(const Cosmos::Token&, int &v, Cosmos::CapContext&) {
	Cosmos::Mutex::Lock lock(_globalMutex);
	v = _ival;
}

void AreaCmds::setDmyD(const Cosmos::Token&, double v, Cosmos::CapContext&, bool validate) {
	Cosmos::Mutex::Lock lock(_globalMutex);
	if (!validate) _dval = v;
}

void AreaCmds::getDmyD(const Cosmos::Token&, double &v, Cosmos::CapContext&) {
	Cosmos::Mutex::Lock lock(_globalMutex);
	v = _dval;
}

void AreaCmds::setDmyS(const Cosmos::Token&, const std::string &v, Cosmos::CapContext&, bool validate) {
	Cosmos::Mutex::Lock lock(_globalMutex);
	if (!validate) _sval = v;
}

void AreaCmds::getDmyS(const Cosmos::Token&, std::string &v, Cosmos::CapContext&) {
	Cosmos::Mutex::Lock lock(_globalMutex);
	v = _sval;
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
void AreaCmds::setTraceFile  (const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	cxt.getParentWorker().setTraceFile(val);
}

void AreaCmds::getTraceFile  (const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	val = cxt.getParentWorker().getTraceFileName();
}

//--------------------------------------------------------------------------------------------		
void AreaCmds::setTraceEnable(const Cosmos::Token&, bool val, Cosmos::CapContext &cxt, bool)
{
	cxt.getParentWorker().setTraceEnable(val);
}

void AreaCmds::getTraceEnable(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	val = cxt.getParentWorker().getTraceState();
}

//--------------------------------------------------------------------------------------------		
void AreaCmds::setAltThreadAccess(const Cosmos::Token&, bool val, Cosmos::CapContext &cxt, bool)
{
	cxt.enableAlternateThreadAccess(val);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
AreaDvr::AreaDvr(AreaCmds &parent, Cosmos::CapContext &cxt):
	CapDriver(parent), _dStrEnabled(false), _aIdx(0), _aLen(0)
{
	std::stringstream sstr;
    sstr <<"    CapArea created:   AreaId#"<<cxt.getUid()
		 <<", WId#"<<pthread_self()
		 <<std::endl;
	_astr += sstr.str();
}

//-----------------------------------------------------------------------------
void AreaDvr::setDarIdx(const Cosmos::Token&, int v, Cosmos::CapContext&, bool validate) {
	if ((v >= 0) && (v <= 4096))
		if (!validate) _aIdx = v;
}

void AreaDvr::getDarLen(const Cosmos::Token&, int &v, Cosmos::CapContext&) {
	v = _aLen; 					// Return last array access size.
}

void AreaDvr::setDmyI(const Cosmos::Token&, int v, Cosmos::CapContext&, bool validate) {
	if (!validate) {
		if (_aIdx >= _iArr.size()) _iArr.resize(_aIdx+1);
		_iArr[_aIdx] = v;
	}
}

void AreaDvr::getDmyI(const Cosmos::Token&, int &v, Cosmos::CapContext&) {
	if (_aIdx >= _iArr.size()) v = 0;
	else v = _iArr[_aIdx];
}

void AreaDvr::setDmyD(const Cosmos::Token&, double v, Cosmos::CapContext&, bool validate) {
	if (!validate) {
		if (_aIdx >= _dArr.size()) _dArr.resize(_aIdx+1);
		_dArr[_aIdx] = v;
	}
}

void AreaDvr::getDmyD(const Cosmos::Token&, double &v, Cosmos::CapContext&) {
	if (_aIdx >= _dArr.size()) v = 0.0;
	else v = _dArr[_aIdx];
}

void AreaDvr::setDmyS(const Cosmos::Token&, const std::string &v, Cosmos::CapContext&, bool validate) {
	if (!validate) {
		if (_aIdx >= _sArr.size()) _sArr.resize(_aIdx+1);
		_sArr[_aIdx] = v;
	}
}

void AreaDvr::getDmyS(const Cosmos::Token&, std::string &v, Cosmos::CapContext&) {
	if (_aIdx >= _sArr.size()) v = "";
	else v = _sArr[_aIdx];
}

void AreaDvr::setDarI(const Cosmos::Token&, const Cosmos::ConstArrayOfInt &a, int, int, Cosmos::CapContext&, bool vflg) {
	if (!vflg) _iArr = a;
	_aLen = a.size();
}

void AreaDvr::getDarI(const Cosmos::Token&, Cosmos::ArrayOfInt &a, int, int len, Cosmos::CapContext&) {
	_aLen = len;
	a.resize(len);
	for(int i(0); i < len; ++i) 
		a[i] = ((i < _iArr.size()) ? _iArr[i] : -i);
}

void AreaDvr::setDarD(const Cosmos::Token&, const Cosmos::ConstArrayOfDouble &a, int,int, Cosmos::CapContext&, bool vflg) {
	if (!vflg) _dArr = a;
	_aLen = a.size();
}

void AreaDvr::getDarD(const Cosmos::Token&, Cosmos::ArrayOfDouble &a, int, int len, Cosmos::CapContext&) {
	_aLen = len;
	a.resize(len);
	for(int i(0); i < len; ++i) 
		a[i] = ((i < _dArr.size()) ? _dArr[i] : -i);
}

void AreaDvr::setDarS(const Cosmos::Token&, const Cosmos::ConstArrayOfString &a, int,int, Cosmos::CapContext&, bool vflg) {
	if (!vflg) _sArr = a;
	_aLen = a.size();
}

void AreaDvr::getDarS(const Cosmos::Token&, Cosmos::ArrayOfString &a, int, int len, Cosmos::CapContext&) {
	_aLen = len;
	a.resize(len);
	for(int i(0); i < len; ++i) 
		a[i] = ((i < _sArr.size()) ? _sArr[i] : "");
}

//--------------------------------------------------------------------------------------------		
void AreaDvr::getAreaId(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	val = cxt.getUid();
	if (_dStrEnabled) {
		std::stringstream sstr;
		sstr <<"    CapArea getAreaId: AreaId#"<<val
			 <<", WId#"<<pthread_self()
			 <<std::endl;
		_astr += sstr.str();
	}
}

//--------------------------------------------------------------------------------------------		
void AreaDvr::getOsTId(const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext &cxt)
{
	val = pthread_self();
	if (_dStrEnabled) {
		std::stringstream sstr;
		sstr <<"    CapArea getOsTId:  AreaId#"<<cxt.getUid()
			 <<", WId#"<<val
			 <<std::endl;
		_astr += sstr.str();
	}
}

//--------------------------------------------------------------------------------------------
void AreaDvr::enDStr(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	if (val.empty()) {
		_dStrEnabled = false;
		_astr.clear();
	}
	else {
		_dStrEnabled = true;
		std::stringstream sstr;
		sstr <<"    CapArea dbgStart:  AreaId#"<<cxt.getUid()
			 <<", WId#"<<pthread_self()
			 <<std::endl;
		_astr += sstr.str();
	}
}

void AreaDvr::getDStr(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _astr;
	_astr.clear();
}

//--------------------------------------------------------------------------------------------
void AreaCmds::getSharedCxtRefCnt(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	val = cxt.getShrCxtRefCount();
}

void AreaCmds::getSharedCxtId(const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext &cxt)
{
	val = cxt.getShrCxtId();
}

//--------------------------------------------------------------------------------------------		
