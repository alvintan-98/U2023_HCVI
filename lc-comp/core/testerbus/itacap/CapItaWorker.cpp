/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CapItaWorker.h" // Assure can build standalone.
#include "testerbus/capconnect/TesterBusCap.h"
#include "cosmlib/exception/Abort.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/manager/BusManager.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/InstrTypeRsrcIter.h"
#include "cap/worker/server/RouteTree.h"
#include "ItaFactory.h"

using namespace LTXC;
using Core::TesterBus::CapItaWorker;
using Core::TesterBus::BusManager;


//-------------------------------------------------------------------------------------------
namespace {
	Cosmos::CapImpl::DriverDesc _desc("CAP.ITA - root ITA CapFactory providing the CapItaWorker linkage.");

	class ItaCapRoot : public Cosmos::CapFactory, private Core::TesterBus::TesterItf {
	public:
		ItaCapRoot(): CapFactory("ITA") { }
		~ItaCapRoot() { }
		Cosmos::CapRoute::Node &rootNode() {
			static Cosmos::CapRoute::Node &root(Cosmos::CapRoute::Node::getRootNode().createNode(getNameToken()));
			return root;
		}
		const Cosmos::CapImpl::DriverDesc &getDescription() const { return _desc; }
		void doInit(Cosmos::CapContext&);
		void doReset(Cosmos::CapContext&);
	private: // Disallow any copies.
		ItaCapRoot(const ItaCapRoot&);
		ItaCapRoot &operator=(const ItaCapRoot&);
	};

	ItaCapRoot _itaCap;		// ItaRoot factory.
}

//-------------------------------------------------------------------------------------------
// Perform the ITA driver initialization (called once at program startup).
void ItaCapRoot::doInit(Cosmos::CapContext &cxt)
{
	const Core::ItaFactory::Factories &list(Core::ItaFactory::getRegisteredFactories());
	Core::ItaContext &itaCxt(Core::TesterBusCap::getItaContext(cxt));

	Core::Resource allRsrcs("AllSystemResources"); // System Init forces AllSystemResources.

	for(Core::InstrTypeRsrcIter tItr(allRsrcs); !tItr.atEnd(); ++tItr) {
		Core::HWContext::ResourcePusher push(itaCxt.getHWContext(), *tItr);
		Core::InstrumentBase *iBase(tItr.getFirstResourceItem().currInstrumentBase());
		if (iBase) 
			iBase->initialize(itaCxt.getHWContext());

		for(Core::ItaFactory::Factories::const_iterator itr(list.begin()), etr(list.end()); itr != etr; ++itr)
			if (&tItr.getInstrTypeInfo() == &(*itr)->getInstrTypeInfo()) {
				COSMOS_ABORT_CHECK("Core::Ita::SystemInitialize",(*itr)->getName());
				(*itr)->doInit(itaCxt);
			}
	}
	BusManager::getInstance().setTBusState(Core::TesterBus::CapSysInit);
}

// Perform the System Full Reset for the resourced drivers.
void ItaCapRoot::doReset(Cosmos::CapContext &cxt)
{
	const Core::ItaFactory::Factories &list(Core::ItaFactory::getRegisteredFactories());
	Core::ItaContext &itaCxt(Core::TesterBusCap::getItaContext(cxt));

	for(Core::InstrTypeRsrcIter tItr(itaCxt.getResource()); !tItr.atEnd(); ++tItr) {
		Core::HWContext::ResourcePusher push(itaCxt.getHWContext(), *tItr);
		Core::InstrumentBase *iBase(tItr.getFirstResourceItem().currInstrumentBase());
		if (iBase) 
			iBase->fullReset(itaCxt.getHWContext());

		for(Core::ItaFactory::Factories::const_iterator itr(list.begin()), etr(list.end()); itr != etr; ++itr)
			if (&tItr.getInstrTypeInfo() == &(*itr)->getInstrTypeInfo()) {
				COSMOS_ABORT_CHECK("Core::Ita::FullReset",(*itr)->getName());
				(*itr)->doReset(itaCxt);
			}
	}
	BusManager::getInstance().setTBusState(Core::TesterBus::CapSysReset);
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
Core::ItaContext::ItaContext(Cosmos::CapContext &cxt):
	_capParent(cxt)
{
}

Core::ItaContext::~ItaContext()
{
}

std::string Core::ItaContext::getAreaName() const 
{
	std::stringstream sstr;
	sstr<<getCapContext().getAreaName();
	const InstrumentTypeInfo *tInfo(_hwContext.getResource().currInstrTypeInfo());
	if (tInfo) sstr<<"["<<tInfo->getFactoryName()<<"]";
	else if (_hwContext.getResource().empty()) sstr<<"[NULL]";
	else sstr<<"[MixedInstrumentTypes]";
	return sstr.str();
}

//-------------------------------------------------------------------------------------------
void CapItaWorker::addCB(const Cosmos::Token &area, const Cosmos::Token &token, Core::TesterBus::ItaCallBack *cb) 
{
	if (!cb) return;

	CapItaWorker *itaWorker(0);
	const Cosmos::CapRoute::Item *item(_itaCap.rootNode().createNode(area).findItem(token,false,0));
	if (item) {
		Cosmos::CapImpl::CallBack *capCb(item->getCap().getCB());
		if (capCb) {
			itaWorker = dynamic_cast<Core::TesterBus::CapItaWorker*>(capCb);
			if (!itaWorker)
				COSMOS_THROW(Cosmos::RuntimeError, 
							 ("CapItaWorker.addCB("+cb->getFullPath()+"): collision with non-ITA callback"),
							 ("Existing callback:"+capCb->getTokenName()));
		}
	}
	if (!itaWorker) {
		std::string tDesc("ItaCB: ");
		tDesc += cb->getCBToken().getDesc().getDesc();
		itaWorker = new CapItaWorker(new Cosmos::CapImpl::CallbackToken(token, tDesc.c_str())); // Create new worker.
		_itaCap.rootNode().createNode(area).addCB(token, itaWorker);
	}
	const InstrumentTypeInfo &tInfo(cb->getFactory().getInstrTypeInfo());
	int idx(tInfo.getTypeId());
	if (itaWorker->_instrCBs[idx]) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("CapItaWorker.addCB("+cb->getFullPath()+"): Instrument driver collision"),
					 ("Existing callback:"+(itaWorker->_instrCBs[idx]->getFullPath())));

	itaWorker->_instrCBs.insert(idx, cb);  // Insert / expand table.
	itaWorker->_methodMask |= cb->methodType();
}

void CapItaWorker::removeCB(const Cosmos::Token &area, const Cosmos::Token &token, const Core::InstrumentTypeInfo &tInfo)
{
	const Cosmos::CapRoute::Node *node(_itaCap.rootNode().routeToNode(area,0));
	if (!node) return;
	const Cosmos::CapRoute::Item *item(node->findItem(token,false,0));
	if (!item) return;
	CapItaWorker *itaWorker(dynamic_cast<Core::TesterBus::CapItaWorker*>(item->getCap().getCB()));
	if (!itaWorker) return;
	itaWorker->_instrCBs.insert(tInfo.getTypeId(), 0);  // Dereference instr driver.
}

//-------------------------------------------------------------------------------------------
CapItaWorker::CapItaWorker(Cosmos::CapImpl::CallbackToken *cbt):
	CallBack(*cbt, &_itaCap), _myCBT(cbt)
{
}

CapItaWorker::~CapItaWorker()
{
	delete _myCBT;
}

const Cosmos::CapImpl::CallbackToken &CapItaWorker::getCBToken() const
{
	return CallBack::getCBToken();
}

void CapItaWorker::addTraceInfo(std::ostream &str, Cosmos::CapContext &cxt) const
{
	str<<", "<<Core::TesterBusCap::getHWC(cxt).getResource();
}

unsigned int CapItaWorker::methodType() const
{ 
	unsigned int msk(0);
	for(unsigned int i(0); i<_instrCBs.size(); ++i) {
		Core::TesterBus::ItaCallBack *cb(_instrCBs[i]);
		if (cb) msk |= cb->methodType();
	}
	return msk;
}

//-------------------------------------------------------------------------------------------
void CapItaWorker::invoke(Cosmos::CapContext &cxt) 
{
	ItaContext &itaCxt(Core::TesterBusCap::getItaContext(cxt));
	bool hasRsrc(false);
	int wasUsed(false);
	for(Core::InstrTypeRsrcIter tItr(itaCxt.getResource()); !tItr.atEnd(); ++tItr) {
		COSMOS_ABORT_CHECK("Core::Ita","");
		Core::HWContext::ResourcePusher push(itaCxt.getHWContext(), *tItr);
		hasRsrc = true; // Getting into loop indicates a rsrc is in the list.

		int idx(tItr.getInstrTypeInfo().getTypeId());
		Core::TesterBus::ItaCallBack *cb(getCBs()[idx]);
		if (cb) {
			wasUsed = true;
			cb->invoke(itaCxt);
		}
	}
	if (!wasUsed) {	// Nobody registered for token, issue error.
		if (!hasRsrc && !itaCxt.isEmptyUserDef()) { // User gave a valid resource, but it is empty for current setup.
		} // This is not an error, simply return the default zero value, IE: an empty array.
		else
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (itaCxt.getCapContext().getAreaName()+"invoke("+getTokenName()+"): Non-resourced token"),
						 ("Resource:"+itaCxt.getHWContext().getLocalResource().getName()));
	}
	itaCxt.getHWContext().updateGlobalDelay(); // Push delay to threadContext.
}

const Cosmos::CapRoute::Node *CapItaWorker::getArea(Cosmos::CapContext &val, Cosmos::CapContext &cxt) 
{
	ItaContext &itaCxt(Core::TesterBusCap::getItaContext(cxt));
	ItaContext &valCxt(Core::TesterBusCap::getItaContext(val));
	bool hasRsrc(false);
	int wasUsed(false);
	const Cosmos::CapRoute::Node *retVal(0);
	for(Core::InstrTypeRsrcIter tItr(itaCxt.getResource()); !tItr.atEnd(); ++tItr) {
		COSMOS_ABORT_CHECK("Core::Ita","");
		Core::HWContext::ResourcePusher push(itaCxt.getHWContext(), *tItr);
		hasRsrc = true; // Getting into loop indicates a rsrc is in the list.

		int idx(tItr.getInstrTypeInfo().getTypeId());
		Core::TesterBus::ItaCallBack *cb(getCBs()[idx]);
		if (cb) {
			wasUsed = true;
			const Cosmos::CapRoute::Node *node(cb->getArea(valCxt, itaCxt));
			if (node && !retVal) retVal = node;	// First node detected is return value.
		}
	}
	if (!wasUsed) {	// Nobody registered for token, issue error.
		if (!hasRsrc && !itaCxt.isEmptyUserDef()) { // User gave a valid resource, but it is empty for current setup.
		} // This is not an error, simply return the default zero value, IE: an empty area, system will do default.
		else
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (itaCxt.getCapContext().getAreaName()+"getArea("+getTokenName()+"): Non-resourced token"),
						 ("Resource:"+itaCxt.getHWContext().getLocalResource().getName()));
	}
	itaCxt.getHWContext().updateGlobalDelay(); // Push delay to threadContext.
	return retVal; // For getArea, system will do default if callback does not exist.
}

void CapItaWorker::setArea(Cosmos::CapContext &val, Cosmos::CapContext &cxt) 
{
	ItaContext &itaCxt(Core::TesterBusCap::getItaContext(cxt));
	ItaContext &valCxt(Core::TesterBusCap::getItaContext(val));
	bool hasRsrc(false);
	int wasUsed(false);
	for(Core::InstrTypeRsrcIter tItr(itaCxt.getResource()); !tItr.atEnd(); ++tItr) {
		COSMOS_ABORT_CHECK("Core::Ita","");
		Core::HWContext::ResourcePusher push(itaCxt.getHWContext(), *tItr);
		hasRsrc = true; // Getting into loop indicates a rsrc is in the list.

		int idx(tItr.getInstrTypeInfo().getTypeId());
		Core::TesterBus::ItaCallBack *cb(getCBs()[idx]);
		if (cb) {
			wasUsed = true;
			cb->setArea(valCxt, itaCxt);
		}
	}
	if (!wasUsed) {	// Nobody registered for token, issue error.
		if (!hasRsrc && !itaCxt.isEmptyUserDef()) { // User gave a valid resource, but it is empty for current setup.
		} // This is not an error, simply return the default zero value, IE: an empty array.
		else
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (itaCxt.getCapContext().getAreaName()+"setArea("+getTokenName()+"): Non-resourced token"),
						 ("Resource:"+itaCxt.getHWContext().getLocalResource().getName()));
	}
	itaCxt.getHWContext().updateGlobalDelay(); // Push delay to threadContext.
}

//-------------------------------------------------------------------------------------------
//==========================================================================================
namespace {
	// this function will retrieve all tokens from a string, sort-unique them and re-concatenate them back to one string
	// e.g. tokenizeSortUniqueAndConcat(" Seattle Paris   Munich Berlin  Bombay Paris Sacramento  Seattle Berlin   Munich ", ' ')
	//     => "Berlin Bombay Munich Paris Sacramento Seattle"
	void tokenizeSortUniqueAndConcat(std::string &val, bool skipIfCR)
	{
		std::set<std::string> tokens; // use a set to sort & remove doublons

		// first off, tokenize the input string
		char c;
		std::string::size_type i = 0, end = val.length();
		while (i < end) {
			while((i < end) && isspace(c = val[i])) { // Skip WS
				if ((c == '\n') && skipIfCR) return; // Embedded CR, if flagged, skip tokenizing.
				++i;
			}
			if (i < end) { // Something exists.
				std::string::size_type j = i;
				while((++i < end) && !isspace(c = val[i]));
				tokens.insert(val.substr(j, i-j));
			}
		}

		// now re-build a string by re-concatenating all tokens
		val.clear();
		for (std::set<std::string>::iterator it = tokens.begin(), end = tokens.end(); it!=end;) {
			val += *it++;
			if (it != end) val += ' ';
		}
	}

	// default behaviour for any type (unless otherwise specified below)
	template <class T>
	const std::string &itaTypeName(T &lhs) {
		static std::string _dflt("Unknown");
		return _dflt;
	}
	template <class T>
	void itaTypeOperator(T &lhs, const T &rhs, int readMode) {
		if (readMode != Cosmos::CapContext::ReadModeANY)
			COSMOS_THROW(Cosmos::RuntimeError, "CapItaWorker::getX(), invalid readMode", 
						 ("Type="+itaTypeName(lhs)+", ReadMode="+Cosmos::CapContext::readModeName(readMode)));
		lhs = rhs;
	}
	template <class T>
	bool itaTypeInit(T &val, int readMode) {
		if (readMode != Cosmos::CapContext::ReadModeANY)
			COSMOS_THROW(Cosmos::RuntimeError, "CapItaWorker::getX(), invalid readMode", 
						 ("Type="+itaTypeName(val)+", ReadMode="+Cosmos::CapContext::readModeName(readMode)));
		return false;
	}
	template <class T>
	void itaTypeFinalize(T &val, int readMode) {
		// nothing to do by default
	}
	/*********************************************************************/
	/* This allows to zero a value that is read through the NullResource */
	/*********************************************************************/
	template <class T>
	void itaTypeZero (T &val) {
		val = 0;
	}

	bool itaValidReadMode(int readMode) {
		switch (readMode) {
		case Cosmos::CapContext::ReadModeANY: 
		case Cosmos::CapContext::ReadModeAND: 
		case Cosmos::CapContext::ReadModeOR :
		case Cosmos::CapContext::ReadModeBITAND: 
		case Cosmos::CapContext::ReadModeBITOR :
		case Cosmos::CapContext::ReadModeMIN:
		case Cosmos::CapContext::ReadModeMAX:
		case Cosmos::CapContext::ReadModeADD: return true;
		default: return false;
		}
	}

	// template functions overloading: define here all AND/OR operations for ITA types which should allow it
	// ---Long------------------------------
	const std::string &itaTypeName(int &lhs) {
		static std::string _name("Int");
		return _name;
	}
	void itaTypeOperator(int &lhs, const int &rhs, int readMode) {
		switch (readMode) {
		case Cosmos::CapContext::ReadModeAND   : lhs = lhs && rhs; break;
		case Cosmos::CapContext::ReadModeOR    : lhs = lhs || rhs; break;
		case Cosmos::CapContext::ReadModeBITAND: lhs &= rhs;       break;
		case Cosmos::CapContext::ReadModeBITOR : lhs |= rhs;       break;
		case Cosmos::CapContext::ReadModeMIN   : lhs = (lhs < rhs) ? lhs : rhs; break;
		case Cosmos::CapContext::ReadModeMAX   : lhs = (lhs > rhs) ? lhs : rhs; break;
		case Cosmos::CapContext::ReadModeADD   : lhs += rhs;       break;
		default: lhs = rhs; break; // Cosmos::CapContext::ReadModeANY: 
		}
	}
	bool itaTypeInit(int &val, int readMode) {
		switch (readMode) {
		case Cosmos::CapContext::ReadModeANY   : val =  0; return false; // Do not use temp value.
		case Cosmos::CapContext::ReadModeAND   : val =  1; break; 
		case Cosmos::CapContext::ReadModeBITAND: val = -1; break; 
		case Cosmos::CapContext::ReadModeMIN   : val =  0x7fffffff; break; 
		case Cosmos::CapContext::ReadModeMAX   : val = -0x7fffffff; break; 
		default: val = 0; break;
		}
		return true;
	}

	// ---LongLong------------------------------
	const std::string &itaTypeName(Cosmos::long64 &lhs) {
		static std::string _name("Long64");
		return _name;
	}
	void itaTypeOperator(Cosmos::long64 &lhs, const Cosmos::long64 &rhs, int readMode) {
		switch (readMode) {
		case Cosmos::CapContext::ReadModeAND   : lhs = lhs && rhs; break;
		case Cosmos::CapContext::ReadModeOR    : lhs = lhs || rhs; break;
		case Cosmos::CapContext::ReadModeBITAND: lhs &= rhs;       break;
		case Cosmos::CapContext::ReadModeBITOR : lhs |= rhs;       break;
		case Cosmos::CapContext::ReadModeMIN   : lhs = (lhs < rhs) ? lhs : rhs; break;
		case Cosmos::CapContext::ReadModeMAX   : lhs = (lhs > rhs) ? lhs : rhs; break;
		case Cosmos::CapContext::ReadModeADD   : lhs += rhs;       break;
		default: lhs = rhs; break; // Cosmos::CapContext::ReadModeANY: 
		}
	}
	bool itaTypeInit(Cosmos::long64 &val, int readMode) {
		switch (readMode) {
		case Cosmos::CapContext::ReadModeANY   : val =  0; return false; // Do not use temp value.
		case Cosmos::CapContext::ReadModeAND   : val =  1; break; 
		case Cosmos::CapContext::ReadModeBITAND: val = -1; break; 
		case Cosmos::CapContext::ReadModeMIN   : val =  0x7fffffffffffffffLL; break; 
		case Cosmos::CapContext::ReadModeMAX   : val = -0x7fffffffffffffffLL; break; 
		default: val = 0; break;
		}
		return true;
	}

	// ---Double-----------------------------
	const std::string &itaTypeName(double &lhs) {
		static std::string _name("Double");
		return _name;
	}
	void itaTypeOperator(double &lhs, const double &rhs, int readMode) {
		switch (readMode) {
		case Cosmos::CapContext::ReadModeMIN: lhs = (lhs < rhs) ? lhs : rhs; break;
		case Cosmos::CapContext::ReadModeMAX: lhs = (lhs > rhs) ? lhs : rhs; break;
		case Cosmos::CapContext::ReadModeADD: lhs += rhs; break;
		default: lhs = rhs; break; // Cosmos::CapContext::ReadModeANY: 
		}
	}
	bool itaTypeInit(double &val, int readMode) {
		switch (readMode) {
		case Cosmos::CapContext::ReadModeANY : val = 0; return false; // Do not use temp value.
		case Cosmos::CapContext::ReadModeADD : val = 0;       break; 
		case Cosmos::CapContext::ReadModeMIN : val =  1e+238; break; 
		case Cosmos::CapContext::ReadModeMAX : val = -1e+238; break; 
		default: COSMOS_THROW(Cosmos::RuntimeError, "CapItaWorker::getD(), invalid readMode", 
							  ("Type="+itaTypeName(val)+", ReadMode="+Cosmos::CapContext::readModeName(readMode)));
		}
		return true;
	}

	// ---Bool------------------------------
	const std::string &itaTypeName(bool &lhs) {
		static std::string _name("Bool");
		return _name;
	}
	void itaTypeOperator(bool &lhs, const bool &rhs, int readMode) {
		switch (readMode) {
		case Cosmos::CapContext::ReadModeAND: lhs = lhs && rhs; break;
		case Cosmos::CapContext::ReadModeOR : lhs = lhs || rhs; break;
		default: lhs = rhs; break; // Cosmos::CapContext::ReadModeANY: 
		}
	}
	bool itaTypeInit(bool &val, int readMode) {
		switch (readMode) {
		case Cosmos::CapContext::ReadModeANY : val = 0; return false; // Do not use temp value.
		case Cosmos::CapContext::ReadModeOR  : val = 0; break; 
		case Cosmos::CapContext::ReadModeAND : val = 1; break; 
		default: COSMOS_THROW(Cosmos::RuntimeError, "CapItaWorker::getB(), invalid readMode", 
							  ("Type="+itaTypeName(val)+", ReadMode="+Cosmos::CapContext::readModeName(readMode)));
		}
		return true;
	}

	// ---String-----------------------------
	const std::string &itaTypeName(std::string &lhs) {
		static std::string _name("String");
		return _name;
	}
	void itaTypeOperator (std::string &lhs, const std::string &rhs, int readMode) {
		switch (readMode) {
		case Cosmos::CapContext::ReadModeOR :
		case Cosmos::CapContext::ReadModeADD: {
			if (!lhs.empty()) lhs += " ";
			lhs += rhs; 
			break;
		}
		default: lhs = rhs; break; // Cosmos::CapContext::ReadModeANY: 
		}
	}
	bool itaTypeInit(std::string &val, int readMode) {
		switch (readMode) {
		case Cosmos::CapContext::ReadModeANY : val.clear(); return false; // Do not use temp value.
		case Cosmos::CapContext::ReadModeOR  :
		case Cosmos::CapContext::ReadModeADD : val.clear(); break; 
		default: COSMOS_THROW(Cosmos::RuntimeError, "CapItaWorker::getS(), invalid readMode", 
							  ("Type="+itaTypeName(val)+", ReadMode="+Cosmos::CapContext::readModeName(readMode)));
		}
		return true;
	}
	void itaTypeFinalize(std::string &val, int readMode) {
		if (readMode == Cosmos::CapContext::ReadModeADD || readMode == Cosmos::CapContext::ReadModeOR) {
			tokenizeSortUniqueAndConcat(val, readMode == Cosmos::CapContext::ReadModeADD);
		}
	}
	void itaTypeZero (std::string & val) {
		val = "";
	}

	// ---BitArray------------------------------
	const std::string &itaTypeName(Cosmos::BitArray &lhs) {
		static std::string _name("BitArray");
		return _name;
	}

	bool itaTypeInit(Cosmos::BitArray &val, int readMode) {
		switch (readMode) {
		case Cosmos::CapContext::ReadModeANY: ; break; 
		case Cosmos::CapContext::ReadModeOR : ; break;
		default: COSMOS_THROW(Cosmos::RuntimeError, "CapItaWorker::getBA(), invalid readMode", 
							  ("Type="+itaTypeName(val)+", ReadMode="+Cosmos::CapContext::readModeName(readMode)));
		}
		return false;
	}
	void itaTypeZero(Cosmos::BitArray &val) {
		val.clear();
	}

	/******************************************
	 ** The template class
	 ** SetGetHelper avoids copying the same
	 ** code in every single getD, setD, getL,
	 ** setL, .... functions
	 **
	 ******************************************/
	template < class T, class STORAGE=T, class ARRAY=Cosmos::BasicArray<STORAGE> > class ExecHelper {

		CapItaWorker     &_parent;
		Core::ItaContext &_itaCxt;

		// Disallow calls of anytype.
		ExecHelper(const ExecHelper&);
		ExecHelper& operator=(const ExecHelper&);

	public:
		ExecHelper(CapItaWorker &p, Cosmos::CapContext &cxt):
			_parent(p), _itaCxt(Core::TesterBusCap::getItaContext(cxt)) {
		}

		// Destructor
		~ExecHelper() {}
	
		// method pointer types:
		typedef void (Core::TesterBus::ItaCallBack::*CBSGet) (T, Core::ItaContext&);
		typedef void (Core::TesterBus::ItaCallBack::*CBSSet) (T, Core::ItaContext&, bool);
		typedef void (Core::TesterBus::ItaCallBack::*CBAGet) (ARRAY&, int, int, Core::ItaContext&);
		typedef void (Core::TesterBus::ItaCallBack::*CBASet) (ARRAY&, int, int, Core::ItaContext&, bool);

		// getX Method
		void getX(T value, CBSGet cbSGet) {
			bool hasRsrc(false);
			int wasUsed(false);

			//XXXX Convert to use rCap registered token ReadMode or'd with context ReadMode.
			int readMode(_itaCxt.getReadMode());
			if (!itaValidReadMode(readMode)) 
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (_itaCxt.getCapContext().getAreaName()+".getX("+
							  _parent.getTokenName()+"): Invalid readmode defined."), 
							 ("Type="+itaTypeName(value)+", ReadMode="+Cosmos::CapContext::readModeName(readMode)));

			// initialize the return value.
			bool useTempVar(itaTypeInit(value, readMode)); 

			for(Core::InstrTypeRsrcIter tItr(_itaCxt.getResource()); !tItr.atEnd(); ++tItr) {
				COSMOS_ABORT_CHECK("Core::Ita","");
				Core::HWContext::ResourcePusher push(_itaCxt.getHWContext(), *tItr);
				hasRsrc = true; // Getting into loop indicates a rsrc is in the list.

				int idx(tItr.getInstrTypeInfo().getTypeId());
				Core::TesterBus::ItaCallBack *cb(_parent.getCBs()[idx]);
				if (cb) {
					if (!wasUsed || !useTempVar) { // First iteration always uses direct value.
						wasUsed = true; 

						// if ReadModeANY, update to firstPin resource, otherwise, use the type-resource above)!
						if (readMode == Cosmos::CapContext::ReadModeANY)
							tItr.updateToFirstResource();

						(cb->*cbSGet)(value, _itaCxt);

						if (readMode == Cosmos::CapContext::ReadModeANY)
							break; // Any read returns first value from first instrument.
					}
					else {
						STORAGE tempValue; // declare the value that will be passed down to the drivers
						itaTypeInit(tempValue, readMode);

						(cb->*cbSGet)(tempValue, _itaCxt);

						// perform the cumulative AND/OR/... 
						itaTypeOperator(value, tempValue, readMode);
					}
				}
			}
			if (!wasUsed) {	// Nobody registered for token, issue error.
				if (!hasRsrc && !_itaCxt.isEmptyUserDef()) // User gave a valid resource, but it is empty for current setup.
					itaTypeZero(value);	// This is not an error, simply return the default zero value.
				else
					COSMOS_THROW(Cosmos::RuntimeError, 
								 (_itaCxt.getCapContext().getAreaName()+".getX("+
								  _parent.getTokenName()+"): Non-resourced token"),
								 ("Resource:"+_itaCxt.getHWContext().getLocalResource().getName()));
			}
			else 
				itaTypeFinalize (value, readMode); // performs a post treatment on the value

			_itaCxt.getHWContext().updateGlobalDelay(); // Push delay to threadContext.
		}

		// getXarray Method
		/// This method has 2 behaviours:
		/// o while getting a single-value token type, it will return one value per pin
		/// o while getting a multi-values token type, it will return all values for the 1st pin
		void getXarray(ARRAY &arr, int ofs, int len, CBAGet cbAGet, CBSGet cbSGet) {

			bool hasRsrc(false);
			bool wasUsed(false);
			bool readAny(_itaCxt.getReadMode() == Cosmos::CapContext::ReadModeANY);
			int asize(0);
			if (!_parent.isMultiValue()) { // one value per selected resource
				if (ofs || len) 
					COSMOS_THROW(Cosmos::RuntimeError, 
								 (_itaCxt.getCapContext().getAreaName()+".getXarray("+
								  _parent.getTokenName()+"): Invalid offset/length defined."), 
								 "Set both to 0 for per resource value access");

				asize = _itaCxt.getResource().getArraySize();
				arr.alloc(asize); // Assume default done here so not needed below.
			}

			enum { OpenMode=0, ArrayMode=1, RsrcMode=2 } mode(OpenMode);
			for(Core::InstrTypeRsrcIter tItr(_itaCxt.getResource()); !tItr.atEnd(); ++tItr) {
				COSMOS_ABORT_CHECK("Core::Ita","");
				Core::HWContext::ResourcePusher push(_itaCxt.getHWContext(), *tItr);
				hasRsrc = true; // Getting into loop indicates a rsrc is in the list.

				int idx(tItr.getInstrTypeInfo().getTypeId());
				Core::TesterBus::ItaCallBack *cb(_parent.getCBs()[idx]);
				if (cb) {
					wasUsed = true;
					if (cb->isMultiValue()) {
						if (mode == RsrcMode) 
							COSMOS_THROW(Cosmos::RuntimeError, 
										 (_itaCxt.getCapContext().getAreaName()+".getXarray("
										  +_parent.getTokenName()+"): Mixed access mode detected"),
										 ("PerRsrc and ArrayData usage detected for Resource:"
										  +_itaCxt.getHWContext().getLocalResource().getName()));
						mode = ArrayMode;
						if (readAny) // if ReadModeANY, update to firstPin resource.
							tItr.updateToFirstResource();

						(cb->*cbAGet)(arr, ofs, len, _itaCxt);
						if (readAny) break; // Any read returns first value from first instrument.
					}
					else { // Expand to per-resource array data.
						if (mode == ArrayMode) 
							COSMOS_THROW(Cosmos::RuntimeError, 
										 (_itaCxt.getCapContext().getAreaName()+".getXarray("
										  +_parent.getTokenName()+"): Mixed access mode detected"),
										 ("PerRsrc and ArrayData usage detected for Resource:"
										  +_itaCxt.getHWContext().getLocalResource().getName()));
						mode = RsrcMode;
						if (!asize && (len > 0)) // Size array if not already done.
							arr.alloc(asize = len);
						for(Core::RsrcItemIter rItr(_itaCxt.getResource()); !rItr.atEnd(); ++rItr) {
							Core::HWContext::ResourcePusher push(_itaCxt.getHWContext(), *rItr);
							STORAGE rsrcVal; // declare the value for the resource.
							(cb->*cbSGet)(rsrcVal, _itaCxt);
							for(Core::Resource::ArrayIndexIter aidx(rItr.getArrayIndexIter()); !aidx.atEnd(); ++aidx)
								if ((int)*aidx < arr.size()) arr[*aidx] = rsrcVal;
						}
					}
				}
			}
			if (!wasUsed) {	// Nobody registered for token, issue error.
				if (!hasRsrc && !_itaCxt.isEmptyUserDef()) { // User gave a valid resource, but it is empty for current setup.
				} // This is not an error, simply return the default zero value, IE: an empty array.
				else
					COSMOS_THROW(Cosmos::RuntimeError, 
								 (_itaCxt.getCapContext().getAreaName()+".getXarray("+
								  _parent.getTokenName()+"): Non-resourced token"),
								 ("Resource:"+_itaCxt.getHWContext().getLocalResource().getName()));
			}
			_itaCxt.getHWContext().updateGlobalDelay(); // Push delay to threadContext.
		}

		// setX method
		void setX(T val, bool vflg, CBSSet cbSSet) {
			bool hasRsrc(false);
			int wasUsed(false);
			for(Core::InstrTypeRsrcIter tItr(_itaCxt.getResource()); !tItr.atEnd(); ++tItr) {
				COSMOS_ABORT_CHECK("Core::Ita","");
				Core::HWContext::ResourcePusher push(_itaCxt.getHWContext(), *tItr);
				hasRsrc = true; // Getting into loop indicates a rsrc is in the list.

				int idx(tItr.getInstrTypeInfo().getTypeId());
				Core::TesterBus::ItaCallBack *cb(_parent.getCBs()[idx]);
				if (cb) {
					wasUsed = true;
					(cb->*cbSSet)(val, _itaCxt, vflg);
				}
			}
			if (!wasUsed) {	// Nobody registered for token, issue error.
				if (!hasRsrc && !_itaCxt.isEmptyUserDef()) { // User gave a valid resource, but it is empty for current setup.
				} // This is not an error, simply return the default zero value, IE: an empty array.
				else
					COSMOS_THROW(Cosmos::RuntimeError, 
								 (_itaCxt.getCapContext().getAreaName()+(vflg?".validate":".set")+"X("+
								  _parent.getTokenName()+"): Non-resourced token"),
								 ("Resource:"+_itaCxt.getHWContext().getLocalResource().getName()));
			}
			_itaCxt.getHWContext().updateGlobalDelay(); // Push delay to threadContext.
		}

		// setXarray method
		void setXarray(ARRAY &arr, int ofs, int len, bool vflg, CBASet cbASet, CBSSet cbSSet) {
			bool hasRsrc(false);
			int wasUsed(false);

			enum { OpenMode=0, ArrayMode=1, RsrcMode=2 } mode(OpenMode);
			for(Core::InstrTypeRsrcIter tItr(_itaCxt.getResource()); !tItr.atEnd(); ++tItr) {
				COSMOS_ABORT_CHECK("Core::Ita","");
				Core::HWContext::ResourcePusher push(_itaCxt.getHWContext(), *tItr);
				hasRsrc = true; // Getting into loop indicates a rsrc is in the list.

				int idx(tItr.getInstrTypeInfo().getTypeId());
				Core::TesterBus::ItaCallBack *cb(_parent.getCBs()[idx]);
				if (cb) {
					wasUsed = true;
					if (cb->isMultiValue()) {
						if (mode == RsrcMode) 
							COSMOS_THROW(Cosmos::RuntimeError, 
										 (_itaCxt.getCapContext().getAreaName()+".setXarray("
										  +_parent.getTokenName()+"): Mixed access mode detected"),
										 ("PerRsrc and ArrayData usage detected for Resource:"
										  +_itaCxt.getHWContext().getLocalResource().getName()));
						mode = ArrayMode;
						(cb->*cbASet)(arr, ofs, len, _itaCxt, vflg);
					}
					else { // Expand to per-resource array data.  Doing here to support auto type conversion.
						if (mode == ArrayMode) 
							COSMOS_THROW(Cosmos::RuntimeError, 
										 (_itaCxt.getCapContext().getAreaName()+".setXarray("
										  +_parent.getTokenName()+"): Mixed access mode detected"),
										 ("PerRsrc and ArrayData usage detected for Resource:"
										  +_itaCxt.getHWContext().getLocalResource().getName()));
						mode = RsrcMode;
						for(Core::RsrcItemIter ritr(_itaCxt.getResource()); !ritr.atEnd(); ++ritr) {
							Core::HWContext::ResourcePusher push(_itaCxt.getHWContext(), *ritr);
							int idx(*ritr.getArrayIndexIter());
							if (idx >= arr.size()) idx = 0;	// Copy first value to all remaining rsrcs.
							(cb->*cbSSet)(arr[idx], _itaCxt, vflg);
						}
					}
				}
			}
			if (!wasUsed) {	// Nobody registered for token, issue error.
				if (!hasRsrc && !_itaCxt.isEmptyUserDef()) { // User gave a valid resource, but it is empty for current setup.
				} // This is not an error, simply return the default zero value, IE: an empty array.
				else
					COSMOS_THROW(Cosmos::RuntimeError, 
								 (_itaCxt.getCapContext().getAreaName()+(vflg?".validate":".set")+"Xarray("+
								  _parent.getTokenName()+"): Non-resourced token"),
								 ("Resource:"+_itaCxt.getHWContext().getLocalResource().getName()));
			}
			_itaCxt.getHWContext().updateGlobalDelay(); // Push delay to threadContext.
		}
	};
}

//==========================================================================================
//-------------------------------------------------------------------------------------------
// Int
void CapItaWorker::getI(int &val, Cosmos::CapContext &cxt)
{
	ExecHelper<int&, int> helper(*this, cxt);
	helper.getX(val, &TesterBus::ItaCallBack::getI);
}

void CapItaWorker::setI(int val, Cosmos::CapContext &cxt)
{
	ExecHelper<int> helper(*this, cxt);
	helper.setX(val, 0, &TesterBus::ItaCallBack::setI);
}

void CapItaWorker::validateI(int val, Cosmos::CapContext &cxt)
{
	ExecHelper<int> helper(*this, cxt);
	helper.setX(val, 1, &TesterBus::ItaCallBack::setI);
}

void CapItaWorker::getIarray(Cosmos::ArrayOfInt &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<int&, int> helper(*this, cxt);
	helper.getXarray(arr, ofs, len, &TesterBus::ItaCallBack::getIarray, &TesterBus::ItaCallBack::getI);
}

void CapItaWorker::setIarray(const Cosmos::ConstArrayOfInt &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<int, int, const Cosmos::ConstArrayOfInt> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 0, &TesterBus::ItaCallBack::setIarray, &TesterBus::ItaCallBack::setI);
}

void CapItaWorker::validateIarray(const Cosmos::ConstArrayOfInt &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<int, int, const Cosmos::ConstArrayOfInt> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 1, &TesterBus::ItaCallBack::setIarray, &TesterBus::ItaCallBack::setI);
}

//------------------------------------------------------------------------------------------
// LongLong
void CapItaWorker::getLL(Cosmos::long64 &val, Cosmos::CapContext &cxt)
{
	ExecHelper<Cosmos::long64&, Cosmos::long64> helper(*this, cxt);
	helper.getX(val, &TesterBus::ItaCallBack::getLL);
}

void CapItaWorker::setLL(Cosmos::long64 val, Cosmos::CapContext &cxt)
{
	ExecHelper<Cosmos::long64> helper(*this, cxt);
	helper.setX(val, 0, &TesterBus::ItaCallBack::setLL);
}

void CapItaWorker::validateLL(Cosmos::long64 val, Cosmos::CapContext &cxt)
{
	ExecHelper<Cosmos::long64> helper(*this, cxt);
	helper.setX(val, 1, &TesterBus::ItaCallBack::setLL);
}

void CapItaWorker::getLLarray(Cosmos::ArrayOfLongLong &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<Cosmos::long64&, Cosmos::long64> helper(*this, cxt);
	helper.getXarray(arr, ofs, len, &TesterBus::ItaCallBack::getLLarray, &TesterBus::ItaCallBack::getLL);
}

void CapItaWorker::setLLarray(const Cosmos::ConstArrayOfLongLong &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<Cosmos::long64, Cosmos::long64, const Cosmos::ConstArrayOfLongLong> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 0, &TesterBus::ItaCallBack::setLLarray, &TesterBus::ItaCallBack::setLL);
}

void CapItaWorker::validateLLarray(const Cosmos::ConstArrayOfLongLong &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<Cosmos::long64, Cosmos::long64, const Cosmos::ConstArrayOfLongLong> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 1, &TesterBus::ItaCallBack::setLLarray, &TesterBus::ItaCallBack::setLL);
}

//------------------------------------------------------------------------------------------
// Double
void CapItaWorker::getD(double &val, Cosmos::CapContext &cxt)
{
	ExecHelper<double&, double> helper(*this, cxt);
	helper.getX(val, &TesterBus::ItaCallBack::getD);
}

void CapItaWorker::setD(double val, Cosmos::CapContext &cxt)
{
	ExecHelper<double> helper(*this, cxt);
	helper.setX(val, 0, &TesterBus::ItaCallBack::setD);
}

void CapItaWorker::validateD(double val, Cosmos::CapContext &cxt)
{
	ExecHelper<double> helper(*this, cxt);
	helper.setX(val, 1, &TesterBus::ItaCallBack::setD);
}

void CapItaWorker::getDarray(Cosmos::ArrayOfDouble &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<double&, double> helper(*this, cxt);
	helper.getXarray(arr, ofs, len, &TesterBus::ItaCallBack::getDarray, &TesterBus::ItaCallBack::getD);
}

void CapItaWorker::setDarray(const Cosmos::ConstArrayOfDouble &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<double, double, const Cosmos::ConstArrayOfDouble> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 0, &TesterBus::ItaCallBack::setDarray, &TesterBus::ItaCallBack::setD);
}

void CapItaWorker::validateDarray(const Cosmos::ConstArrayOfDouble &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<double, double, const Cosmos::ConstArrayOfDouble> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 1, &TesterBus::ItaCallBack::setDarray, &TesterBus::ItaCallBack::setD);
}

//------------------------------------------------------------------------------------------
// Bool
void CapItaWorker::getB(bool &val, Cosmos::CapContext &cxt)
{
	ExecHelper<bool&, bool> helper(*this, cxt);
	helper.getX(val, &TesterBus::ItaCallBack::getB);
}

void CapItaWorker::setB(bool val, Cosmos::CapContext &cxt)
{
	ExecHelper<bool> helper(*this, cxt);
	helper.setX(val, 0, &TesterBus::ItaCallBack::setB);
}

void CapItaWorker::validateB(bool val, Cosmos::CapContext &cxt)
{
	ExecHelper<bool> helper(*this, cxt);
	helper.setX(val, 1, &TesterBus::ItaCallBack::setB);
}

void CapItaWorker::getBarray(Cosmos::ArrayOfBool &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<bool&, bool> helper(*this, cxt);
	helper.getXarray(arr, ofs, len, &TesterBus::ItaCallBack::getBarray, &TesterBus::ItaCallBack::getB);
}

void CapItaWorker::setBarray(const Cosmos::ConstArrayOfBool &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<bool, bool, const Cosmos::ConstArrayOfBool> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 0, &TesterBus::ItaCallBack::setBarray, &TesterBus::ItaCallBack::setB);
}

void CapItaWorker::validateBarray(const Cosmos::ConstArrayOfBool &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<bool, bool, const Cosmos::ConstArrayOfBool> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 1, &TesterBus::ItaCallBack::setBarray, &TesterBus::ItaCallBack::setB);
}

//------------------------------------------------------------------------------------------
// Octet (unsigned char)
void CapItaWorker::getO(unsigned char &val, Cosmos::CapContext &cxt)
{
	ExecHelper<unsigned char&, unsigned char> helper(*this, cxt);
	helper.getX(val, &TesterBus::ItaCallBack::getO);
}

void CapItaWorker::setO(unsigned char val, Cosmos::CapContext &cxt)
{
	ExecHelper<unsigned char> helper(*this, cxt);
	helper.setX(val, 0, &TesterBus::ItaCallBack::setO);
}

void CapItaWorker::validateO(unsigned char val, Cosmos::CapContext &cxt)
{
	ExecHelper<unsigned char> helper(*this, cxt);
	helper.setX(val, 1, &TesterBus::ItaCallBack::setO);
}

void CapItaWorker::getOarray(Cosmos::ArrayOfOctet &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<unsigned char&, unsigned char> helper(*this, cxt);
	helper.getXarray(arr, ofs, len, &TesterBus::ItaCallBack::getOarray, &TesterBus::ItaCallBack::getO);
}

void CapItaWorker::setOarray(const Cosmos::ConstArrayOfOctet &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<unsigned char, unsigned char, const Cosmos::ConstArrayOfOctet> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 0, &TesterBus::ItaCallBack::setOarray, &TesterBus::ItaCallBack::setO);
}

void CapItaWorker::validateOarray(const Cosmos::ConstArrayOfOctet &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<unsigned char, unsigned char, const Cosmos::ConstArrayOfOctet> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 1, &TesterBus::ItaCallBack::setOarray, &TesterBus::ItaCallBack::setO);
}

//------------------------------------------------------------------------------------------
// String
void CapItaWorker::getS(std::string &val, Cosmos::CapContext &cxt)
{
	ExecHelper<std::string&, std::string> helper(*this, cxt);
	helper.getX(val, &TesterBus::ItaCallBack::getS);
}

void CapItaWorker::setS(const std::string &val, Cosmos::CapContext &cxt)
{
	ExecHelper<const std::string&, const std::string> helper(*this, cxt);
	helper.setX(val, 0, &TesterBus::ItaCallBack::setS);
}

void CapItaWorker::validateS(const std::string &val, Cosmos::CapContext &cxt)
{
	ExecHelper<const std::string&, const std::string> helper(*this, cxt);
	helper.setX(val, 1, &TesterBus::ItaCallBack::setS);
}

void CapItaWorker::getSarray(Cosmos::ArrayOfString &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<std::string&, std::string> helper(*this, cxt);
	helper.getXarray(arr, ofs, len, &TesterBus::ItaCallBack::getSarray, &TesterBus::ItaCallBack::getS);
}

void CapItaWorker::setSarray(const Cosmos::ConstArrayOfString &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<const std::string&, std::string, const Cosmos::ConstArrayOfString> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 0, &TesterBus::ItaCallBack::setSarray, &TesterBus::ItaCallBack::setS);
}

void CapItaWorker::validateSarray(const Cosmos::ConstArrayOfString &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<const std::string&, std::string, const Cosmos::ConstArrayOfString> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 1, &TesterBus::ItaCallBack::setSarray, &TesterBus::ItaCallBack::setS);
}

//------------------------------------------------------------------------------------------
// BitArray
void CapItaWorker::getBA(Cosmos::BitArray &val, Cosmos::CapContext &cxt)
{
	ExecHelper<Cosmos::BitArray&, Cosmos::BitArray> helper(*this, cxt);
	helper.getX(val, &TesterBus::ItaCallBack::getBA);
}

void CapItaWorker::setBA(const Cosmos::ConstBitArray &val, Cosmos::CapContext &cxt)
{
	ExecHelper<const Cosmos::ConstBitArray&, const Cosmos::ConstBitArray> helper(*this, cxt);
	helper.setX(val, 0, &TesterBus::ItaCallBack::setBA);
}

void CapItaWorker::validateBA(const Cosmos::ConstBitArray &val, Cosmos::CapContext &cxt)
{
	ExecHelper<const Cosmos::ConstBitArray&, const Cosmos::ConstBitArray> helper(*this, cxt);
	helper.setX(val, 1, &TesterBus::ItaCallBack::setBA);
}

void CapItaWorker::getBAarray(Cosmos::ArrayOfBitArray &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<Cosmos::BitArray&, Cosmos::BitArray> helper(*this, cxt);
	helper.getXarray(arr, ofs, len, &TesterBus::ItaCallBack::getBAarray, &TesterBus::ItaCallBack::getBA);
}

void CapItaWorker::setBAarray(const Cosmos::ConstArrayOfBitArray &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<const Cosmos::ConstBitArray&, Cosmos::ConstBitArray, const Cosmos::ConstArrayOfBitArray> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 0, &TesterBus::ItaCallBack::setBAarray, &TesterBus::ItaCallBack::setBA);
}

void CapItaWorker::validateBAarray(const Cosmos::ConstArrayOfBitArray &arr, int ofs, int len, Cosmos::CapContext &cxt)
{
	ExecHelper<const Cosmos::ConstBitArray&, Cosmos::ConstBitArray, const Cosmos::ConstArrayOfBitArray> helper(*this, cxt);
	helper.setXarray(arr, ofs, len, 1, &TesterBus::ItaCallBack::setBAarray, &TesterBus::ItaCallBack::setBA);
}

//-------------------------------------------------------------------------------------------
