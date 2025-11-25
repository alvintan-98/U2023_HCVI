/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CapWorker.h" // Assure can build standalone.
#include "cosmos/cap/worker/server/RouteTree.h"
#include "cosmlib/exception/Abort.h"

#include "errno.h"

using namespace LTXC;
using namespace Cosmos;
using Cosmos::CapWorker;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token tWildC("*");
	const std::string nullstr;
	bool _inShutdown(false);

	class ActiveWorkers {
		// Used for CapDebug analysis of area quantity / size.
		Cosmos::Mutex theMutex;
		typedef std::set<CapWorker*> AreaSet;
		AreaSet _activeSet;
		unsigned int _areaCount;

	public:
		ActiveWorkers(): theMutex(__FILE__), _areaCount(0) { 
		}

		static ActiveWorkers &get() {
			static ActiveWorkers *self(new ActiveWorkers()); // Compiler assures thread-safe first-time access.
			return *self;
		}

		void add(CapWorker *worker) {
			Cosmos::Mutex::Lock lock(theMutex);
			_activeSet.insert(worker);
			_areaCount++;
		}

		void erase(CapWorker *worker) {
			Cosmos::Mutex::Lock lock(theMutex);
			_activeSet.erase(worker);
		}

		unsigned int numAreas(bool existing) {
			Cosmos::Mutex::Lock lock(theMutex);
			return existing ? _activeSet.size() : _areaCount;
		}

		void display(std::ostream &ostr) {
			Cosmos::Mutex::Lock lock(theMutex);
			ostr << "CapArea info: created="<<_areaCount<<", existing="<<_activeSet.size()<<std::endl;
			for(AreaSet::iterator itr(_activeSet.begin()); itr != _activeSet.end(); ++itr) {
				CapWorker  *worker(*itr);
				CapContext &cxt(worker->getContext());
				ostr <<cxt.getSrvId()<<":"<<"CapArea["<<cxt.getUid()<<"]:"<<cxt.getAreaName()
					 <<", refC="<<worker->getRefCount()
					 <<", shareId="<<cxt.getSharedId()
					 <<", Tid(coa)="<<cxt.getCreateThread()
					 <<" "<<cxt.getOwnerThread()
					 <<" "<<cxt.getActiveThread()
					 <<", numDrivers="<<cxt.numDrivers()
					 <<std::endl;
			}
		}

	private: // Disallow copies and deletion.
		ActiveWorkers(const ActiveWorkers&);
		ActiveWorkers &operator=(const ActiveWorkers&);
		~ActiveWorkers(); // Never deleted.
	};
}

//------------------------------------------------------------------
// static process shutdown control flags.
void CapWorker::TerminateServices()
{
	_inShutdown = true;
	CapArea::processInShutdown(); // Inform CapArea the process is in shutdown.
}

bool CapWorker::inShutdown()
{
	return _inShutdown;
}

//-------------------------------------------------------------------------------------------
// Cap debug analysis methods to assist in debugging memory growth and hw area object size.
unsigned int CapWorker::getNumAreas(bool existing) {
	return ActiveWorkers::get().numAreas(existing);
}

void CapWorker::displayAreas(std::ostream &ostr) {
	ActiveWorkers::get().display(ostr);
}

//-------------------------------------------------------------------------------------------
CapWorker::CapWorker(const Cosmos::CapRoute::Node &rtr, Cosmos::CapContext *cxt, const std::string &srvId):
	_context(cxt), _router(&rtr), _rdMode(CapContext::ReadModeANY), 
	_traceEnabled(false), _reqCount(1), _requestBase(1)
{
	// Initialize the context with our reference and our starting routelocation.
	getContext()._parentWorker = this;
    getContext()._srvId = srvId;
	getContext().getRouteLocation().push(&getRouter());

	ActiveWorkers::get().add(this);
}

CapWorker::~CapWorker() 
{
	ActiveWorkers::get().erase(this);
}

//-------------------------------------------------------------------------------------------
Cosmos::CapArea::Pointer CapWorker::newWorker(const Cosmos::Token &area)
{								// Return an un-related relative to the current position.
	CapWorker *worker(new CapWorker(getRouter(), 0, getContext().getSrvId())); // No shared area.
	worker->setAreaName(area);
	return worker;
}

void CapWorker::setAreaName(const Cosmos::Token &t)
{ // Route to new position.
	if (_inShutdown) return;
	_router = &getRouter().getNode(t,&getContext());
}

const std::string &CapWorker::getAreaName() const
{
	return getRouter().getPath(); 
}

//-------------------------------------------------------------------------------------------
void CapWorker::setArea(const Cosmos::Token &token, Cosmos::CapArea::Pointer ptr)
{
	if (_inShutdown) return;
	if (!ptr.valid())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getAreaName()+".setArea("+token.str()+"): Invalid area given"),"");

	CapWorker *rhs(dynamic_cast<CapWorker*>(ptr.get()));
	if (rhs == 0)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getAreaName()+".setArea("+token.str()+"): Unrelated area given"),
					 ("Area = "+ptr->getAreaName()));
	if (rhs == this)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getAreaName()+".setArea("+token.str()+"): Self given for related area"),"");

	const Cosmos::CapRoute::Capability &rCap
		(getRouter().routeToCapability(token, &getContext()));

	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::Cap) || getTraceState()) {
		Cosmos::AutoLog log(AutoLog::Any, getTraceLog());	
		log <<getAreaName()<<".setArea("<<token.str()
			<<","<<rhs->getAreaName()<<")"<<std::endl;
	}
	Cosmos::CapImpl::CallBack *cBack = rCap.getCB();
	if (cBack)
		cBack->setArea(rhs->getContext(), getContext());
	else 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getAreaName()+".setArea("+token.str()+"): Unknown token"),"");
}

//--------------------------------------------------------------------------------------
CapWorker *CapWorker::makeArea(const Cosmos::Token &area)
{
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::Cap) || getTraceState()) {
		Cosmos::AutoLog log(AutoLog::Any, getTraceLog());	
		log <<getAreaName()<<".getArea("<<area.str()<<")"<<std::endl;
	}
								// Return a related relative to the current position.
	CapWorker *worker(new CapWorker(getRouter(), &getContext(), getContext().getSrvId()));

	const Cosmos::CapRoute::Capability &rCap
		(getRouter().routeToCapability(area, &getContext()));
	Cosmos::CapImpl::CallBack *cBack(rCap.getCB());

	const CapRoute::Node *router(0);
	if (cBack) {  // if there is a registered callback let it initialize the newArea.
                worker->getContext().getRouteLocation().unwind(0);
		router = cBack->getArea(worker->getContext(), getContext());
        }

	if (!router) // If no callback support, try to set as a routable position.
		worker->setAreaName(area);
	else
		worker->_router = router;

	return worker;
}

//--------------------------------------------------------------------------------------
Cosmos::CapArea::Pointer CapWorker::getArea(const Cosmos::Token &area)
{
    Cosmos::CapContext::RouteLocationSaver saver(_context);
	return makeArea(area);
}

//------------------------------------------------------------------------------------------
void CapWorker::invoke(const Cosmos::Token &token)
{
	if (_inShutdown) return;

	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::Cap) || getTraceState()) {
		Cosmos::AutoLog log(AutoLog::Any, getTraceLog());	
		log <<getAreaName()<<".invoke("<<token.str()<<")"<<std::endl;
	}

	Cosmos::CapContext::RouteLocationSaver routeSaver(getContext());

	const Cosmos::CapRoute::Capability &rCap
		(getRouter().routeToCapability(token, &getContext()));
	Cosmos::CapImpl::CallBack *cBack(rCap.getCB());
	if (cBack) 
		cBack->invoke(getContext());
	else 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getAreaName()+".invoke("+token.str()+"): Unknown token"),"");

	getContext().updateGlobalDelay();
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
// Thread activity control passed to context.  Must be done here since these methods 
//  are context private, only accessable by the worker.
void CapWorker::openActivity() {
	getContext().openActiveSession();
}
void CapWorker::closeActivity() {
	getContext().closeActiveSession();
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
Cosmos::AutoLog::LogFile &CapWorker::getTraceLog() const {
	if (_traceEnabled && _traceLog.valid()) return *_traceLog.get();
	return Cosmos::AutoLog::getTraceFile();
}

bool CapWorker::getTraceState() const {
	if (_traceLog.valid()) return _traceEnabled;
	return false;
}

void CapWorker::setTraceFile(const std::string &fname)
{
	if (_traceLog.valid() && !fname.empty() &&
		(_traceLog->getLogName() == fname)) return; // Already set to filename.

	_traceLog = 0; // clear out prior logfile.
	if (!fname.empty()) // Create new log if valid name.
		_traceLog = new AutoLog::LogFile(fname.c_str());

	_traceEnabled = _traceLog.valid();
}

const std::string &CapWorker::getTraceFileName()
{
	if (_traceLog.valid()) return _traceLog->getLogName();
	return nullstr;
}

void CapWorker::closeTraceFile()
{
	_traceEnabled = false;
	_traceLog = 0;
}

void CapWorker::setTraceEnable(bool onFlg)
{
	if (_traceLog.valid()) _traceEnabled = onFlg;
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
std::string CapWorker::help(const Cosmos::Token &t)
{
	if (_inShutdown) return "System in Shutdown";
	std::stringstream sstr;

	const LeafToken leafT(t);
	bool goDeep = (leafT == tWildC);

	const CapRoute::Node *router = &getRouter();
	if ((leafT != t) || (!t.atEnd() && !goDeep)) {
		if (goDeep) {
			const char *sep("");
			std::string tpath;
			for(Token tmp(t); tmp.more(); tmp.next(), sep=".") {
				tpath += sep;
				tpath += tmp.str(true);
			}
			router = router->findNode(tpath.c_str());
		}
		else 
			router = router->findNode(t);
	}

	if (!router) { // Requested area not known, give known areas.
		CapRoute::Node::CapMap relCaps;
		getRouter().listCapabilities(relCaps, false);

		CapRoute::Node::CapMap comCaps;
		CapRoute::Node::getCommonNode().listCapabilities(comCaps, false);

		sstr << "Unknown area: "<<t.str()
			 <<" for current tree position: "<<getAreaName()<<std::endl
			 << "Known areas: "<<std::endl;
		std::string sep;
		for(CapRoute::Node::CapMap::iterator itr(relCaps.begin()); 
			itr != relCaps.end(); ++itr, sep=",") 
			sstr<<sep<<itr->first;
		sep="";
		sstr <<std::endl<< "Common areas: "<<std::endl;
		for(CapRoute::Node::CapMap::iterator itr(comCaps.begin()); 
			itr != comCaps.end(); ++itr, sep=",") 
			sstr<<sep<<itr->first;
		sstr <<std::endl;
		return sstr.str();
	}

	std::set<std::string> capAreas;
	CapRoute::Node::CapMap theTokens;
	router->listCapabilities(theTokens, true); // Always go deep for the list.
	if (!goDeep) { // Trim at 2nd level with indication of deep areas.
		for(CapRoute::Node::CapMap::iterator itr(theTokens.begin()); itr != theTokens.end(); ) {
			Cosmos::Token currT(itr->first.c_str());
			if (!currT.more()) ++itr; // Single level tokens always print
			else {
				std::string tstr=currT.str(true);
				currT.next(); // Step to 2nd token.
				if (!currT.more()) ++itr; // Two level tokens always print also.
				else {
					// Delete multilevel tokens, but capture the area at 2 levels.
					tstr += ".";
					tstr += currT.str(true);
					capAreas.insert(tstr);
					// *** Erase is supposed to return next itr, but g++ 3.xx version does not.
					//  so we need to manually do this.
					CapRoute::Node::CapMap::iterator toDel(itr);
					++itr;
					theTokens.erase(toDel);
				}
			}
		}
	}

	sstr<<router->getPath()<<": This CAP area supports the following tokens:"<<std::endl;
	for(CapRoute::Node::CapMap::iterator itr(theTokens.begin()); itr != theTokens.end(); ++itr) {
		sstr <<"  "<<itr->first<<"\t = ";
		CapImpl::CallBack *theCb(itr->second->getCB());
		if (theCb) 
			sstr <<theCb->getDesc().getDesc()
				 <<" :: "<<theCb->getTypeName()
				 <<std::endl;
	}
	if (!capAreas.empty()) {
		sstr<<"Nested Areas:"<<std::endl;
		for(std::set<std::string>::iterator itr(capAreas.begin()); itr != capAreas.end(); ++itr)
			sstr <<"  "<<*itr<<"\t..."<<std::endl;
	}

	if (goDeep) {
		CapRoute::Node::CapMap comTokens;
		CapRoute::Node::getCommonNode().listCapabilities(comTokens, true);
		sstr << "Common area tokens: "<<std::endl;
		for(CapRoute::Node::CapMap::iterator itr(comTokens.begin()); itr != comTokens.end(); ++itr) {
			sstr <<"  "<<itr->first<<"\t = ";
			CapImpl::CallBack *theCb(itr->second->getCB());
			if (theCb) 
				sstr <<theCb->getDesc().getDesc()
					 <<" :: "<<theCb->getTypeName()
					 <<std::endl;
		}
	}
	return sstr.str();
}

//==========================================================================================
//==========================================================================================
//------------------------------------------------------------------------------------------
namespace {
	std::ostream &operator<<(std::ostream &log, const Cosmos::ConstBitArray &rhs) {
		log << rhs.numBits();
		return log;
	}
	std::ostream &operator<<(std::ostream &log, const Cosmos::BitArray &rhs) {
		log << rhs.numBits();
		return log;
	}

	// This helper class allows to have a one-shot only read-mode even when a getX throws an exception.
	// It also stuffs the read-mode into the Context so that drivers can call 
	//  context->getReadMode() to know what to do with the multi-value calls.
	class OneShotMode {
		Cosmos::CapContext::ModePusher _inContextPusher; // allows to stuff mode in CapContext 
		Cosmos::CapWorker &_parent;	// allows to restore read-mode in our area.
		OneShotMode();
		OneShotMode(const OneShotMode&);
		OneShotMode &operator=(const OneShotMode&);
	public:
		OneShotMode(Cosmos::CapWorker &par, int dflt = Cosmos::CapContext::ReadModeANY): 
			_inContextPusher(par.getContext(), ((dflt == Cosmos::CapContext::ReadModeANY) ? par.getReadMode()
												: (par.getReadMode() != Cosmos::CapContext::ReadModeANY) 
												? par.getReadMode() : dflt )), _parent(par) {}
		~OneShotMode() { _parent.setReadMode(Cosmos::CapContext::ReadModeANY); }
	};

	/******************************************
	 ** The template class
	 ** SetGetHelper avoids copying the same
	 ** code in every single getD, setD, getL,
	 ** setL, .... functions
	 **
	 ******************************************/
	template < class T, class STORAGE=T, class ARRAY=Cosmos::BasicArray<STORAGE> > class ExecHelper {
	private:
		// method pointer types:
		typedef void (Cosmos::CapImpl::CallBack::*CBSingle) (T, Cosmos::CapContext&);
		typedef void (Cosmos::CapImpl::CallBack::*CBArray)  (ARRAY&, int, int, Cosmos::CapContext&);

		Cosmos::CapWorker  &_parent;
		Cosmos::CapContext &_parCxt;
		Cosmos::CapWorker::ActiveSession _session;
		Cosmos::CapContext::RouteLocationSaver _routeSaver;
		bool _logOn;

		CBSingle _cbSingle;
		CBArray  _cbArray;

		// Disallow calls of anytype.
		ExecHelper(const ExecHelper&);
		ExecHelper& operator=(const ExecHelper&);

	public:
		// constructor with single method
		ExecHelper(Cosmos::CapWorker &p, CBSingle csm):
			_parent(p), _parCxt(p.getContext()), _session(p), _routeSaver(_parCxt),
			_logOn(Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::Cap) || p.getTraceState()), 
			_cbSingle(csm), _cbArray(0) 
		{
			COSMOS_ABORT_CHECK("Cosmos::Cap","");
		}

		// constructor with array method
		ExecHelper(Cosmos::CapWorker &p, CBArray cam):
			_parent(p), _parCxt(p.getContext()), _session(p), _routeSaver(_parCxt),
			_logOn(Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::Cap) || p.getTraceState()), 
			_cbSingle(0), _cbArray(cam)
		{
			COSMOS_ABORT_CHECK("Cosmos::Cap","");
		}

		// Destructor
		~ExecHelper() {}
	
		enum { SetSCB, CacheSCB, ValidSCB, SetACB, CacheACB, ValidACB };
		const char *getCBName(int cbType) {
			switch(cbType) {
			case SetSCB:   return ".setX(";
			case CacheSCB: return ".cacheX(";
			case ValidSCB: return ".validateX(";
			case SetACB:   return ".setXarray(";
			case CacheACB: return ".cacheXarray(";
			case ValidACB: return ".validateXarray(";
			default: return ".unknown(";
			}
		}

		// getX Method
		void getX(const Cosmos::Token &token, T value) {
			const Cosmos::CapRoute::Capability &rCap
				(_parent.getRouter().routeToCapability(token, &_parCxt));
			if (_inShutdown) return;
			Cosmos::CapImpl::CallBack *cBack = rCap.getCB();
			if (!cBack)
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (_parent.getAreaName()+".getX("+token.str()+"): Unknown token"),"");
			if (_logOn) {
				Cosmos::AutoLog log(AutoLog::Any, _parent.getTraceLog());	
				// log message at beginning as well as end, so you can 
				//  easily see what other transactions are triggered by this call
				log<<_parent.getAreaName()<<".getX("<<token.str()<<")";
				cBack->addTraceInfo(log,_parCxt);
				log<<std::endl;
			}
			(cBack->*_cbSingle)(value,_parCxt);

			if (_logOn) {
				Cosmos::AutoLog log(AutoLog::Any, _parent.getTraceLog());
				log<<_parent.getAreaName()<<".getX("<<token.str()<<")";
				cBack->addTraceInfo(log,_parCxt);
				log<<" value: "<<value<<std::endl;
			}
			_parCxt.updateGlobalDelay();
		}

		// getXarray Method
		/// This method has 2 behaviours:
		/// o while getting a single-value token type, it will return one value per pin
		/// o while getting a multi-values token type, it will return all values for the 1st pin
		void getXarray(const Cosmos::Token &token, ARRAY &array, int index, int length) {
			const Cosmos::CapRoute::Capability &rCap
				(_parent.getRouter().routeToCapability(token, &_parCxt));
			if (_inShutdown) return;
			Cosmos::CapImpl::CallBack *cBack = rCap.getCB();
			if (!cBack)
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (_parent.getAreaName()+".getXarray("+token.str()+"): Unknown token"),"");
			if (_logOn) {
				Cosmos::AutoLog log(AutoLog::Any, _parent.getTraceLog());	
				// log message at beginning as well as end, so you can easily see
				// what register reads/writes are done by this call
				log<<_parent.getAreaName()<<".getXarray("<<token.str()<<")";
				cBack->addTraceInfo(log,_parCxt);
				log<<std::endl;
			}
			(cBack->*_cbArray)(array,index,length,_parCxt);

			if (_logOn) {
				Cosmos::AutoLog log(AutoLog::Any, _parent.getTraceLog());
				log<<_parent.getAreaName()<<".getXarray("<<token.str()<<")";
				cBack->addTraceInfo(log,_parCxt);
				log<<" arraySize: "<<array.size();
				if (array.size()) {
					STORAGE val0 = array[0];
					log << ", array[0]: "<<val0;
				}
				log<<std::endl;
			}
			_parCxt.updateGlobalDelay();
		}

		// setX method
		void setX(const Cosmos::Token &token, T value, int cbtype) {
			const Cosmos::CapRoute::Capability &rCap
				(_parent.getRouter().routeToCapability(token, &_parCxt));
			if (_inShutdown) return;
			Cosmos::CapImpl::CallBack *cBack = rCap.getCB();
			if (!cBack)
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (_parent.getAreaName()+getCBName(cbtype)+token.str()+"): Unknown token"),"");
			if (_logOn) {
				Cosmos::AutoLog log(AutoLog::Any, _parent.getTraceLog());	
				log<<_parent.getAreaName()<<getCBName(cbtype)<<token.str()<<", "<<value<<")";
				cBack->addTraceInfo(log,_parCxt);
				log<<std::endl;
			}
			(cBack->*_cbSingle)(value,_parCxt);

			_parCxt.updateGlobalDelay();
		}

		// setXarray method
		void setXarray(const Cosmos::Token &token, ARRAY &array, int index, int length, int cbtype) {
			const Cosmos::CapRoute::Capability &rCap 
				(_parent.getRouter().routeToCapability(token, &_parCxt));
			if (_inShutdown) return;
			Cosmos::CapImpl::CallBack *cBack = rCap.getCB();
			if (!cBack) 
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (_parent.getAreaName()+getCBName(cbtype)+token.str()+"): Unknown token"),"");
			if (_logOn) {
				Cosmos::AutoLog log(AutoLog::Any, _parent.getTraceLog());	
				log <<_parent.getAreaName()<<getCBName(cbtype)<<token.str()<<")";
				cBack->addTraceInfo(log,_parCxt);
				log<<" arraySize: "<<array.size();
				if (array.size()) {
					STORAGE val0 = array[0];
					log << ", array[0]: "<<val0;
				}
				log <<std::endl;
			}
			(cBack->*_cbArray)(array,index,length,_parCxt);

			_parCxt.updateGlobalDelay();
		}
	};
}

//==========================================================================================
//==========================================================================================
//------------------------------------------------------------------------------------------
// Int
void CapWorker::getI(const Cosmos::Token &token, int &value)
{
	ExecHelper<int&, int> helper(*this, &CapImpl::CallBack::getI);
	OneShotMode oneShot(*this);
	helper.getX(token, value);
}

void CapWorker::setI(const Cosmos::Token &token, int value)
{
	ExecHelper<int> helper(*this, &CapImpl::CallBack::setI);
	helper.setX(token, value, helper.SetSCB);
}

void CapWorker::validateI(const Cosmos::Token &token, int value)
{
	ExecHelper<int> helper(*this, &CapImpl::CallBack::validateI);
	helper.setX(token, value, helper.ValidSCB);
}

void CapWorker::getIarray(const Cosmos::Token &token, Cosmos::ArrayOfInt &values, int index, int length)
{
	ExecHelper<int&, int> helper(*this, &CapImpl::CallBack::getIarray);
	OneShotMode oneShot(*this);
	helper.getXarray(token, values, index, length);
}

void CapWorker::setIarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfInt &values)
{
	ExecHelper<int, int, const Cosmos::ConstArrayOfInt> helper(*this, &CapImpl::CallBack::setIarray);
	helper.setXarray(token, values, offset, values.size(), helper.SetACB);
}

void CapWorker::validateIarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfInt &values)
{
	ExecHelper<int, int, const Cosmos::ConstArrayOfInt> helper(*this, &CapImpl::CallBack::validateIarray);
	helper.setXarray(token, values, offset, values.size(), helper.ValidACB);
}

//------------------------------------------------------------------------------------------
// LongLong
void CapWorker::getLL(const Cosmos::Token &token, Cosmos::long64 &value)
{
	ExecHelper<long64&, long64> helper(*this, &CapImpl::CallBack::getLL);
	OneShotMode oneShot(*this);
	helper.getX(token, value);
}

void CapWorker::setLL(const Cosmos::Token &token, Cosmos::long64 value)
{
	ExecHelper<long64> helper(*this, &CapImpl::CallBack::setLL);
	helper.setX(token, value, helper.SetSCB);
}

void CapWorker::validateLL(const Cosmos::Token &token, Cosmos::long64 value)
{
	ExecHelper<long64> helper(*this, &CapImpl::CallBack::validateLL);
	helper.setX(token, value, helper.ValidSCB);
}

void CapWorker::getLLarray(const Cosmos::Token &token, Cosmos::ArrayOfLongLong &values, int index, int length)
{
	ExecHelper<long64&, long64> helper(*this, &CapImpl::CallBack::getLLarray);
	OneShotMode oneShot(*this);
	helper.getXarray(token, values, index, length);
}

void CapWorker::setLLarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfLongLong &values)
{
	ExecHelper<long64, long64, const Cosmos::ConstArrayOfLongLong> helper(*this, &CapImpl::CallBack::setLLarray);
	helper.setXarray(token, values, offset, values.size(), helper.SetACB);
}

void CapWorker::validateLLarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfLongLong &values)
{
	ExecHelper<long64, long64, const Cosmos::ConstArrayOfLongLong> helper(*this, &CapImpl::CallBack::validateLLarray);
	helper.setXarray(token, values, offset, values.size(), helper.ValidACB);
}

//------------------------------------------------------------------------------------------
// Double
void CapWorker::getD(const Cosmos::Token &token, double &value)
{
	ExecHelper<double&, double> helper(*this, &CapImpl::CallBack::getD);
	OneShotMode oneShot(*this);
	helper.getX(token, value);
}

void CapWorker::setD(const Cosmos::Token &token, double value)
{
	ExecHelper<double> helper(*this, &CapImpl::CallBack::setD);
	helper.setX(token, value, helper.SetSCB);
}

void CapWorker::validateD(const Cosmos::Token &token, double value)
{
	ExecHelper<double> helper(*this, &CapImpl::CallBack::validateD);
	helper.setX(token, value, helper.ValidSCB);
}

void CapWorker::getDarray(const Cosmos::Token &token, Cosmos::ArrayOfDouble &values, int index, int length)
{
	ExecHelper<double&, double> helper(*this, &CapImpl::CallBack::getDarray);
	OneShotMode oneShot(*this);
	helper.getXarray(token, values, index, length);
}

void CapWorker::setDarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfDouble &values)
{
	ExecHelper<double, double, const Cosmos::ConstArrayOfDouble> helper(*this, &CapImpl::CallBack::setDarray);
	helper.setXarray(token, values, offset, values.size(), helper.SetACB);
}

void CapWorker::validateDarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfDouble &values)
{
	ExecHelper<double, double, const Cosmos::ConstArrayOfDouble> helper(*this, &CapImpl::CallBack::validateDarray);
	helper.setXarray(token, values, offset, values.size(), helper.ValidACB);
}

//------------------------------------------------------------------------------------------
// Bool
void CapWorker::getB(const Cosmos::Token &token, bool &value)
{
	ExecHelper<bool&, bool> helper(*this, &CapImpl::CallBack::getB);
	OneShotMode oneShot(*this);
	helper.getX(token, value);
}

void CapWorker::setB(const Cosmos::Token &token, bool value)
{
	ExecHelper<bool> helper(*this, &CapImpl::CallBack::setB);
	helper.setX(token, value, helper.SetSCB);
}

void CapWorker::validateB(const Cosmos::Token &token, bool value)
{
	ExecHelper<bool> helper(*this, &CapImpl::CallBack::validateB);
	helper.setX(token, value, helper.ValidSCB);
}

void CapWorker::getBarray(const Cosmos::Token &token, Cosmos::ArrayOfBool &values, int index, int length)
{
	ExecHelper<bool&, bool> helper(*this, &CapImpl::CallBack::getBarray);
	OneShotMode oneShot(*this);
	helper.getXarray(token, values, index, length);
}

void CapWorker::setBarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfBool &values)
{
	ExecHelper<bool, bool, const Cosmos::ConstArrayOfBool> helper(*this, &CapImpl::CallBack::setBarray);
	helper.setXarray(token, values, offset, values.size(), helper.SetACB);
}

void CapWorker::validateBarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfBool &values)
{
	ExecHelper<bool, bool, const Cosmos::ConstArrayOfBool> helper(*this, &CapImpl::CallBack::validateBarray);
	helper.setXarray(token, values, offset, values.size(), helper.ValidACB);
}

//------------------------------------------------------------------------------------------
// Octet (unsigned char)
void CapWorker::getO(const Cosmos::Token &token, unsigned char &value)
{
	ExecHelper<unsigned char&, unsigned char> helper(*this, &CapImpl::CallBack::getO);
	OneShotMode oneShot(*this);
	helper.getX(token, value);
}

void CapWorker::setO(const Cosmos::Token &token, unsigned char value)
{
	ExecHelper<unsigned char> helper(*this, &CapImpl::CallBack::setO);
	helper.setX(token, value, helper.SetSCB);
}

void CapWorker::validateO(const Cosmos::Token &token, unsigned char value)
{
	ExecHelper<unsigned char> helper(*this, &CapImpl::CallBack::validateO);
	helper.setX(token, value, helper.ValidSCB);
}

void CapWorker::getOarray(const Cosmos::Token &token, Cosmos::ArrayOfOctet &values, int index, int length)
{
	ExecHelper<unsigned char&, unsigned char> helper(*this, &CapImpl::CallBack::getOarray);
	OneShotMode oneShot(*this);
	helper.getXarray(token, values, index, length);
}

void CapWorker::setOarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfOctet &values)
{
	ExecHelper<unsigned char, unsigned char, const Cosmos::ConstArrayOfOctet> helper(*this, &CapImpl::CallBack::setOarray);
	helper.setXarray(token, values, offset, values.size(), helper.SetACB);
}

void CapWorker::validateOarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfOctet &values)
{
	ExecHelper<unsigned char, unsigned char, const Cosmos::ConstArrayOfOctet> helper(*this, &CapImpl::CallBack::validateOarray);
	helper.setXarray(token, values, offset, values.size(), helper.ValidACB);
}

//------------------------------------------------------------------------------------------
// String
void CapWorker::getS(const Cosmos::Token &token, std::string &value)
{
	ExecHelper<std::string&, std::string> helper(*this, &CapImpl::CallBack::getS);
	OneShotMode oneShot(*this);
	helper.getX(token, value);
}

void CapWorker::setS(const Cosmos::Token &token, const std::string &value)
{
	ExecHelper<const std::string&, const std::string> helper(*this, &CapImpl::CallBack::setS);
	helper.setX(token, value, helper.SetSCB);
}

void CapWorker::validateS(const Cosmos::Token &token, const std::string &value)
{
	ExecHelper<const std::string&, const std::string> helper(*this, &CapImpl::CallBack::validateS);
	helper.setX(token, value, helper.ValidSCB);
}

void CapWorker::getSarray(const Cosmos::Token &token, Cosmos::ArrayOfString &values, int index, int length)
{
	ExecHelper<std::string&, std::string> helper(*this, &CapImpl::CallBack::getSarray);
	OneShotMode oneShot(*this);
	helper.getXarray(token, values, index, length);
}

void CapWorker::setSarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfString &values)
{
	ExecHelper<const std::string&, std::string, const ConstArrayOfString> helper(*this, &CapImpl::CallBack::setSarray);
	helper.setXarray(token, values, offset, values.size(), helper.SetACB);
}

void CapWorker::validateSarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfString &values)
{
	ExecHelper<const std::string&, std::string, const ConstArrayOfString> helper(*this, &CapImpl::CallBack::validateSarray);
	helper.setXarray(token, values, offset, values.size(), helper.ValidACB);
}

//------------------------------------------------------------------------------------------
// BitArray
void CapWorker::getBA(const Cosmos::Token &token, Cosmos::BitArray &value)
{
	ExecHelper<BitArray&, BitArray> helper(*this, &CapImpl::CallBack::getBA);
	OneShotMode oneShot(*this, CapContext::ReadModeOR);
	helper.getX(token, value);
}

void CapWorker::setBA(const Cosmos::Token &token, const Cosmos::ConstBitArray &value)
{
	ExecHelper<const ConstBitArray&, const ConstBitArray> helper(*this, &CapImpl::CallBack::setBA);
	helper.setX(token, value, helper.SetSCB);
}

void CapWorker::validateBA(const Cosmos::Token &token, const Cosmos::ConstBitArray &value)
{
	ExecHelper<const ConstBitArray&, const ConstBitArray> helper(*this, &CapImpl::CallBack::validateBA);
	helper.setX(token, value, helper.ValidSCB);
}

void CapWorker::getBAarray(const Cosmos::Token &token, Cosmos::ArrayOfBitArray &values, int index, int length)
{
	ExecHelper<BitArray&, BitArray> helper(*this, &CapImpl::CallBack::getBAarray);
	OneShotMode oneShot(*this, CapContext::ReadModeOR);
	helper.getXarray(token, values, index, length);
}

void CapWorker::setBAarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfBitArray &values)
{
	ExecHelper<const ConstBitArray&, ConstBitArray, const ConstArrayOfBitArray> helper(*this, &CapImpl::CallBack::setBAarray);
	helper.setXarray(token, values, offset, values.size(), helper.SetACB);
}

void CapWorker::validateBAarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfBitArray &values)
{
	ExecHelper<const ConstBitArray&, ConstBitArray, const ConstArrayOfBitArray> helper(*this, &CapImpl::CallBack::validateBAarray);
	helper.setXarray(token, values, offset, values.size(), helper.ValidACB);
}

//----------------------------------------------------------------------
// Request / Retrieve interfaces
//----------------------------------------------------------------------
Cosmos::CapArea::RequestID CapWorker::allocateRequestID() {
	return _reqCount++;
}

void CapWorker::clearRequests() {
	_requestBase = _reqCount;
	while(!_requestData.empty())
		_requestData.pop_back(); // Clear unused entries without memory release
}

CapWorker::RequestedData &CapWorker::getResult(Cosmos::CapArea::RequestID id) {
	if (id >= _reqCount)
		COSMOS_THROW(RuntimeError, "CapWorker::getResult result not requested", "");
	if (id < _requestBase)
		COSMOS_THROW(RuntimeError, "CapWorker::getResult result already consumed", "");

	return _requestData[id - _requestBase];
}

//-------------------------------------------------------------------------------------------
Cosmos::CapArea::RequestID CapWorker::requestI (const Cosmos::Token &t) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::SingleI,t,id));

	int val;
	getI(t, val);
	_requestData.back().stuffI(val);
	return id;
}
Cosmos::CapArea::RequestID CapWorker::requestLL(const Cosmos::Token &t) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::SingleLL,t,id));

	Cosmos::long64 val;
	getLL(t, val);
	_requestData.back().stuffLL(val);
	return id;
}
Cosmos::CapArea::RequestID CapWorker::requestD (const Cosmos::Token &t) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::SingleD,t,id));

	double val;
	getD(t, val);
	_requestData.back().stuffD(val);
	return id;
}
Cosmos::CapArea::RequestID CapWorker::requestB (const Cosmos::Token &t) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::SingleB,t,id));

	bool val;
	getB(t, val);
	_requestData.back().stuffB(val);
	return id;
}
Cosmos::CapArea::RequestID CapWorker::requestO (const Cosmos::Token &t) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::SingleO,t,id));

	unsigned char val;
	getO(t, val);
	_requestData.back().stuffO(val);
	return id;
}
Cosmos::CapArea::RequestID CapWorker::requestS (const Cosmos::Token &t) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::SingleS,t,id));

	std::string val;
	getS(t, val);
	_requestData.back().stuffS(val);
	return id;
}
Cosmos::CapArea::RequestID CapWorker::requestBA(const Cosmos::Token &t) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::SingleBA,t,id));

	BitArray val;
	getBA(t, val);
	_requestData.back().stuffBA(val);
	return id;
}
//----------------------------
void CapWorker::retrieveI (Cosmos::CapArea::RequestID id, int &val) { 
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::SingleI)) rslt.takeI(val);
	else getI(rslt.token(), val);
}
void CapWorker::retrieveLL(Cosmos::CapArea::RequestID id, Cosmos::long64 &val) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::SingleLL)) rslt.takeLL(val);
	else getLL(rslt.token(), val);
}
void CapWorker::retrieveD (Cosmos::CapArea::RequestID id, double &val) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::SingleD)) rslt.takeD(val);
	else getD(rslt.token(), val);
}
void CapWorker::retrieveB (Cosmos::CapArea::RequestID id, bool &val) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::SingleB)) rslt.takeB(val);
	else getB(rslt.token(), val);
}
void CapWorker::retrieveO (Cosmos::CapArea::RequestID id, unsigned char &val) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::SingleO)) rslt.takeO(val);
	else getO(rslt.token(), val);
}
void CapWorker::retrieveS (Cosmos::CapArea::RequestID id, std::string &val) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::SingleS)) rslt.takeS(val);
	else getS(rslt.token(), val);
}
void CapWorker::retrieveBA(Cosmos::CapArea::RequestID id, Cosmos::BitArray &val) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::SingleBA)) rslt.takeBA(val);
	else getBA(rslt.token(), val);
}
//----------------------------
Cosmos::CapArea::RequestID CapWorker::requestIarray (const Cosmos::Token &t, int o, int l) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::ArrayI,t,id,o,l));

	ArrayOfInt arr;
	getIarray(t, arr, o,l);
	_requestData.back().stuffIarray(arr);
	return id;
}
Cosmos::CapArea::RequestID CapWorker::requestLLarray(const Cosmos::Token &t, int o, int l) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::ArrayLL,t,id,o,l));

	ArrayOfLongLong arr;
	getLLarray(t, arr, o,l);
	_requestData.back().stuffLLarray(arr);
	return id;
}
Cosmos::CapArea::RequestID CapWorker::requestDarray (const Cosmos::Token &t, int o, int l) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::ArrayD,t,id,o,l));

	ArrayOfDouble arr;
	getDarray(t, arr, o,l);
	_requestData.back().stuffDarray(arr);
	return id;
}
Cosmos::CapArea::RequestID CapWorker::requestBarray (const Cosmos::Token &t, int o, int l) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::ArrayB,t,id,o,l));

	ArrayOfBool arr;
	getBarray(t, arr, o,l);
	_requestData.back().stuffBarray(arr);
	return id;
}
Cosmos::CapArea::RequestID CapWorker::requestOarray (const Cosmos::Token &t, int o, int l) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::ArrayO,t,id,o,l));

	ArrayOfOctet arr;
	getOarray(t, arr, o,l);
	_requestData.back().stuffOarray(arr);
	return id;
}
Cosmos::CapArea::RequestID CapWorker::requestSarray (const Cosmos::Token &t, int o, int l) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::ArrayS,t,id,o,l));

	ArrayOfString arr;
	getSarray(t, arr, o,l);
	_requestData.back().stuffSarray(arr);
	return id;
}
Cosmos::CapArea::RequestID CapWorker::requestBAarray(const Cosmos::Token &t, int o, int l) { 
	RequestID id(allocateRequestID());
	_requestData.push_back(RequestedData(TransactionData::ArrayBA,t,id,o,l));

	ArrayOfBitArray arr;
	getBAarray(t, arr, o,l);
	_requestData.back().stuffBAarray(arr);
	return id;
}
//----------------------------
void CapWorker::retrieveIarray (CapArea::RequestID id, Cosmos::ArrayOfInt &arr) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::ArrayI)) rslt.takeIarray(arr);
	else getIarray(rslt.token(), arr, rslt.offset(), rslt.length());
}
void CapWorker::retrieveLLarray(CapArea::RequestID id, Cosmos::ArrayOfLongLong &arr) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::ArrayLL)) rslt.takeLLarray(arr);
	else getLLarray(rslt.token(), arr, rslt.offset(), rslt.length());
}
void CapWorker::retrieveDarray (CapArea::RequestID id, Cosmos::ArrayOfDouble &arr) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::ArrayD)) rslt.takeDarray(arr);
	else getDarray(rslt.token(), arr, rslt.offset(), rslt.length());
}
void CapWorker::retrieveBarray (CapArea::RequestID id, Cosmos::ArrayOfBool &arr) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::ArrayB)) rslt.takeBarray(arr);
	else getBarray(rslt.token(), arr, rslt.offset(), rslt.length());
}
void CapWorker::retrieveOarray (CapArea::RequestID id, Cosmos::ArrayOfOctet &arr) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::ArrayO)) rslt.takeOarray(arr);
	else getOarray(rslt.token(), arr, rslt.offset(), rslt.length());
}
void CapWorker::retrieveSarray (CapArea::RequestID id, Cosmos::ArrayOfString &arr) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::ArrayS)) rslt.takeSarray(arr);
	else getSarray(rslt.token(), arr, rslt.offset(), rslt.length());
}
void CapWorker::retrieveBAarray(CapArea::RequestID id, Cosmos::ArrayOfBitArray &arr) {
	RequestedData &rslt(getResult(id));
	if (rslt.validate(TransactionData::ArrayBA)) rslt.takeBAarray(arr);
	else getBAarray(rslt.token(), arr, rslt.offset(), rslt.length());
}
//-----------------------------------------------------------------------------------------
// Caching interfaces.
//-----------------------------------------------------------------------------------------
void CapWorker::cacheI(const Cosmos::Token &token, int value)
{
	ExecHelper<int> helper(*this, &CapImpl::CallBack::setI);
	helper.setX(token, value, helper.CacheSCB);
}
void CapWorker::cacheLL(const Cosmos::Token &token, Cosmos::long64 value)
{
	ExecHelper<long64> helper(*this, &CapImpl::CallBack::setLL);
	helper.setX(token, value, helper.CacheSCB);
}
void CapWorker::cacheD(const Cosmos::Token &token, double value)
{
	ExecHelper<double> helper(*this, &CapImpl::CallBack::setD);
	helper.setX(token, value, helper.CacheSCB);
}
void CapWorker::cacheB(const Cosmos::Token &token, bool value)
{
	ExecHelper<bool> helper(*this, &CapImpl::CallBack::setB);
	helper.setX(token, value, helper.CacheSCB);
}
void CapWorker::cacheO(const Cosmos::Token &token, unsigned char value)
{
	ExecHelper<unsigned char> helper(*this, &CapImpl::CallBack::setO);
	helper.setX(token, value, helper.CacheSCB);
}
void CapWorker::cacheS(const Cosmos::Token &token, const std::string &value)
{
	ExecHelper<const std::string&, const std::string> helper(*this, &CapImpl::CallBack::setS);
	helper.setX(token, value, helper.CacheSCB);
}
void CapWorker::cacheBA(const Cosmos::Token &token, const Cosmos::ConstBitArray &value)
{
	ExecHelper<const ConstBitArray&, const ConstBitArray> helper(*this, &CapImpl::CallBack::setBA);
	helper.setX(token, value, helper.CacheSCB);
}
//----------------------------
void CapWorker::cacheIarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfInt &values)
{
	ExecHelper<int, int, const ConstArrayOfInt> helper(*this, &CapImpl::CallBack::setIarray);
	helper.setXarray(token, values, offset, values.size(), helper.CacheACB);
}
void CapWorker::cacheLLarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfLongLong &values)
{
	ExecHelper<long64, long64, const ConstArrayOfLongLong> helper(*this, &CapImpl::CallBack::setLLarray);
	helper.setXarray(token, values, offset, values.size(), helper.CacheACB);
}
void CapWorker::cacheDarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfDouble &values)
{
	ExecHelper<double, double, const ConstArrayOfDouble> helper(*this, &CapImpl::CallBack::setDarray);
	helper.setXarray(token, values, offset, values.size(), helper.CacheACB);
}
void CapWorker::cacheBarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfBool &values)
{
	ExecHelper<bool, bool, const ConstArrayOfBool> helper(*this, &CapImpl::CallBack::setBarray);
	helper.setXarray(token, values, offset, values.size(), helper.CacheACB);
}
void CapWorker::cacheOarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfOctet &values)
{
	ExecHelper<unsigned char, unsigned char, const ConstArrayOfOctet> helper(*this, &CapImpl::CallBack::setOarray);
	helper.setXarray(token, values, offset, values.size(), helper.CacheACB);
}
void CapWorker::cacheSarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfString &values)
{
	ExecHelper<const std::string&, std::string, const ConstArrayOfString> helper(*this, &CapImpl::CallBack::setSarray);
	helper.setXarray(token, values, offset, values.size(), helper.CacheACB);
}
void CapWorker::cacheBAarray(const Cosmos::Token &token, int offset, const Cosmos::ConstArrayOfBitArray &values)
{
	ExecHelper<const ConstBitArray&, ConstBitArray, const ConstArrayOfBitArray> helper(*this, &CapImpl::CallBack::setBAarray);
	helper.setXarray(token, values, offset, values.size(), helper.CacheACB);
}
//==========================================================================================
//==========================================================================================
//------------------------------------------------------------------------------------------
CapWorker::RequestedData::~RequestedData() 
{
}

CapWorker::RequestedData::RequestedData(int k, const Cosmos::Token &t, Cosmos::CapArea::RequestID i, int o, int l):
	_seqId(i), _token(t), _reqType(k), _offset(o), _length(l)
{
}

CapWorker::RequestedData::RequestedData(const CapWorker::RequestedData &rhs):
	TransactionData(),
	_seqId(rhs._seqId), _token(static_cast<const Cosmos::Token&>(rhs._token)),
	_reqType(rhs._reqType), _offset(rhs._offset), _length(rhs._length)
{
	TransactionData::copy(rhs);
}

CapWorker::RequestedData &CapWorker::RequestedData::operator=(const CapWorker::RequestedData &rhs)
{
	if (this != &rhs) {
		_seqId   = rhs._seqId;
		_token   = static_cast<const Cosmos::Token&>(rhs._token);
		_reqType = rhs._reqType;
		_offset  = rhs._offset;
		_length  = rhs._length;
		TransactionData::copy(rhs);
	}
	return *this;
}

bool CapWorker::RequestedData::validate(int checkType) const
{
	if       (checkType == state()) return true;	// We match and have data.
	else if ((checkType == requestedType()) && (state() == Empty))
		return false;			// We match type with no data.

	std::stringstream msg;
	msg<<"Requested data type:"<<stateName(checkType)
	   <<" for RequestID["<<requestID()
	   <<"], which contains "<<stateName(requestedType())<<" data.";
	COSMOS_THROW(RuntimeError, "RequestData::validate() type mis-match", msg.str());
}

void CapWorker::RequestedData::_okToStuff(int checkType)
{
	if (validate(checkType)) // We are correct type but already have data. issue error.
		COSMOS_THROW(RuntimeError, "RequestData::okToStuff() data overload detected",
					 (std::string("Data type:")+stateName(checkType)+" overload detected."));

	_state = checkType;			// Set our type for the data we are stuffing.
}

//-----------------------------------------------------------------------
void CapWorker::RequestedData::copyI(int val)                 { stuffI(val); }
void CapWorker::RequestedData::copyLL(long64 val)             { stuffLL(val); }
void CapWorker::RequestedData::copyD (double val)             { stuffD(val); }
void CapWorker::RequestedData::copyB (bool val)               { stuffB(val); }
void CapWorker::RequestedData::copyO (unsigned char val)      { stuffO(val); }
void CapWorker::RequestedData::copyS (const std::string &val) { stuffS(val); }

void CapWorker::RequestedData::copyBA(const Cosmos::ConstBitArray &arr) {
	BitArray cpy(arr);
	stuffBA(cpy);
}

void CapWorker::RequestedData::copyIarray (const Cosmos::ConstArrayOfInt &arr) {
	ArrayOfInt cpy(arr); 
	stuffIarray(cpy); 
}

void CapWorker::RequestedData::copyLLarray(const Cosmos::ConstArrayOfLongLong &arr) {
	ArrayOfLongLong cpy(arr);
	stuffLLarray(cpy);
}

void CapWorker::RequestedData::copyDarray (const Cosmos::ConstArrayOfDouble &arr) { 
	ArrayOfDouble cpy(arr);
	stuffDarray(cpy);
}

void CapWorker::RequestedData::copyBarray (const Cosmos::ConstArrayOfBool &arr) {
	ArrayOfBool cpy(arr);
	stuffBarray(cpy);
}

void CapWorker::RequestedData::copyOarray (const Cosmos::ConstArrayOfOctet &arr) { 
	ArrayOfOctet cpy(arr);
	stuffOarray(cpy);
}

void CapWorker::RequestedData::copySarray (const Cosmos::ConstArrayOfString &arr) { 
	ArrayOfString cpy(arr);
	stuffSarray(cpy);
}

void CapWorker::RequestedData::copyBAarray(const Cosmos::ConstArrayOfBitArray &arr) { 
	ArrayOfBitArray cpy(arr.size()); 
	for(int i(0); i<arr.size(); ++i)
		cpy[i] = arr[i];
	stuffBAarray(cpy); 
}

//-----------------------------------------------------------------------
void CapWorker::RequestedData::stuffI(int val)
{ 
	_okToStuff(TransactionData::SingleI);
	_theData.valI = val;
}

void CapWorker::RequestedData::stuffLL(long64 val)
{ 
	_okToStuff(TransactionData::SingleLL);
	_theData.valLL = val;
}

void CapWorker::RequestedData::stuffD (double val)
{ 
	_okToStuff(TransactionData::SingleD);
	_theData.valD = val;
}

void CapWorker::RequestedData::stuffB (bool val)
{ 
	_okToStuff(TransactionData::SingleB);
	_theData.valB = val;
}

void CapWorker::RequestedData::stuffO (unsigned char val)
{ 
	_okToStuff(TransactionData::SingleO);
	_theData.valO = val;
}

void CapWorker::RequestedData::stuffS (const std::string &val)
{ 
	_okToStuff(TransactionData::SingleS);
	_valS = val;
}

void CapWorker::RequestedData::stuffBA(Cosmos::BitArray &arr)
{ 
	_okToStuff(TransactionData::SingleBA);
	_theData.arr.size  = arr.size();
	_theData.arr.ptrAI = arr.getBuffer(true);
}

void CapWorker::RequestedData::stuffIarray (Cosmos::ArrayOfInt &arr)
{ 
	_okToStuff(TransactionData::ArrayI);
	_theData.arr.size  = arr.size();
	_theData.arr.ptrAI = arr.getBuffer(true);
}

void CapWorker::RequestedData::stuffLLarray(Cosmos::ArrayOfLongLong &arr)
{ 
	_okToStuff(TransactionData::ArrayLL);
	_theData.arr.size   = arr.size();
	_theData.arr.ptrALL = arr.getBuffer(true);
}

void CapWorker::RequestedData::stuffDarray (Cosmos::ArrayOfDouble &arr)
{ 
	_okToStuff(TransactionData::ArrayD);
	_theData.arr.size  = arr.size();
	_theData.arr.ptrAD = arr.getBuffer(true);
}

void CapWorker::RequestedData::stuffBarray (Cosmos::ArrayOfBool &arr)
{ 
	_okToStuff(TransactionData::ArrayB);
	_theData.arr.size  = arr.size();
	_theData.arr.ptrAB = arr.getBuffer(true);
}

void CapWorker::RequestedData::stuffOarray (Cosmos::ArrayOfOctet &arr)
{ 
	_okToStuff(TransactionData::ArrayO);
	_theData.arr.size  = arr.size();
	_theData.arr.ptrAO = arr.getBuffer(true);
}

void CapWorker::RequestedData::stuffSarray (Cosmos::ArrayOfString &arr)
{ 
	_okToStuff(TransactionData::ArrayS);
	_theData.arr.size  = arr.size();
	_theData.arr.ptrAS = arr.getBuffer(true);
}

void CapWorker::RequestedData::stuffBAarray(Cosmos::ArrayOfBitArray &arr)
{ 
	_okToStuff(TransactionData::ArrayBA);
	_theData.arr.size   = arr.size();
	_theData.arr.ptrABA = arr.getBuffer(true);
}

//-----------------------------------------------------------------------
