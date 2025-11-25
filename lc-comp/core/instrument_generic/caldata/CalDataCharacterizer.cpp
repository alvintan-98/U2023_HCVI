/*************************************************************************\
* (c) Copyright 2013-2025, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//#define CHARACTERIZER_DEBUG

#include "CalDataCharacterizer.h" // First include to assure can compile standalone
#include "cap/area/CapArea.h"
#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include "corelib/caldata/CalFile.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include <unordered_map>
#include <boost/functional/hash.hpp>

using namespace LTXC;
using Core::InstrCal;

namespace {
	class NullProgrammer : public InstrCal::HwProgrammer {
	public:
		NullProgrammer(): HwProgrammer("InstrCal::NullProgrammer") {}
		~NullProgrammer() {}
		void writeDefaultsToHw(Core::HWContext&) {}
		void writeDataToHw(Core::HWContext&, Core::CalData::Element const &element) {}
		Core::InstrCal::CheckStatus displayHwCal(std::ostream&, bool checkFlags, Core::HWContext&, Core::CalData::Element const &element) {return Core::InstrCal::NullCheck;}
	private:
		NullProgrammer(const NullProgrammer&);
		NullProgrammer &operator=(const NullProgrammer&);
	};

	NullProgrammer _nullProgrammer;
	const Cosmos::KeyNameToken &_tFmt (Cosmos::KeyNameToken::get("Format", true));
	const Cosmos::KeyNameToken &_tReg (Cosmos::KeyNameToken::get("Reg", true));
	const Cosmos::KeyNameToken &_tSNum(Cosmos::KeyNameToken::get("SN", true));
	const Cosmos::KeyNameToken &_tSlot(Cosmos::KeyNameToken::get("Slot", true));
	const Cosmos::KeyNameToken &_tFact(Cosmos::KeyNameToken::get("Factory", true));
	const Core::CalData::Attribute _nullFormatAttr  (_tFmt, "");
	const InstrCal::Characterizer::List _nullCharList; // default empty list.

	const Core::CalData::Attribute _atFacCal(_tFact, "Cal");

	const Cosmos::PooledString _calModeRdCal ("READONLY_CAL");
	const Cosmos::PooledString _calModeFldCal("FIELD_CAL");
	const Cosmos::PooledString _calModeFacCal("FACTORY_CAL");
	const Cosmos::PooledString _calModeBoth  ("FACTORY_CAL+FIELD_CAL");
	const Cosmos::PooledString _calUnkwn("**UnknownCalMode**");

	Cosmos::Mutex _tblMu;
	typedef std::map<int, InstrCal*> SystemCalTables;
	SystemCalTables &systemCalTables() {
		static SystemCalTables *calTables = new SystemCalTables();
		return *calTables;
	}
	
	Cosmos::Mutex _tblMuFcal;
	// [(context,slot)]
	typedef std::pair<std::string, int> ContextSlotPair;
	// [(context,slot)] = InstrCal*
	typedef std::unordered_map<ContextSlotPair, InstrCal*, boost::hash<ContextSlotPair>> FocusCalTables;
	FocusCalTables &focusCalTables() {
		static FocusCalTables *focusCalTables = new FocusCalTables();
		return *focusCalTables;
	}
}

//------------------------------------------------------------------------------
const Cosmos::KeyNameToken &InstrCal::getFormatAttrName()    { return _tFmt; }
const Cosmos::KeyNameToken &InstrCal::getRegAttrName()       { return _tReg; }
const Cosmos::KeyNameToken &InstrCal::getSerialNumAttrName() { return _tSNum; }
const Cosmos::KeyNameToken &InstrCal::getSlotAttrName()      { return _tSlot; }
const Core::CalData::Attribute &InstrCal::nullFormatAttr()    { return _nullFormatAttr; }
InstrCal::HwProgrammer         &InstrCal::nullProgrammer()    { return _nullProgrammer; }

const Cosmos::PooledString &InstrCal::getCalModeName(int mode) {
	switch(mode) {
	case READONLY_CAL:            return _calModeRdCal;
	case FIELD_CAL:               return _calModeFldCal; 
	case FACTORY_CAL:             return _calModeFacCal;
	case (FIELD_CAL|FACTORY_CAL): return _calModeBoth;
	default: return _calUnkwn;
	}
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
InstrCal::Characterizer::Characterizer(Characterizer::List &pList, const Cosmos::Token &name, 
									   CalData::Element::ElemType nodeType, 
									   const Cosmos::PooledString &tblIdxNames) :
	_parent(0), _nodeType(nodeType), _nodeName(name.str().c_str()), 
	_tableIndexNames(tblIdxNames)
{
	if (_nodeName.empty())
		COSMOS_THROW(Cosmos::RuntimeError, "InstrCal::Characterizer constructor error",
					 ("Node name cannot be empty: "+getInstrInfo().getName()));

	pList.push_back(this);
}

InstrCal::Characterizer::~Characterizer() 
{
}

const InstrCal::Characterizer::List &InstrCal::Characterizer::getChildren() const
{
	return _nullCharList; // Default is an empty list.
}

void InstrCal::Characterizer::finalizeConstruction(Characterizer &par)
{
	if ((_parent != 0) || (&par == this)) {
		std::stringstream detail;
		if (_parent != 0)
			detail<<"Parent already set:"<<getNodeName()<<", parent="<<par.getNodeName();
		else
			detail<<"Cannot set parent to self:"<<getNodeName();
		COSMOS_THROW(Cosmos::RuntimeError, "InstrCal::Characterizer constructor error", detail.str());
	}
	_parent = &par;

	std::string fullPath; // Verify ourself and build our path in the tree.
	verifyConstruction(*this, fullPath);
	_nodePath = Cosmos::PooledString(fullPath.c_str());
}

void InstrCal::Characterizer::verifyConstruction(const Characterizer &node, std::string &fullPath)
{
	if (!_parent) 
		COSMOS_THROW(Cosmos::RuntimeError, "InstrCal::Characterizer verify error", "Parent not set");

	_parent->verifyConstruction(node, fullPath); // Pass up call stack
	if (!fullPath.empty()) fullPath += ".";
	fullPath += _nodeName.cString();
}

const InstrCal::Characterizer &InstrCal::Characterizer::getParent() const
{
	if (_parent != 0) return *_parent;
	COSMOS_THROW(Cosmos::RuntimeError, "InstrCal::Characterizer(const) constructor error", "Parent not set");
}

const Core::CalData::Element &InstrCal::Characterizer::getElement() const 
{ 
	if (_element.valid()) return *_element.get(); 
	COSMOS_THROW(Cosmos::RuntimeError, "InstrCal::Characterizer(const) element not defined", 
				 (getInstrInfo().getName()+":Node="+_nodeName.cString()));
}

Core::CalData::Element &InstrCal::Characterizer::accessElement() const
{ 
	if (!_element.valid()) 
		COSMOS_THROW(Cosmos::RuntimeError, "InstrCal::Characterizer element not defined", 
					 (getInstrInfo().getName()+":Node="+_nodeName.cString()));

	int calMode(getInstrCal().getCalMode());
	if (isFactoryCal() ? !(calMode & FACTORY_CAL) : !(calMode & (FACTORY_CAL | FIELD_CAL))) {
		std::stringstream detail;
		if (isFactoryCal()) detail<<"FactoryCal element can only be updated in factoryCal mode";
		else detail<<"Element can only be updated in fieldCal mode";
		detail<<", element="<<getNodeName();
		COSMOS_THROW(Cosmos::RuntimeError, (getInstrInfo().getName()+":InstrCal element write access not allowed."), detail.str());
	}

	return *_element.get(); 
}

Core::CalData::Element &InstrCal::Characterizer::buildElement()
{ 
	if (!_element.valid()) 
		COSMOS_THROW(Cosmos::RuntimeError, "InstrCal::Characterizer:BuildTime element not defined", 
					 (getInstrInfo().getName()+":Node="+_nodeName.cString()));

	return *_element.get(); 
}

void InstrCal::Characterizer::markForUpdate(int t) 
{
	accessElement().markForUpdate(t);	// Mark all sub-elements of our tree for update.
}

const InstrCal::Characterizer *InstrCal::Characterizer::needsUpdate(int t) const
{
	return (getElement().needsUpdate(t) ? this : 0);
}

//------------------------------------------------------------------------------------
void InstrCal::Characterizer::writeDefaultsToHw(Core::HWContext &hwc, bool dfltFcal) const
{
	HwProgrammer &prog(getProgrammer());
	if (&prog == &_nullProgrammer) return;
	if (isFactoryCal() && !dfltFcal) return; // Skip defaulting factory cal unless selected.

	Core::Resource rsrc(hwc.getResource());
	maskToValidResources(rsrc);
	Core::HWContext::ResourcePusher push(hwc, rsrc);
	prog.writeDefaultsToHw(hwc);
}

void InstrCal::Characterizer::writeDataToHw(Core::HWContext &hwc) const
{
	HwProgrammer &prog(getProgrammer());
	if (&prog == &_nullProgrammer) return;

	Core::Resource rsrc(hwc.getResource());
	maskToValidResources(rsrc);
	Core::HWContext::ResourcePusher push(hwc, rsrc);
	prog.writeDataToHw(hwc, getElement());
}

Core::InstrCal::CheckStatus InstrCal::Characterizer::displayHwCal(std::ostream &str, bool checkFlags, Core::HWContext &hwc) const
{
	HwProgrammer &prog(getProgrammer());
	if (&prog == &_nullProgrammer) 
		return prog.displayHwCal(str, checkFlags, hwc, getElement());

	Core::Resource rsrc(hwc.getResource());
	maskToValidResources(rsrc);
	Core::HWContext::ResourcePusher push(hwc, rsrc);
	return prog.displayHwCal(str, checkFlags, hwc, getElement()); 
}

void InstrCal::Characterizer::displayInfo(std::ostream &str, bool goDeep, const std::string &offs) const
{
	str<<offs<<CalData::Element::typeName(_nodeType)<<":"<<getNodePath();
	std::string pre(" :: ");
	const CalData::Element *elem(&getElement()); // Use pointer so can traverse to table element when needed.
	int calMark(elem->getUpdateMark(true));
	unsigned int daylimit(0);
	if ((calMark == CalData::Element::NoMark) && !elem->isValid(getDayLimit())) {
		daylimit = getDayLimit();
		calMark = CalData::Element::OutOfDate;
	}
	if (elem->dateStamp() && (getParent().getElement().dateStamp() != elem->dateStamp())) {
		str<<" "<<*elem->dateStamp();
		pre = "\n  ";
		pre += offs;
	}
	bool wasTbl(false);
	while(elem->elemType() == CalData::Element::Table) {
		wasTbl=true;
		if (elem->numItems() > 1) {
			const CalData::Attribute &att(elem->getAttribute(_tFmt));
			if (!att.empty()) str<<pre<<elem->numItems()<<" "<<att.value();
			else              str<<pre<<"numItems="<<elem->numItems(); 
			pre=" "; 
		}
		const CalData::Element *next(elem->find(0));
		if (next == elem) break;
		elem = next;
		if (elem->elemType() == CalData::Element::Table) pre = " X ";
		else pre = " = ";
	}
	if (elem->numVals() > 1) {
		str<<pre<<CalData::Element::typeName(elem->elemType())<<"["<<elem->numVals()<<"]";
		pre = ", ";
	}
	else if (wasTbl) {
		str<<pre<<CalData::Element::typeName(elem->elemType());
		pre = ", ";
	}

	if (calMark != CalData::Element::NoMark) {
		str<<pre<<"needs "<<((getFlags() & FACTORY_CAL)?"Factory":"")
		   <<"Cal: "<<CalData::Element::getUpdateMarkName(calMark);
		if (daylimit) str<<" daylimit="<<daylimit;
		pre = ", ";
	}
	if (&getProgrammer() != &_nullProgrammer) { str<<pre<<"Programmer="<<getProgrammer().getName(); }
	str<<std::endl;
	if (goDeep) elem->displayInfo(str,3,offs+" ");
}

//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------
void InstrCal::Characterizer::_clearCalData()
{
	_element = 0;				// Dereference our data, it is a managedObject and will take care of it's self.
}

void InstrCal::Characterizer::initXML(CalData::Element &node)
{
	Cosmos::Token token(_nodeName.cString());
	_initXML(_growNode(node, token));
}

// Create a new element, and use recursive XML tree traversal to place it at
// the bottom of the sub-tree specified by the token-list of names.
Core::CalData::Element &InstrCal::Characterizer::_growNode(Core::CalData::Element &node, Cosmos::Token &token)
{
	bool isSelf(node.keyToken() == token);
	std::string currentToken(token.str(true));
	if (!token.more()) { // leaf node: create with a specified element type.
		if (!isSelf) {
			_element = &node.create(currentToken.c_str(), _nodeType, _tableIndexNames);
			if (isFactoryCal() && !getParent().isFactoryCal())
				_element->setAttribute(_atFacCal);
		}
		else if (node.elemType() == _nodeType) _element = &node; // Compatible re-use.
		else {
			std::stringstream detail;
			detail<<getInstrInfo().getName()<<":Node="<<_nodeName
				  <<", type="<<node.typeName(node.elemType())
				  <<", requested="<<node.typeName(_nodeType);
			COSMOS_THROW(Cosmos::RuntimeError, "InstrCal::initXML incompatible element type for re-use.", detail.str());
		}
		return *_element.get();
	}
	else {
		// Create a branch in the XML tree, and descend to the next level of the tree.
		token.next();
		return _growNode(isSelf?node:node.create(currentToken.c_str()), token);
	}
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
InstrCal::Branch::Branch(Characterizer::List &plist, const Cosmos::Token &name):
	Characterizer(plist, name, CalData::Element::Branch)
{
}

void InstrCal::Branch::displayInfo(std::ostream &str, bool goDeep, const std::string &offs) const
{
	str<<offs<<"Branch:"<<getNodePath();
	const CalData::Element &elem(getElement());
	if (elem.dateStamp() && (getParent().getElement().dateStamp() != elem.dateStamp()))
		str<<" "<<*elem.dateStamp();
	str<<std::endl;

	for (List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr)
		(*itr)->displayInfo(str, goDeep, offs+" ");
}

const InstrCal::Characterizer *InstrCal::Branch::needsUpdate(int t) const
{
	for (List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr) {
		const InstrCal::Characterizer *found((*itr)->needsUpdate(t));
		if (found) return found;
	}
	return 0;
}

void InstrCal::Branch::finalizeConstruction(Characterizer &par)
{
	Characterizer::finalizeConstruction(par); // Set our parent.

	// Then set ourself as the parent of all our children.
	for (List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr)
		(*itr)->finalizeConstruction(*this);
}

void InstrCal::Branch::_initXML(CalData::Element &node)
{
	for (List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr)
		doInitXML(*itr, node);
}

void InstrCal::Branch::_clearCalData()
{
	Characterizer::_clearCalData();	// Dereference our data, it is a managedObject and will take care of it's self.
	for(List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr)
		doClearData(*itr);
}

void InstrCal::Branch::writeDefaultsToHw(Core::HWContext &hwc, bool dfltFcal) const
{
	if (!isFactoryCal() || dfltFcal) // Skip defaulting factory cal unless selected.
		for(List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr)
			(*itr)->writeDefaultsToHw(hwc, dfltFcal);
}

void InstrCal::Branch::writeDataToHw(Core::HWContext &hwc) const
{
	for(List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr)
		(*itr)->writeDataToHw(hwc);
}

Core::InstrCal::CheckStatus InstrCal::Branch::displayHwCal(std::ostream &str, bool checkFlags, Core::HWContext &hwc) const
{
	int status(NullCheck);
	for(List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr)
		status |= (*itr)->displayHwCal(str, checkFlags, hwc);
	return static_cast<InstrCal::CheckStatus> (status);
}
//------------------------------------------------------------------------------
namespace {
	InstrCal::Characterizer::List _dummyRoots; // Dummy root list default empty list.
}

InstrCal::TreeRoot::TreeRoot(InstrCal &par):
	Branch(_dummyRoots, par.getInstrInfo().getName().c_str()), _iCalParent(par), _hasFacCal(false)
{
	_dummyRoots.pop_back();
}

void InstrCal::TreeRoot::finalizeConstruction(Characterizer &par)
{
	// TreeRoot leaves _parent unset.
	// Set ourself as the parent of all our children.
	for (List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr)
		(*itr)->finalizeConstruction(*this);
}

void InstrCal::TreeRoot::verifyConstruction(const Characterizer &node, std::string &fullPath)
{
	const Characterizer &par(node.getParent());
	if (node.isFactoryCal() != par.isFactoryCal()) { // Always detect root tree FacCal branches.
		if (&par != this) { // Not a root tree branch, error.
			std::stringstream detail;
			detail<<"Node:"<<node.getNodeName();
			if (node.isFactoryCal()) detail<<" must be on treeRoot to create a FactoryCal branch.";
			else detail<<" is not a FactoryCal item.";
			detail<<" Parent:"<<par.getNodeName();
			COSMOS_THROW(Cosmos::RuntimeError, "InstrCal FactoryCal hierarcy error", detail.str());
		}
		_hasFacCal = true;
	}
}

void InstrCal::TreeRoot::doInitXML(CalData::Element &rootElem)
{
	initXML(rootElem);

	std::stringstream slot;
	slot<<getInstrInfo().getSlotId();
	rootElem.setAttribute(Core::CalData::Attribute(_tSNum, getInstrInfo().getId().serialNum().c_str()));
	rootElem.setAttribute(Core::CalData::Attribute(_tSlot, slot.str().c_str()));
}

void InstrCal::TreeRoot::markForUpdate(int t)
{
	bool markFCal(getInstrCal().getCalMode() & FACTORY_CAL);
	for (List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr)
		if (markFCal || !isFactoryCal())
			(*itr)->markForUpdate(t); // Only mark factory cal if selected.
}

bool InstrCal::TreeRoot::isValid() const
{
	if (getChildren().empty()) return false; // Empty cal is never valid.  Should not exist.

	for (List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr)
		if (!(*itr)->isValid()) return false;

	return true;
}

int InstrCal::TreeRoot::getCalState() const
{
	int cstate(0); // Accumulate mark flags across all branches, within a branch only look at first error.
	for (List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr) {
		const Characterizer *cptr(*itr);
		const CalData::Element &elem(cptr->getElement());
		if (!elem.isValid((*itr)->getDayLimit())) cstate |= CAL_OUTOF_DATE;
		int calMark(elem.getUpdateMark(true));
		switch (calMark) {
		case CalData::Element::InitData:    cstate |= USING_DEFAULT_VALUES; break;
		case CalData::Element::UserRequest: cstate |= MARKED_FOR_RECAL; break;
		case CalData::Element::OutOfDate:   cstate |= CAL_OUTOF_DATE; break;
		case CalData::Element::TempRequest: cstate |= CAL_TEMP_SWITCH; break;
		case CalData::Element::ConfigChange:cstate |= CAL_CONFIG_CHANGE; break;
		default: break;
		}
	}
	return cstate;
}

void InstrCal::TreeRoot::displayInfo(std::ostream &str, bool goDeep, const std::string &offs) const 
{
	str<<offs<<"TreeRoot:";
	if (hasFactoryCal()) str<<" has FactoryCal.";

	const CalData::Element &xmlRoot(_iCalParent.calData().root());
	CalData::Element::KeySet keys;
	xmlRoot.getKeys(keys);
	if (keys.empty()) str<<" XML Cal Data is empty.";
	if (!isValid()) str<<" Needs Cal.";
	// SPR 160590:  Temporarily suppress cal state error messages, until DCV
	// has a strategy for preventing and handling them.
	// if (getInstrCal().getCalState() != STATUS_OK) str<<" Status="<<getInstrCal().getCalStateString();
	str<<std::endl;

	for (List::const_iterator itr(getChildren().begin()), iEnd(getChildren().end()); itr != iEnd; ++itr)
		(*itr)->displayInfo(str, goDeep, offs+" ");
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
namespace {
	const Cosmos::KeyNameToken &_tRefSlot  (Cosmos::KeyNameToken::get("RefSlot", true));
	const Cosmos::KeyNameToken &_tSlotsUsed(Cosmos::KeyNameToken::get("SlotsUsed", true));

	int parseInt(const Core::CalData::Attribute &attr) {
		if (attr.empty()) return -1;
		return atoi(attr.value());
	}
}

InstrCal::SystemSlotValue::SystemSlotValue(Core::InstrCal::Characterizer::List &parent, 
                                           const Cosmos::Token &name, double dflt,  HwProgrammer &hwProg):
	Core::InstrCal::Double(parent, name, dflt, hwProg)
{
}

const Core::CalData::Attribute &InstrCal::SystemSlotValue::getSlotAttr() const {
	return getElement().getAttribute(_tSlot); }

const Core::CalData::Attribute &InstrCal::SystemSlotValue::getRefSlotAttr() const {
	return getElement().getAttribute(_tRefSlot); }

const Core::CalData::Attribute &InstrCal::SystemSlotValue::getSlotsUsedAttr() const {
	return getElement().getAttribute(_tSlotsUsed); }

int InstrCal::SystemSlotValue::getSlotId() const { 
	return parseInt(getSlotAttr()); }

int InstrCal::SystemSlotValue::getRefSlotId() const { 
	return parseInt(getRefSlotAttr()); }

Cosmos::BitMask InstrCal::SystemSlotValue::getSlotsUseds() const {
	return Cosmos::BitMask(getSlotsUsedAttr().value()); }

//-------------------------------------------------
// These cause an exception if not in calMode.  accessElement provides the check.
void InstrCal::SystemSlotValue::setSlotId(int slotId)
{
	std::stringstream astr;
	astr<<slotId;
	accessElement().setAttribute(Core::CalData::Attribute(_tSlot, astr.str().c_str()));
}

void InstrCal::SystemSlotValue::setRefSlotId(int slotId)
{
	std::stringstream astr;
	astr<<slotId;
	accessElement().setAttribute(Core::CalData::Attribute(_tRefSlot, astr.str().c_str()));
}

void InstrCal::SystemSlotValue::setSlotsUsed(const Cosmos::BitMask &slots)
{
	std::stringstream astr;
	astr<<slots;
	accessElement().setAttribute(Core::CalData::Attribute(_tSlotsUsed, astr.str().c_str()));
}

void InstrCal::SystemSlotValue::_initXML(Core::CalData::Element &elem)
{
	Double::_initXML(elem); // Do default initialization, then assure slot attributes are defined.
	std::stringstream slot;
	slot<<getInstrInfo().getSlotId();
	if (getSlotAttr().empty())      buildElement().setAttribute(Core::CalData::Attribute(_tSlot,      slot.str().c_str()));
	else if (getSlotId() != getInstrInfo().getSlotId()) buildElement().markForUpdate(CalData::Element::ConfigChange);

	if (getRefSlotAttr().empty())   buildElement().setAttribute(Core::CalData::Attribute(_tRefSlot,   slot.str().c_str()));
	if (getSlotsUsedAttr().empty()) buildElement().setAttribute(Core::CalData::Attribute(_tSlotsUsed, slot.str().c_str()));
}

//------------------------------------------------------------------------------
namespace {
	std::string calDir;

	const std::string &getCalDir() {
		if (calDir.empty()) {
			Cosmos::CapArea::rootArea("")->getS("TesterBus.CalDir", calDir);
			if (calDir.empty()) calDir = "./"; // Not set, put in local directory which supports parallel builds.
			else if(calDir[calDir.size()-1] != '/') calDir +="/";
		}
		return calDir;
	}

	std::string getSimEepPath(const std::string &eName) {
		std::ostringstream str;
		str<<getCalDir()<<eName<<".xml";
		return str.str();
	}

	Cosmos::PooledString getSwRevision() {
		std::string swrev;
		//*XXXXXX
		//Cosmos::CapArea::rootArea("")->getS("TesterBus.SwRevision", swrev);
		return Cosmos::PooledString(swrev.c_str());
	}
}

InstrCal *InstrCal::findCalTable(int slotId) {
	Cosmos::Mutex::Lock lock(_tblMu);
	SystemCalTables const &calTables(systemCalTables());
	const SystemCalTables::const_iterator itr(calTables.find(slotId));
	return (itr != calTables.end()) ? itr->second : 0;
}

InstrCal *InstrCal::findFocusCalTable(int slotId, const std::string& context) {
	Cosmos::Mutex::Lock lock(_tblMuFcal);
	FocusCalTables const &calTables(focusCalTables());
	ContextSlotPair key = {context, slotId};
	const FocusCalTables::const_iterator itr(calTables.find(key));
	return (itr != calTables.end()) ? itr->second : 0;
}

// This ctor should be used for regular system cal (DCV) purposes
InstrCal::InstrCal(const Core::InstrumentInfo &info, const std::string& appStr):
	_iInfo(info), _calState(UNINITIALIZED), _calMode(READONLY_CAL), _treeRoot(*this), _calData(0), _appendStr(appStr), _context("") 
{
	int slotId(getInstrInfo().getSlotId());
	Cosmos::Mutex::Lock lock(_tblMu);
	SystemCalTables &calTables(systemCalTables());
	const SystemCalTables::const_iterator itr(calTables.find(slotId));
	if (itr != calTables.end()) {
		std::stringstream detail;
		detail<<"InstrCal object already exists for slot["<<slotId<<"]:"<<itr->second->getInstrInfo();
		COSMOS_THROW(Cosmos::RuntimeError, (getInstrInfo().getName()+" InstrCal construction error."), detail.str());
	}
	calTables.insert(SystemCalTables::value_type(slotId, this));
}

// This ctor should only be used for Focus Cal purposes
// calmode should always be FIELD_CAL when calling load() which will load the system cal
// saveFocusCal() and findFocusCalTables() must be used instead of save() and findCalTables()
InstrCal::InstrCal(const std::string& context, const InstrumentInfo &info):
	_iInfo(info), _calState(UNINITIALIZED), _calMode(FIELD_CAL), _treeRoot(*this), _calData(0), _appendStr(""), _context(context) 
{
	int slotId(getInstrInfo().getSlotId());
	Cosmos::Mutex::Lock lock(_tblMuFcal);
	FocusCalTables  &calTables(focusCalTables());
	ContextSlotPair key = {context, slotId};
	const FocusCalTables::const_iterator itr(calTables.find(key));
	if (itr != calTables.end()) {
		std::ostringstream detail;
		detail<<"InstrCal object already exists for slot["<<slotId<<"] context[" <<context<<"]:"<<itr->second->getInstrInfo();
		COSMOS_THROW(Cosmos::RuntimeError, (getInstrInfo().getName()+" InstrCal construction error."), detail.str());
	}
	calTables.emplace(key, this);
}

InstrCal::~InstrCal()
{
	int slotId(getInstrInfo().getSlotId());
  if (_context.empty())
	{
		Cosmos::Mutex::Lock lock(_tblMu);
		SystemCalTables &calTables(systemCalTables());
		SystemCalTables::iterator itr(calTables.find(slotId));
		if (itr != calTables.end()) calTables.erase(itr);
	}
  else // Focus Cal Object
	{
		Cosmos::Mutex::Lock fcalLock(_tblMuFcal);
		FocusCalTables &fcalTables(focusCalTables());
		FocusCalTables::iterator fcalItr(fcalTables.find({_context, slotId}));
		if (fcalItr != fcalTables.end()) fcalTables.erase(fcalItr);
	}

	if (_calData) delete _calData;
}

void InstrCal::finalizeConstruction()
{
	_treeRoot.finalizeConstruction(_treeRoot);
}

void InstrCal::writeDefaultsToHw(LTXC::Core::HWContext &hwc)
{
	_treeRoot.writeDefaultsToHw(hwc, (_calMode & FACTORY_CAL));
}

void InstrCal::writeDataToHw(LTXC::Core::HWContext &hwc)
{
	_treeRoot.writeDataToHw(hwc);
}

Core::InstrCal::CheckStatus InstrCal::displayHwCal(std::ostream &str, bool checkFlags, LTXC::Core::HWContext &hwc)
{
	return _treeRoot.displayHwCal(str, checkFlags, hwc);
}

void InstrCal::displayInfo(std::ostream &str, bool goDeep, const std::string &offs) const
{
	str<<offs<<"InstrCal:"<<getInstrInfo()<<", CalMode="<<getCalModeName(_calMode)<<std::endl;
	str<<offs<<" File="<<getFilePath()<<std::endl;
	_treeRoot.displayInfo(str, goDeep, offs+" ");
}

void InstrCal::markForUpdate(int t)
{
	_treeRoot.markForUpdate(t);
}

bool InstrCal::needsUpdate(int t) const
{
	return calData().root().needsUpdate();
}

bool InstrCal::isValid() const
{
	return _treeRoot.isValid();
}

std::string InstrCal::getCalStateString() const
{
	if (_calState == STATUS_OK) return "";
	if (_calState == UNINITIALIZED) return "Data Uninitialized.";
	std::string sstr, pre;
	if (_calState & CALFILE_MISSING)      { sstr += (pre + "CalFile Missing"); pre=", "; }
	if (_calState & CALFILE_CORRUPT)      { sstr += (pre + "CalFile Corrupt"); pre=", "; }
	if (_calState & EEPROM_CORRUPT)       { sstr += (pre + "Eeprom Corrupt"); pre=", "; }
	if (_calState & USING_DEFAULT_VALUES) { sstr += (pre + "Using uncaled values"); pre=", "; }
	if (_calState & CAL_TEMP_SWITCH)      { sstr += (pre + "Out of temperature range"); pre=", "; }
	if (_calState & CAL_OUTOF_DATE)       { sstr += (pre + "Out of date"); pre=", "; }
	if (_calState & CAL_CONFIG_CHANGE)    { sstr += (pre + "Configuration Change"); pre=", "; }
	if (_calState & MARKED_FOR_RECAL)     { sstr += (pre + "Marked for recal"); pre=", "; }
	return sstr;
}

std::string InstrCal::getFilePath() const 
{
	std::ostringstream str;
	const InstrumentInfo &instrInfo = getInstrInfo();
	const std::string &sNum(instrInfo.getId().serialNum());
	str<<getCalDir()<<instrInfo.getName()<<"_SN"<<sNum;
	if (Core::TesterBusIf().isSimMode() || sNum.empty() || sNum == "0")
		str << "_Slot" <<instrInfo.getSlotId();
	str<<_appendStr<<".xml";
	return str.str();
}

std::string InstrCal::getFocusCalFilePath() const 
{
	std::ostringstream str;
	const InstrumentInfo &instrInfo = getInstrInfo();
	const std::string &sNum(instrInfo.getId().serialNum());
	str<<getCalDir()<<instrInfo.getName()<<"_SN"<<sNum;
	if (Core::TesterBusIf().isSimMode() || sNum.empty() || sNum == "0")
		str << "_Slot" <<instrInfo.getSlotId();
	str<<"_"<<_context;
	Core::TesterBus::InstanceTable const &instanceTable(Core::TesterBus::InstanceTable::Reference());
	if (instanceTable.isActive())
		str<<'_'<<instanceTable.getInstanceId();
	str<<".xml";
	return str.str();
}
// Add or replace an XML attribute at the root level.  This can be any
// user-defined attribute, except slot number and serial number, which are
// locked at object creation time.  Examples attributes:  FPGA firmware
// revision.
void InstrCal::setRootAttribute(Core::CalData::Attribute const &attr)
{
	if ((attr.key() == _tSNum) || (attr.key() == _tSlot)) {
		COSMOS_THROW(Cosmos::RuntimeError, (getInstrInfo().getName()+":InstrCal: setRootAttribute error"),
					 "cannot change slot or serial # attribute.");
	}
	// As long as the attribute is not slot or serial number, allow the caller
	// to set any attribute she wants to.  But, make sure it is non-empty.
	if (! attr.empty()) {
		Core::CalData::Element &xmlRoot(_calData->writeAccess(getInstrInfo().getName()));
		xmlRoot.setAttribute(attr);
	}
}

const Core::CalData &InstrCal::calData() const
{
	if (_calData) return *_calData;
	COSMOS_THROW(Cosmos::RuntimeError, (getInstrInfo().getName()+":InstrCal: initialization error"),
				 "CalData access prior to loading data");
}

void InstrCal::load(int mode)
{
	// load() for Focus Cal should only be called in FIELD_CAL mode (not
	// validated here, relies on caller). This method will always load the
	// system cal (not the saved focus cal files) 
	if (PREVIOUS_CALMODE == mode)
		mode = _calMode;
	int calModeToProcess((_calMode ^ mode) & mode);
#ifdef CHARACTERIZER_DEBUG
	std::cout << " InstrCal::load oldMode=" << getCalModeName(_calMode) << ", newMode=" << getCalModeName(mode) << " -> modeToProcess=" << getCalModeName(calModeToProcess) << std::endl;
#endif
	_calMode=mode;

	// scenarii:
	// factory cal only:
	//   ctor: delete xml file if any, data defaulted, write() data->hw
	//   cal: update factory data
	//   save: writeDataToHw, ::save() writeEeprom()
	// field cal only:
	//   if no xml file, data at first defaulted, readEeprom() eeprom->data, later writeDataToHw
	//   if xml file, (data at first defaulted), load xml->data, readEeprom() eeprom->data, later writeDataToHw
	//   foar each field cal (i.e ppmu): ppmu->setDefaultsToData (not other data), updata ppmu data, ppmu.writeDataTohw
	// no cal:
	//   if no xml file, data at first defaulted, readEeprom() eeprom->data, later writeDataToHw
	//   if xml file, (data at first defaulted), load xml->data, readEeprom() eeprom->data, later writeDataToHw
	// factory and field cal:
	// no cal (read only):

	_calState = 0; 				// Start with a clean slate.
	_treeRoot.clearCalData(); // Clear CalData references, rebuild will re-reference.
	if (_calData) delete _calData; // Delete _calData object to assure fresh start.

	_calData = new CalData(); // Create a new CalData object to access.
	_calData->setContainer(new Core::CalFile(getFilePath()));

	bool calFileExists(Cosmos::FileUtil::fileExists(_calData->getContainer()->getFileName()));
#ifdef CHARACTERIZER_DEBUG
	if (calFileExists)
		std::cout << "  Existing cal file " << _calData->getContainer()->getFileName();
#endif
	if (calModeToProcess & FACTORY_CAL) {
		// Switching to Factory cal mode. 
		//  Skip reading calFile to assure default values are loaded.

		// Delete file so that we assure we re-write file when a good cal completes.
		if (calFileExists) {
			CalData::backupCalFile(_calData->getContainer()->getFileName());
			Cosmos::FileUtil::deleteFile(_calData->getContainer()->getFileName());
#ifdef CHARACTERIZER_DEBUG
			std::cout << " deleted." << std::endl;
#endif
		}

		calFileExists = false;
	} 
	else if (calFileExists) {
		try { // Try to read & parse the cal-file.
			_calData->load(); // Load available data.
		}
		catch(Cosmos::BaseException &exc) {
			std::cout<<std::endl
					 <<"**** Warning: Error reading CalFile, using calData defaults."<<std::endl
					 <<" Instrument="<<getInstrInfo().getName()
					 <<", error:"<<exc.getErrorData().getDetail()
					 <<std::endl;
			_calState |= CALFILE_CORRUPT; // Cal file is corrupt, issue found parsing it.
		}
		Cosmos::BaseException::clearException();
#ifdef CHARACTERIZER_DEBUG
		std::cout << " loaded." << std::endl;
#endif
	}
								// Set the xmlRoot node name to the instrument Name.
	CalData::Element &xmlRoot(_calData->writeAccess(getInstrInfo().getName()));

	if (!(_calMode & FACTORY_DEFAULT)) { // Eeprom is not read in FactoryDefault mode.
		if (!readFacCalEeprom(xmlRoot))
			_calState |= EEPROM_CORRUPT;
	}

	//DBG: if (_calData.root().hasChange()) {
	//DBG:     std::cout<<"*** InstrCal: merged data. "<<std::endl;
	//DBG:     _calData.setContainer(new Core::CalFile("CalMergedData.xml"));
	//DBG:     _calData.save(); // Save updated data 
	//DBG: }

	_calData->pruneRev(); // Prune to the unique values with the latest rev / cal structure rev.

	//DBG: if (_calData.root().hasChange()) {
	//DBG: 	   std::cout<<"*** InstrCal: Pruned data. "<<std::endl;
	//DBG: 	   _calData.setContainer(new Core::CalFile("CalPrunedData.xml"));
	//DBG: 	   _calData.save(); // Save updated data 
	//DBG: }

	// Link up / create the InstrCal characterizers with CalData::Elements. 
	_treeRoot.doInitXML(xmlRoot); 

	_calState &= ~UPDATE_ERR_MASK; // Check for any update / out of date elements.
	_calState |= _treeRoot.getCalState();
	// CalStatus!=0 shows up in Instrument::displayConfig() error's output.
}

void InstrCal::loadFromFile(std::string const & fileName)
{
        // load cal data values from a given file to the calData sructures. This function
        // is used when the MBD EEPROM is corrupted.

	// if the mode is read only, skip the loading since CalData cannot be modified
	if (_calMode & READONLY_CAL)
		return;

	_calState = 0; 				// Start with a clean slate.
	_treeRoot.clearCalData(); // Clear CalData references, rebuild will re-reference.

	_calData->setContainer(new Core::CalFile(fileName));

	bool calFileExists(Cosmos::FileUtil::fileExists(_calData->getContainer()->getFileName()));
#ifdef CHARACTERIZER_DEBUG
	if (calFileExists)
		std::cout << "  Existing cal file " << _calData->getContainer()->getFileName();
#endif
	if (calFileExists) {
		try { // Try to read & parse the cal-file.
			_calData->load(); // Load available data.
		}
		catch(Cosmos::BaseException &exc) {
			std::cout<<std::endl
					 <<"**** Warning: Error reading CalFile, using calData defaults."<<std::endl
					 <<" Instrument="<<getInstrInfo().getName()
					 <<", error:"<<exc.getErrorData().getDetail()
					 <<std::endl;
			_calState |= CALFILE_CORRUPT; // Cal file is corrupt, issue found parsing it.
		}
		Cosmos::BaseException::clearException();
#ifdef CHARACTERIZER_DEBUG
		std::cout << " loaded." << std::endl;
#endif
	}
								// Set the xmlRoot node name to the instrument Name.
	CalData::Element &xmlRoot(_calData->writeAccess(getInstrInfo().getName()));

	//DBG: if (_calData.root().hasChange()) {
	//DBG:     std::cout<<"*** InstrCal: merged data. "<<std::endl;
	//DBG:     _calData.setContainer(new Core::CalFile("CalMergedData.xml"));
	//DBG:     _calData.save(); // Save updated data 
	//DBG: }

	_calData->pruneRev(); // Prune to the unique values with the latest rev / cal structure rev.

	//DBG: if (_calData.root().hasChange()) {
	//DBG: 	   std::cout<<"*** InstrCal: Pruned data. "<<std::endl;
	//DBG: 	   _calData.setContainer(new Core::CalFile("CalPrunedData.xml"));
	//DBG: 	   _calData.save(); // Save updated data 
	//DBG: }

	// Link up / create the InstrCal characterizers with CalData::Elements. 
	_treeRoot.doInitXML(xmlRoot); 

	_calState &= ~UPDATE_ERR_MASK; // Check for any update / out of date elements.
	_calState |= _treeRoot.getCalState();
	// CalStatus!=0 shows up in Instrument::displayConfig() error's output.
}

void InstrCal::loadFocusCal()
{
  // load cal data values from the focus cal file to the calData sructures.
  // This function should be used for Focus Cal Objecs only

	_calState = 0; 				// Start with a clean slate.
	_treeRoot.clearCalData(); // Clear CalData references, rebuild will re-reference.

	_calData->setContainer(new Core::CalFile(getFocusCalFilePath()));

	bool calFileExists(Cosmos::FileUtil::fileExists(_calData->getContainer()->getFileName()));
#ifdef CHARACTERIZER_DEBUG
	if (calFileExists)
		std::cout << "  Existing cal file " << _calData->getContainer()->getFileName();
#endif
	if (calFileExists) {
		try { // Try to read & parse the cal-file.
			_calData->load(); // Load available data.
		}
		catch(Cosmos::BaseException &exc) {
			std::cout<<std::endl
					 <<"**** Warning: Error reading Focus CalFile, using calData defaults."<<std::endl
					 <<" Instrument="<<getInstrInfo().getName()
					 <<", error:"<<exc.getErrorData().getDetail()
					 <<std::endl;
			_calState |= CALFILE_CORRUPT; // Cal file is corrupt, issue found parsing it.
		}
		Cosmos::BaseException::clearException();
#ifdef CHARACTERIZER_DEBUG
		std::cout << " loaded." << std::endl;
#endif
	}
  // Set the xmlRoot node name to the instrument Name.
	CalData::Element &xmlRoot(_calData->writeAccess(getInstrInfo().getName()));

	_calData->pruneRev(); // Prune to the unique values with the latest rev / cal structure rev.

	// Link up / create the InstrCal characterizers with CalData::Elements. 
	_treeRoot.doInitXML(xmlRoot); 

	_calState &= ~UPDATE_ERR_MASK; // Check for any update / out of date elements.
	_calState |= _treeRoot.getCalState();
	// CalStatus!=0 shows up in Instrument::displayConfig() error's output.
}

void InstrCal::save()
{
#ifdef CHARACTERIZER_DEBUG
	std::cout << "InstrCal::save" << std::endl;
#endif
	if (_calMode == READONLY_CAL)
		COSMOS_THROW(Cosmos::RuntimeError, (getInstrInfo().getName()+":InstrCal:Save not allowed."),
					 (std::string("Cal mode=")+getCalModeName(_calMode).cString()));
	
	if (_calMode & (FACTORY_CAL | FIELD_CAL)) {
		int preState = _calState;

		// Always save the cal data to file. This sets the DateStamps as needed.		
		_calData->setContainer(new Core::CalFile(getFilePath()));
		_calData->writeAccess().markChange(); // Force file to be written.
		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); 
		// Mark all changed data with the revision of the environment.
		_calData->save(new CalData::DateStamp(0, getCalDataRevision(), 
											  getInstrInfo().getInstr().getBus().getTemp(hwc, true),
											  getGeneratorRevision(), getSwRevision()));

		_calState  = 0;  // Calstate should be cleared out to get here, rescan for new status.
		_calState |= _treeRoot.getCalState();

		if (_calMode & FACTORY_CAL) {
			if (!writeFacCalEeprom(_calData->writeAccess())) // Write Factory cal section to EEprom.
				_calState |= EEPROM_CORRUPT;
		}
		else _calState |= (preState & EEPROM_CORRUPT); // Carry forward prior eeprom status.

//
//Blindly calling a chmod on a file you don't own causes this exception to be
//thrown every time the file is saved.
//
//		if (!Cosmos::FileUtil::changePermission(_calData->getContainer()->getFileName(), 0666)) {
//			_calState |= CALFILE_CORRUPT;
//			COSMOS_THROW(Cosmos::RuntimeError, (getInstrInfo().getName()+":InstrCal:Save permission error"),
//						 ("Can not set permission +aRW on "+_calData->getContainer()->getFileName()+
//						  ", error=:"+Cosmos::ErrorData::getSysErrNumString(Cosmos::FileUtil::getErrNum())));
//		}
#ifdef CHARACTERIZER_DEBUG
		std::cout << " saving " << _calData->getContainer()->getFileName() << std::endl;
#endif
	}
	else
		std::cout<<getInstrInfo().getName()<<":InstrCal:Save unknown mode:"
				 <<_calMode<<" "<<getCalModeName(_calMode)<<std::endl;
}

// Will save the calfile as {calPath}/{InstrumentName}_SN{#SN}_{Context}.xml
// For use with Focus Cal Objects only
void InstrCal::saveFocusCal()
{
#ifdef CHARACTERIZER_DEBUG
	std::cout << "InstrCal::saveFocusCal()" << std::endl;
#endif
	// saveFocusCal() only supports FIELD_CAL mode
	if (_calMode & (FACTORY_CAL | READONLY_CAL))
		COSMOS_THROW(Cosmos::RuntimeError, (getInstrInfo().getName()+":InstrCal:SaveFocusCal not allowed."),
					 (std::string("Cal mode=")+getCalModeName(_calMode).cString()));
	
	if (_calMode &  FIELD_CAL) {
		// Always save the cal data to file. This sets the DateStamps as needed.		
		_calData->setContainer(new Core::CalFile(getFocusCalFilePath()));
		_calData->writeAccess().markChange(); // Force file to be written.
		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); 
		// Mark all changed data with the revision of the environment.
		_calData->save(new CalData::DateStamp(0, getCalDataRevision(), 
											  getInstrInfo().getInstr().getBus().getTemp(hwc, true),
											  getGeneratorRevision(), getSwRevision()));
#ifdef CHARACTERIZER_DEBUG
		std::cout << " saving " << _calData->getContainer()->getFileName() << std::endl;
#endif
	}
	else
		std::cout<<getInstrInfo().getName()<<":InstrCal:SaveFocusCal unknown mode:"
				 <<_calMode<<" "<<getCalModeName(_calMode)<<std::endl;
}

//------------------------------------------------------------------------------
//- Eeprom access support ------------------------------------------------------
namespace {
	class SimEeprom : public Core::Eeprom {
		unsigned char *_buff;
		unsigned int _asize;
		std::string _name;
		std::string _fname;
	public:
		SimEeprom(const std::string &name):
			Eeprom(0x100000), _buff(0), _asize(0), _name("ICalSim_"+name), _fname(getSimEepPath(_name)) {
			Cosmos::long64 fsize(Cosmos::FileUtil::getFileSize(_fname));
			grow(fsize+16);
			std::ifstream dbgFile(_fname.c_str());
			int x(0); 
			for(; x < fsize && dbgFile; ++x)
				_buff[x] = dbgFile.get();
			for(int y(x); y < _asize; ++y) _buff[y] = 0;
		}
		~SimEeprom() { if (_buff) free(_buff); }

		int read(Core::HWContext&, int addr, unsigned char data[], int siz) {
			int mov(siz);
			if (addr >= _asize)           mov = 0;
			else if ((addr+siz) > _asize) mov = _asize - addr;

			int x(0);
			for(; x < mov; ++x, ++addr) data[x] = _buff[addr];
			for(; x < siz; ++x, ++addr) data[x] = 0xff;
			return siz;
		}

		void grow(int needSize) {
			if ((needSize) > _asize) {
				_buff = (unsigned char *)realloc(_buff, needSize);
				_asize = needSize;
			}
		}

		int write(Core::HWContext&, int addr, const unsigned char data[], int size, bool, bool) {
			grow(addr+size+4);
			std::ofstream dbgFile(_fname.c_str());
			for(int x(0); x < size; ++x, ++addr) {
				_buff[addr] = data[x];
				dbgFile.put(data[x]);
			}
			dbgFile.put('\n');
			return size;
		}

		int clear(Core::HWContext&, int addr, int size) {
			grow(addr+size);
			for(int x(0); x < size; ++x, ++addr) _buff[addr] = 0;
			return addr;
		}

		const std::string &getName() const { return _name; }
		void print(std::ostream &str) const { str<<getName()<<"["<<_asize<<"]"; }
	};
	typedef std::map<int, SimEeprom*> EEMap;
	Core::Eeprom &getSimEeprom(InstrCal &par) {
		static EEMap *eeMap = new EEMap();
		int const slot(par.getInstrInfo().getSlotId());
		EEMap::iterator itr(eeMap->find(slot));
		SimEeprom *eep(itr != eeMap->end() ? itr->second : 0);
		if (!eep) 
			eeMap->insert(EEMap::value_type(slot, eep = new SimEeprom(par.getInstrInfo().getIndexName())));
		return *eep;
	}

	//-----------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------
	// EEprom data format: (unsigned int)dataSize << (char*)data << (unsigned int)checksum
	//  byte[4]:        (unsigned int) dataSize of data. Does not include checksum.
	//  byte[dataSize]: (char*)data 
	//  byte[4]:        (unsigned int) checksum
	//-----------------------------------------------------------
	unsigned int computeCheckSum(unsigned char *dtbl, unsigned int sz) {
		unsigned int chksum(0);
		for(unsigned int i(0); i < sz; ++i) chksum += dtbl[i];
		return chksum;
	}
	const unsigned int uintsize(sizeof(unsigned int));
	//-----------------------------------------------------------
	class FcalEep : public Core::CalData::Container {
		//------------------------------------------------------
		//-EepInBuf: Handles Eeprom data passing to XmlParser --
		class EepInBuf : public Cosmos::XmlParser::InFile {
			unsigned int _idx, _dsize;
			unsigned char *_dbuff;
		public:
			EepInBuf(Core::HWContext &hwc, Core::Eeprom &eep): 
				InFile(eep.getName()), _idx(0), _dsize(0), _dbuff(0) {
				if (!eep.read(hwc, 0, reinterpret_cast<unsigned char*>(&_dsize), uintsize)) // Read data size.
					COSMOS_THROW(Cosmos::RuntimeError, "InstrCal:FactoryCal",
								 ("Error accessing eeprom: "+eep.getName()));
				if (!_dsize || (_dsize > eep.getSize()))
					COSMOS_THROW(Cosmos::ValidationError, "InstrCal:FactoryCal",
								 ("Expected data does not exist, eeprom:"+eep.getName()));

				unsigned int asize(_dsize+uintsize);
				_dbuff = (unsigned char*) malloc(asize); // Read full databuff and checksum.
				eep.read(hwc, uintsize, _dbuff, asize); // read data + checksum starting after the data-size position.

				unsigned int chksum(computeCheckSum(_dbuff, _dsize)); // validate checksum
				unsigned int expect(0);
				unsigned char *uch(reinterpret_cast<unsigned char *>(&expect));  // Get expected checksum.
				for (int i(0), j(_dsize); i < uintsize; ++i, ++j) uch[i] = _dbuff[j];
				if (chksum != expect)
					COSMOS_THROW(Cosmos::ValidationError, "InstrCal:FactoryCal",
								 ("Checksum data-corruption error, eeprom:"+eep.getName()));
				_dbuff[_dsize] = '\0'; // terminate buffer, eliminate checksum
			}
			~EepInBuf() { if (_dbuff) free(_dbuff); }

			//-- methods for XmlParser::InFile.
			char get()    { return (_idx < _dsize) ? _dbuff[_idx++] : 0; }
			void clear()  { _idx=0; }
			int rdstate() { return (_idx >= _dsize) ? std::ios::eofbit : 0; }
			void putback(char c) { if (_idx > 0) --_idx; }
		};

		//------------------------------------------------------
		//-EepOutBuf: Handles Eeprom data to write to Eeprom. --
		class EepOutBuf : public std::streambuf {
			Core::HWContext &_hwc;
			Core::Eeprom &_eep;
			unsigned int _asize, _dsize;
			unsigned char *_dbuff;
			bool _done;
		public:
			EepOutBuf(Core::HWContext &h, Core::Eeprom &e): _hwc(h), _eep(e), _asize(0), _dsize(0), _dbuff(0), _done(false) { }
			~EepOutBuf() { 
				if ((_dsize > 0) && !_done) wrEepData();
				if (_dbuff) free(_dbuff); 
			}

			//-- methods for std::streambuf to put data into buffer.
			// Grow to accumulate all data. We only write eeprom with validated complete tree.
			int overflow(int c) {
				if (_done) return std::ios::eofbit;

				unsigned int psize(_asize);
				_asize += 0x2000;	// Grow in 128k size chunks.
				_dbuff = (unsigned char*) realloc(_dbuff, _asize);
				setp((char*)&_dbuff[4], (char*)&_dbuff[_asize]); // Reserve first 4 bytes for dataSize.
				if (psize) pbump(psize-4); // Point to last position.
				return sputc(c);
			}

			int sync() {
				_dsize = pptr() - pbase(); // Save used size.
				return 0;
			}

			//-- methods to write data to eeprom.
			void wrEepData() { 
				setp(0,0); _done = true; // Disable output buffer.

				unsigned char const *uch(reinterpret_cast<unsigned char const *>(&_dsize));
				for(int i(0); i < uintsize; ++i) _dbuff[i] = uch[i]; // Put dataSize in buffer bytes 0-3.
				unsigned int chksum(computeCheckSum(&_dbuff[4], _dsize));
				unsigned int ead(0), wsz(_dsize+uintsize);
				if ((_dsize + uintsize + uintsize) > _asize) { // Larger than buffer. Write what we have
					_eep.write(_hwc, ead, _dbuff, wsz);
					ead = wsz;
					wsz = 0;
				}
				uch = reinterpret_cast<unsigned char const *>(&chksum);  // Put checksum in buffer
				for (int i(0), j(wsz); i < uintsize; ++i, ++j) _dbuff[j] = uch[i];
				_eep.write(_hwc, ead, _dbuff, wsz+uintsize); // Write remaining buffer to eeprom
			}
		};
			
		const Core::InstrumentInfo &_iInfo;
		Core::HWContext &_hwc;
		Core::Eeprom &_eep;
		EepOutBuf _eepObuf;

		~FcalEep() { } // Only deletable by baseclass destroy method.
	public:
		FcalEep(const Core::InstrumentInfo &i, Core::Eeprom &e, Core::HWContext &h): 
			_iInfo(i), _hwc(h), _eep(e), _eepObuf(h, e) { } 

		std::string getName() const {
			std::stringstream name;
			name<<_iInfo.getName()<<"_Slot"<<_iInfo.getSlotId()<<"_FacCalEeprom:"<<_eep.getName();
			return name.str();
		}

		Cosmos::XmlParser::InFile *openInFile() { return new EepInBuf(_hwc, _eep); }
		std::ostream             *openOutFile() { return new std::ostream(&_eepObuf); }
		void                    writeToEeprom() { _eepObuf.wrEepData(); }
	};
}

//-------------------------------------------------------------------------------------------
bool InstrCal::readFacCalEeprom(Core::CalData::Element &xmlRoot)
{
	if (!_treeRoot.hasFactoryCal()) return true; // No factory cal defined, access OK

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); 
	Core::Eeprom &calStore(hwc.isSimMode()?getSimEeprom(*this):getFactoryCalEeprom());
	if (calStore.getSize() == 0) return true; // No HW storage, access OK
	try {
		CalData fcal;
		fcal.setContainer(new FcalEep(getInstrInfo(), calStore, hwc));
		fcal.load();

		CalData::Element &calStorage(fcal.writeAccess("CalStorage"));
		CalData::Element::KeySet keys;
		calStorage.getKeys(keys);

		std::string missing, pre("");  // See if the expect items are present.
		for(Characterizer::List::const_iterator itr(_treeRoot.getChildren().begin()), 
				edx(_treeRoot.getChildren().end()); itr != edx; ++itr)
			if ((*itr)->isFactoryCal() && 
				!keys.count(Cosmos::KeyToken::SearchIndex(Cosmos::LeafToken((*itr)->getNodeName().cString()))))
				missing += pre + (*itr)->getNodeName().cString(), pre = ",";

		// Walk the calStorage Root and merge to the xmlRoot.
		//std::cout<<"*** InstrCal: Read Eeprom- FactoryCal::CalStorage, #sections= "<<keys.size()<<std::endl;
		for(CalData::Element::KeySet::iterator itr(keys.begin()), edx(keys.end()); itr != edx; ++itr)
			xmlRoot.merge(calStorage.find(itr->get()));

		if (!missing.empty())
			COSMOS_THROW(Cosmos::ValidationError, "InstrCal:FactoryCal", 
						 ("Eeprom missing FactoryCal entries:"+missing));

		return true; // Data good to get here, access Ok.
	}
	catch(Cosmos::BaseException &exc) {
		// Eeprom access errors issue messages and mark CalState == eeprom corrupt, do not issue exception.
		std::cout<<std::endl
				 <<"**** Warning: Error reading Factory Cal from instrument eeprom, using calData defaults."<<std::endl
				 <<" Instrument="<<getInstrInfo().getName()
				 <<", error:"<<exc.getErrorData().getDetail()
				 <<std::endl;
	}
	Cosmos::BaseException::clearException();
	return false; // Eeprom corruption issue of some kind.
}

bool InstrCal::writeFacCalEeprom(Core::CalData::Element &xmlRoot)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); 
	Core::Eeprom &calStore(hwc.isSimMode()?getSimEeprom(*this):getFactoryCalEeprom());
	if (calStore.getSize() == 0) return true; // No HW storage, access OK
	try {
		int fcalSecs(0);
		CalData fcal;
		CalData::Element &calStorage(fcal.writeAccess("CalStorage"));
		CalData::Element::KeySet keys;
		xmlRoot.getKeys(keys);		// Walk the xmlRoot to find FactoryCal entries.
		for(CalData::Element::KeySet::iterator itr(keys.begin()), edx(keys.end()); itr != edx; ++itr) {
			CalData::Element *elem(xmlRoot.find(itr->get()));
			if (elem && !elem->getAttribute(_tFact).empty()) {
				calStorage.merge(elem); // Merge these to the calStorage data factory cal structure.
				++fcalSecs;
			}
		}
		if (fcalSecs) {
			//std::cout<<"*** InstrCal: Write Eeprom- FactoryCal::CalStorage, #sections= "<<fcalSecs<<std::endl;
			FcalEep *feep(new FcalEep(getInstrInfo(), calStore, hwc));
			fcal.setContainer(feep);
			fcal.save();
			feep->writeToEeprom(); // Force eeprom data write here, noop futher writes.
		}
		return true;
	}
	catch(Cosmos::BaseException &exc) {
		// Eeprom access errors issue messages and mark CalState == eeprom corrupt, do not issue exception.
		std::cout<<std::endl
				 <<"**** Warning: Error writing Factory Cal to instrument eeprom."<<std::endl
				 <<" Instrument="<<getInstrInfo().getName()
				 <<", error:"<<exc.getErrorData().getDetail()
				 <<std::endl;
	}
	Cosmos::BaseException::clearException();
	return false; // Eeprom corruption issue of some kind.
}
//------------------------------------------------------------------------------
