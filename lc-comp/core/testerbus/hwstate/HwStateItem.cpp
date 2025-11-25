//-----------------------------------------------------------------------------
/********************************************************** -*- C++ -*- **\    
* (c) Copyright 2002-2007 Credence Systems Corporation, unpublished work. *    
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Credence.  All Rights Reserved.                                    *    
\*************************************************************************/    
//-----------------------------------------------------------------------------
#include "HwStateItem.h" // Assure can build standalone.
#include "InstrumentStorage.h" // Assure can build standalone.
//#include "memUtils.h"
#include "cosmlib/thread_support/Mutex.h"

using namespace LTXC;
using Core::TesterBus::HwStateItem;
using Core::TesterBus::HwDesiredState;
using Core::TesterBus::HwDesiredStateHwImage;

namespace {
	// Default values for HwState count progression.
	//  count all start with start values and only grow, never reset.
	//  Only way to reset is to re-create from scratch (free/malloc), which results in a new uniqueId.
	//  This assures the count values always indicate the last state of the particular state.
	enum { bldCountStart = 1,
		   updCountStart = 2 };

    typedef std::map<Core::TesterBus::HwStateUniqueId,HwDesiredState*> DesiredStates;
    typedef std::map<Core::TesterBus::HwStateUniqueId,HwStateItem*> LoadedStates;
    class HSIRoot {
        Cosmos::Mutex _myMu;
        Core::TesterBus::HwStateUniqueId _idCount;
        DesiredStates _desiredStates;
        LoadedStates  _loadedStates;

        HSIRoot(): _idCount(0) {} 
        ~HSIRoot() {}
    public:
        static HSIRoot &get() {
            static HSIRoot *self(new HSIRoot); // Compiler assures one time threadsafe instantiation
            return *self;
        }

        Cosmos::Mutex         &getMu() { return _myMu; }
        DesiredStates &desiredStates() { return _desiredStates; }
        LoadedStates   &loadedStates() { return _loadedStates; }

        Core::TesterBus::HwStateUniqueId &idCount() { return _idCount; }
        
        HSIRoot(const HSIRoot&) = delete; // No copy.
        HSIRoot &operator=(const HSIRoot&) = delete; // No assignment.
    };
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
// HwDesiredState starts out invalid(needsValidation()==true). This object is for ITA::HwCaches
//  to subclass from. HwCaches are expected to implement full update/rebuild support.
HwDesiredState::HwDesiredState(const Cosmos::KeyNameToken &t):
	_key(t), _buildCount(bldCountStart), _updateCount(updCountStart)
{
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	_uniqueId = ++mgr.idCount();
	mgr.desiredStates().insert(DesiredStates::value_type(_uniqueId,this));
}

HwDesiredState::~HwDesiredState()
{
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	mgr.desiredStates().erase(_uniqueId);
}

//-------------------------------------------------------------------------------------------
bool HwDesiredState::doesExist(Core::TesterBus::HwStateUniqueId uid)
{
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	return mgr.desiredStates().find(uid) != mgr.desiredStates().end();
}

bool HwDesiredState::doesExist(const Core::TesterBus::HwStateUniqueIdSet &s)
{
	if (s.empty()) return false;
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	DesiredStates::iterator const &eend(mgr.desiredStates().end());
	HwStateUniqueIdSet::const_iterator const &iend(s.end()); 
	for(HwStateUniqueIdSet::const_iterator iitr(s.begin()); iitr != iend; ++iitr)
		if (mgr.desiredStates().find(iitr->first) == eend) return false;
	return true; // All uid exist, so the set exists.
}

unsigned int HwDesiredState::getNumStates(bool existing)
{
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	return existing ? mgr.desiredStates().size() : (unsigned int) mgr.idCount();
}

void HwDesiredState::displayExistingStates(std::ostream &ostr)
{
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	ostr << "HwDesired info: created="<<mgr.idCount()<<", existing="<<mgr.desiredStates().size()<<std::endl;
	for(DesiredStates::iterator itr(mgr.desiredStates().begin()); itr != mgr.desiredStates().end(); ++itr) {
		HwDesiredState *sPtr(itr->second);
		ostr<<" "<<sPtr->getKeyName()<<": "<<*sPtr<<std::endl;
	}
}

void HwDesiredState::getExistingStateSet(Core::TesterBus::HwStateUniqueIdSet &cset)
{
	cset.clear();
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	DesiredStates::iterator const &end(mgr.desiredStates().end());
	for(DesiredStates::iterator itr(mgr.desiredStates().begin()); itr != end; ++itr)
		cset += itr->second;
}

const HwDesiredState *HwDesiredState::getDesiredState(Core::TesterBus::HwStateUniqueId uid)
{
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	DesiredStates::iterator itr(mgr.desiredStates().find(uid));
	if (itr != mgr.desiredStates().end()) return itr->second;
	return 0;
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
// HwStateItem start out as valid(!needsValidation()), It nothing changes the updateCount it stays valid.
//  However is the updateCount mechanism is used the object must handle rebuilding itself.
HwStateItem::HwStateItem(const Cosmos::KeyNameToken &t, HwDesiredState *p, bool isSiteAware):
	_key(t), _buildCount(updCountStart), _updateCount(updCountStart), _parent(p), _siteAware(isSiteAware)
{
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	_uniqueId = ++mgr.idCount();
	mgr.loadedStates().insert(LoadedStates::value_type(_uniqueId,this));
}

HwStateItem::~HwStateItem()
{
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	mgr.loadedStates().erase(_uniqueId);
}

//-------------------------------------------------------------------------------------------
bool HwStateItem::doesExist(Core::TesterBus::HwStateUniqueId uid)
{
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	return mgr.loadedStates().find(uid) != mgr.loadedStates().end();
}

bool HwStateItem::doesExist(const Core::TesterBus::HwStateUniqueIdSet &s)
{
	if (s.empty()) return false;
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	LoadedStates::iterator const &eend(mgr.loadedStates().end());
	HwStateUniqueIdSet::const_iterator const &iend(s.end()); 
	for(HwStateUniqueIdSet::const_iterator iitr(s.begin()); iitr != iend; ++iitr)
		if (mgr.loadedStates().find(iitr->first) == eend) return false;
	return true; // All uid exist, so the set exists.
}

unsigned int HwStateItem::getNumHwStates(bool existing)
{
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	return existing ? mgr.loadedStates().size() : (unsigned int) mgr.idCount();
}

void HwStateItem::displayExistingHwStates(std::ostream &ostr)
{
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	ostr << "HwState info: created="<<mgr.idCount()<<", existing="<<mgr.loadedStates().size()<<std::endl;
	for(LoadedStates::iterator itr(mgr.loadedStates().begin()); itr != mgr.loadedStates().end(); ++itr) {
		HwStateItem *sPtr(itr->second);
		ostr<<" "<<sPtr->getKeyName()<<": "<<*sPtr<<std::endl;
	}
}

void HwStateItem::getExistingHwStateSet(Core::TesterBus::HwStateUniqueIdSet &cset)
{
	cset.clear();
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	LoadedStates::iterator const &end(mgr.loadedStates().end());
	for(LoadedStates::iterator itr(mgr.loadedStates().begin()); itr != end; ++itr)
		cset += itr->second;
}

const HwStateItem *HwStateItem::getHwState(Core::TesterBus::HwStateUniqueId uid)
{
    HSIRoot &mgr(HSIRoot::get());
	Cosmos::Mutex::Lock lock(mgr.getMu());
	LoadedStates::iterator itr(mgr.loadedStates().find(uid));
	if (itr != mgr.loadedStates().end()) return itr->second;
	return 0;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// Print out what we know about ourself,  subclasses can add to this.
void HwDesiredState::print(std::ostream &ostr) const {
	ostr<< "Desired:"<<getKeyName()<<"["<<getUniqueId()
		<<"], ref="<<getRefCount()
		<<", upd="<<getUpdateCount()
		<<", bld="<<getBuildCount();
	int memSize = sizeof(this); // Need something that picks up parentClass size, not sure this does.
	if (memSize > 0) // Only valid in debug builds typically.
		ostr<<", memSize="<<memSize;
}
void HwDesiredState::display(std::ostream &ostr, bool, const std::string &offs) const {
	ostr<<offs<<getKeyName()<<": "<<*this<<std::endl;
}

void HwStateItem::print(std::ostream &ostr) const {
	ostr<< "HwItem:"<<getKeyName()<<"["<<getUniqueId();
	if (_parent.valid())
		ostr<< "], Par["<<_parent->getUniqueId();
	ostr<<"], ref="<<getRefCount()
		<<", upd="<<getUpdateCount()
		<<", bld="<<getBuildCount();
	int memSize = sizeof(this); // Need something that picks up parentClass size, not sure this does.
	if (memSize > 0) // Only valid in debug builds typically.
		ostr<<", memSize="<<memSize;
}
void HwStateItem::display(std::ostream &ostr, bool, const std::string &offs) const {
	ostr<<offs<<getKeyName()<<": "<<*this<<std::endl;
}

void HwDesiredStateHwImage::print(std::ostream &ostr) const {
	ostr<< "Item["<<getUniqueId()<< "], Contained::"<<*_parent;
}

void Core::TesterBus::InstrumentStorage::print(std::ostream &ostr) const {
	ostr<< "IStr["<<this
		<<"], ref="<<getRefCount();
}
void Core::TesterBus::InstrumentStorage::display(std::ostream &ostr, bool, const std::string &offs) const {
	ostr<<offs<<getKeyName()<<": "<<*this<<std::endl;
}

namespace LTXC { namespace Core { namespace TesterBus {
	std::ostream &operator<<(std::ostream &ostr, const HwDesiredState &rhs) {
		// Print using virtual base-class method so sub-classes can augment the output.
		rhs.print(ostr);
		return ostr;
	}
	std::ostream &operator<<(std::ostream &ostr, const HwStateItem &rhs) {
		// Print using virtual base-class method so sub-classes can augment the output.
		rhs.print(ostr);
		return ostr;
	}
	std::ostream &operator<<(std::ostream &ostr, const InstrumentStorage &rhs) {
		// Print using virtual base-class method so sub-classes can augment the output.
		rhs.print(ostr);
		return ostr;
	}
}}};

