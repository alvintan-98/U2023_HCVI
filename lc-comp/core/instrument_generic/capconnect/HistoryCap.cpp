/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "HistoryCap.h" // Assure can compile standalone.
#include "testerbus/capconnect/TesterBusCap.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>

using namespace LTXC;
using Core::InstrGeneric::Cap::InstrHistoryCap;
using Core::InstrGeneric::Cap::HistoryRecordCap;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _iHistCapPath ("InstrGeneric.History");
	const Cosmos::Token _iHRecCapPath ("InstrGeneric.History.Record");

	Cosmos::CapImpl::DriverDesc _iHistDescription("\
InstrGeneric::History:  Provides access to the InstrumentHistory space.");
	Cosmos::CapImpl::DriverDesc _iHRecDescription("\
InstrGeneric::History::Record:  Provides access to the InstrumentHistory record.");

	Cosmos::CapImpl::CallbackToken tCapcty ("Capacity","History eeprom storage capacity");
	Cosmos::CapImpl::CallbackToken tSpace  ("Space",   "Remaining space in eeprom for records");
	Cosmos::CapImpl::CallbackToken tPath   ("Path",    "Path to our parent instrument");
	Cosmos::CapImpl::CallbackToken tId     ("Id",      "Record id");
	Cosmos::CapImpl::CallbackToken tType   ("Type",    "Record type, empty select = all");
	Cosmos::CapImpl::CallbackToken tDate   ("Date",    "Record date");
	Cosmos::CapImpl::CallbackToken tMsg    ("Message", "Record message value");
	Cosmos::CapImpl::CallbackToken tFull   ("RawRec",  "Full/Formated Record info");
	Cosmos::CapImpl::CallbackToken tNumRecs("NumRecords","Number of HistoryRecords (all/type)");
	Cosmos::CapImpl::CallbackToken tFRId   ("FirstId",   "First HistoryRecord Id (all/type)");
	Cosmos::CapImpl::CallbackToken tLRId   ("LastId",    "Last  HistoryRecord Id (all/type)");
	Cosmos::CapImpl::CallbackToken tAddRec ("AddRecord", "Add new record message of selected type");
	Cosmos::CapImpl::CallbackToken tGetRec ("Record",    "Get selected recordId");
	Cosmos::CapImpl::CallbackToken tLastRec("LastRecord","Get lastRecord (all/type)");
	Cosmos::CapImpl::CallbackToken tClrIds ("EraseIds",  "Erase RecordIds");

	// Instanciate (register) our factories.
	InstrHistoryCap::Factory  _iHistFactory;
	HistoryRecordCap::Factory _iHRecFactory;
}

//-----------------------------------------------------------------------------
InstrHistoryCap::Factory::Factory(): CapFactory(_iHistCapPath.str())
{
	if (this != &_iHistFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrGeneric::CapFactory(InstrHistory) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverSCallback<InstrHistoryCap,InstrHistoryCap::Factory>(tPath,  this, 0, &InstrHistoryCap::getPath));
	add(new Cosmos::CapDriverICallback<InstrHistoryCap,InstrHistoryCap::Factory>(tCapcty,this, 0, &InstrHistoryCap::getStrSpace));
	add(new Cosmos::CapDriverICallback<InstrHistoryCap,InstrHistoryCap::Factory>(tSpace, this, 0, &InstrHistoryCap::getRemSpace));
	add(new Cosmos::CapDriverSCallback<InstrHistoryCap,InstrHistoryCap::Factory>(tType, this, &InstrHistoryCap::selectType,0,
																		0,&InstrHistoryCap::getTypes));
	add(new Cosmos::CapDriverICallback<InstrHistoryCap,InstrHistoryCap::Factory>(tId , this, &InstrHistoryCap::selectId,0,
																		0,&InstrHistoryCap::getIds));
	add(new Cosmos::CapDriverICallback<InstrHistoryCap,InstrHistoryCap::Factory>(tNumRecs, this, 0, &InstrHistoryCap::getNumRecs));
	add(new Cosmos::CapDriverICallback<InstrHistoryCap,InstrHistoryCap::Factory>(tFRId,this, 0,&InstrHistoryCap::getFirstId));
	add(new Cosmos::CapDriverICallback<InstrHistoryCap,InstrHistoryCap::Factory>(tLRId,this, 0,&InstrHistoryCap::getLastId));
	add(new Cosmos::CapDriverSCallback<InstrHistoryCap,InstrHistoryCap::Factory>(tFull,this, 0,&InstrHistoryCap::getRec,
																		0,&InstrHistoryCap::getRecs));
	add(new Cosmos::CapDriverSCallback<InstrHistoryCap,InstrHistoryCap::Factory>(tAddRec, this, &InstrHistoryCap::addRecord,0));
	add(new Cosmos::CapDriverAreaCallback<InstrHistoryCap,InstrHistoryCap::Factory>(tGetRec, this, 0,&InstrHistoryCap::getRecord));
	add(new Cosmos::CapDriverAreaCallback<InstrHistoryCap,InstrHistoryCap::Factory>(tLastRec,this, 0,&InstrHistoryCap::getLast));
	add(new Cosmos::CapDriverICallback<InstrHistoryCap,InstrHistoryCap::Factory>(tClrIds, this, 0,0,&InstrHistoryCap::clearIds));
}

InstrHistoryCap::Factory::~Factory()
{
}

void InstrHistoryCap::Factory::doInit(Cosmos::CapContext&)
{
}

void InstrHistoryCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &InstrHistoryCap::Factory::getDescription() const 
{
	return _iHistDescription;
}

InstrHistoryCap *InstrHistoryCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	InstrHistoryCap *dvr(static_cast<InstrHistoryCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" InstrumentHistory not available"), 
					  "Area must be obtained from an Instrument object");
}

const Cosmos::CapRoute::Node *InstrHistoryCap::Factory::stuff(Cosmos::CapContext &cxt, Core::InstrumentHistory &iHist)
{
	cxt.setDriver(&_iHistFactory, new InstrHistoryCap(iHist));
	return _iHistFactory.getRouteNode(_iHistCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
InstrHistoryCap::InstrHistoryCap(Core::InstrumentHistory &iHist):
	CapDriver(_iHistFactory), _iHist(iHist)
{
}

InstrHistoryCap::~InstrHistoryCap()
{
}

//-----------------------------------------------------------------------------
void InstrHistoryCap::getPath(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	val = TesterBusCap::getHWC(cxt).getResource().getName();
}

void InstrHistoryCap::getStrSpace(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	unsigned int ssize;
	_iHist.remainingSpace(TesterBusCap::getHWC(cxt), &ssize);
	val = ssize;
}

void InstrHistoryCap::getRemSpace(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	val = _iHist.remainingSpace(TesterBusCap::getHWC(cxt));
}

void InstrHistoryCap::selectId(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	_selectId = val;
}

void InstrHistoryCap::selectType(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_selectType = val;
}

void InstrHistoryCap::getTypes(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	const InstrumentHistory::TypeMap &tmap(_iHist.getTypeMap(TesterBusCap::getHWC(cxt)));
	arr.resize(tmap.size());
	int i(0);
	for(InstrumentHistory::TypeMap::const_iterator itr(tmap.begin()), eitr(tmap.end()); 
		itr != eitr; ++itr, ++i)
		arr[i] = itr->first.get().str();
}

void InstrHistoryCap::getIds(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext &cxt)
{
	if (_selectType.empty()) { // Get all record IDs.
		const InstrumentHistory::HistoryList &hlist(_iHist.getHistory(TesterBusCap::getHWC(cxt)));
		if (hlist.empty()) arr.clear();
		else {
			arr.resize(hlist.size());
			for(unsigned int i(0); i < hlist.size(); ++i)
				arr[i] = hlist[i]->getId();
		}
	}
	else {						// Get IDs of type.
		const InstrumentHistory::TypeMap &tmap(_iHist.getTypeMap(TesterBusCap::getHWC(cxt)));
		InstrumentHistory::TypeMap::const_iterator itr(tmap.find(Cosmos::KeyToken::SearchIndex(_selectType.c_str())));
		if (itr == tmap.end()) arr.clear();
		else {
			arr.resize(itr->second.size());
			for(unsigned int i(0); i < itr->second.size(); ++i)
				arr[i] = itr->second[i]->getId();
		}
	}
}

void InstrHistoryCap::getRecs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	if (_selectType.empty()) { // Get all records
		const InstrumentHistory::HistoryList &hlist(_iHist.getHistory(TesterBusCap::getHWC(cxt)));
		if (hlist.empty()) arr.clear();
		else {
			arr.resize(hlist.size());
			for(unsigned int i(0); i < hlist.size(); ++i)
				arr[i] = hlist[i]->getRaw();
		}
	}
	else {						// Get records of type.
		const InstrumentHistory::TypeMap &tmap(_iHist.getTypeMap(TesterBusCap::getHWC(cxt)));
		InstrumentHistory::TypeMap::const_iterator itr(tmap.find(Cosmos::KeyToken::SearchIndex(_selectType.c_str())));
		if (itr == tmap.end()) arr.clear();
		else {
			arr.resize(itr->second.size());
			for(unsigned int i(0); i < itr->second.size(); ++i)
				arr[i] = itr->second[i]->getRaw();
		}
	}
}

void InstrHistoryCap::getRec(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt) 
{
	const InstrumentHistory::HistoryRecord *rec(_iHist.findRecord(TesterBusCap::getHWC(cxt), _selectId));
	if (!rec) {
		std::stringstream detail;
		detail <<"ID = "<<_selectId;
		COSMOS_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" InstrumentHistory record not found"), detail.str());
	}
	val = rec->getRaw();
}

void InstrHistoryCap::getNumRecs (const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	if (_selectType.empty()) { // Get all record IDs.
		const InstrumentHistory::HistoryList &hlist(_iHist.getHistory(TesterBusCap::getHWC(cxt)));
		val = hlist.empty() ? 0 : hlist.size();
	}
	else {						// Get IDs of type.
		const InstrumentHistory::TypeMap &tmap(_iHist.getTypeMap(TesterBusCap::getHWC(cxt)));
		InstrumentHistory::TypeMap::const_iterator itr(tmap.find(Cosmos::KeyToken::SearchIndex(_selectType.c_str())));
		val = (itr == tmap.end()) ? 0 : itr->second.size();
	}
}

void InstrHistoryCap::getFirstId(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	if (_selectType.empty()) { // Get first overall ID.
		const InstrumentHistory::HistoryList &hlist(_iHist.getHistory(TesterBusCap::getHWC(cxt)));
		val = (hlist.empty()) ? 0 : hlist[0]->getId();
	}
	else {						// Get First ID of type.
		const InstrumentHistory::TypeMap &tmap(_iHist.getTypeMap(TesterBusCap::getHWC(cxt)));
		InstrumentHistory::TypeMap::const_iterator itr(tmap.find(Cosmos::KeyToken::SearchIndex(_selectType.c_str())));
		val = (itr == tmap.end()) ? 0 : itr->second[0]->getId();
	}
}

void InstrHistoryCap::getLastId(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	if (_selectType.empty())	// Get last (most recent) overall ID.
		val = _iHist.getLastRecordId(TesterBusCap::getHWC(cxt));
	else {						// Get last ID of type.
		const InstrumentHistory::TypeMap &tmap(_iHist.getTypeMap(TesterBusCap::getHWC(cxt)));
		InstrumentHistory::TypeMap::const_iterator itr(tmap.find(Cosmos::KeyToken::SearchIndex(_selectType.c_str())));
		val = (itr == tmap.end()) ? 0 : itr->second.back()->getId();
	}
}

const Cosmos::CapRoute::Node *InstrHistoryCap::getRecord(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt) 
{
	const InstrumentHistory::HistoryRecord *rec(_iHist.findRecord(TesterBusCap::getHWC(cxt), _selectId));
	if (rec) return HistoryRecordCap::Factory::stuff(val, *rec);

	std::stringstream detail;
	detail <<"ID = "<<_selectId;
	COSMOS_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" InstrumentHistory record not found"), detail.str());
}

const Cosmos::CapRoute::Node *InstrHistoryCap::getLast(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt) 
{
	HWContext &hwc(TesterBusCap::getHWC(cxt));
	if (_selectType.empty()) {	// Get last (most recent) overall ID.
		const InstrumentHistory::HistoryList &hlist(_iHist.getHistory(hwc));
		if (!hlist.empty()) return HistoryRecordCap::Factory::stuff(val, *hlist.back());
	}
	else {						// Get last ID of type.
		const InstrumentHistory::TypeMap &tmap(_iHist.getTypeMap(TesterBusCap::getHWC(cxt)));
		InstrumentHistory::TypeMap::const_iterator itr(tmap.find(Cosmos::KeyToken::SearchIndex(_selectType.c_str())));
		if (itr != tmap.end()) return HistoryRecordCap::Factory::stuff(val, *itr->second.back());
	}
	return HistoryRecordCap::Factory::stuff(val, InstrumentHistory::HistoryRecord::getNullRecord());
}

void InstrHistoryCap::addRecord (const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool vflg)
{
	if (_selectType.empty() || val.empty()) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (cxt.getAreaName()+" add illegal record"),
					 ("Empty field not allowed: Type "+_selectType+", Msg="+val));

	if (!vflg) _iHist.addRecord(TesterBusCap::getHWC(cxt),
								InstrumentHistory::HistoryRecord(_selectType.c_str(), val));
}

void InstrHistoryCap::clearIds(const Cosmos::Token&, const Cosmos::ConstArrayOfInt &ids, 
							   int,int, Cosmos::CapContext &cxt, bool vflg)
{
	if (!vflg) _iHist.clearHistoryRecords(TesterBusCap::getHWC(cxt), ids);
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
HistoryRecordCap::Factory::Factory(): CapFactory(_iHRecCapPath.str())
{
	if (this != &_iHRecFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrGeneric::CapFactory(HistoryRecord) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverICallback<HistoryRecordCap,HistoryRecordCap::Factory>(tId,   this,0,&HistoryRecordCap::getId));
	add(new Cosmos::CapDriverSCallback<HistoryRecordCap,HistoryRecordCap::Factory>(tDate, this,0,&HistoryRecordCap::getDate));
	add(new Cosmos::CapDriverSCallback<HistoryRecordCap,HistoryRecordCap::Factory>(tType, this,0,&HistoryRecordCap::getType));
	add(new Cosmos::CapDriverSCallback<HistoryRecordCap,HistoryRecordCap::Factory>(tMsg,  this,0,&HistoryRecordCap::getMsg));
	add(new Cosmos::CapDriverSCallback<HistoryRecordCap,HistoryRecordCap::Factory>(tFull, this,0,&HistoryRecordCap::getRaw));
}

HistoryRecordCap::Factory::~Factory()
{
}

void HistoryRecordCap::Factory::doInit(Cosmos::CapContext&)
{
}

void HistoryRecordCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &HistoryRecordCap::Factory::getDescription() const 
{
	return _iHRecDescription;
}

HistoryRecordCap *HistoryRecordCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	HistoryRecordCap *dvr(static_cast<HistoryRecordCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" HistoryRecord not available"), 
					  "Area must be obtained from an InstrumentHistory object");
}

const Cosmos::CapRoute::Node *HistoryRecordCap::Factory::stuff(Cosmos::CapContext &cxt, const Core::InstrumentHistory::HistoryRecord &hr)
{
	cxt.setDriver(&_iHRecFactory, new HistoryRecordCap(hr));
	return _iHRecFactory.getRouteNode(_iHRecCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
HistoryRecordCap::HistoryRecordCap(const Core::InstrumentHistory::HistoryRecord &hRec):
	CapDriver(_iHRecFactory), _hRec(hRec)
{
}

HistoryRecordCap::~HistoryRecordCap()
{
}

//-----------------------------------------------------------------------------
void HistoryRecordCap::getId(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	val = _hRec.getId();
}

//-----------------------------------------------------------------------------
void HistoryRecordCap::getDate(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	val = _hRec.getDate();
}

void HistoryRecordCap::getType(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	val = _hRec.getType().getName();
}

void HistoryRecordCap::getMsg(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	val = _hRec.getMessage();
}

void HistoryRecordCap::getRaw(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	val = _hRec.getRaw();
}

//--------------------------------------------------------------------------------------------
