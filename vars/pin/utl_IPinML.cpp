/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "utl_PinML.h" //dev/PinSupport.h" // 1st include to assure can build standalone
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/thread_support/Mutex.h"
#include <atomic>

/* ****************************** Unison ***************************************
 * utl_iPinML.cpp
 *
 * implementation for utl_iPinML 
 *                and utl_iPinMLIter
 *
 * Separates the utl_iPinML and iterator from the other pin object implementations
 * to facilitate a clean implementation using the TesterBus resource mechanics to
 * support a per-thread / mult-thread usage environment.
 *
 */

using namespace UTL;
using namespace LTXC;

namespace {
	// StartAutoGenPins is used in PinEnabled to allow dynamically allocated pins(UTL_AllocateDynamicPin) and 
	// single site GDT pins to override the SetPinFilter list.  Otherwise if these pins are created within the 
	// scope of a SetPinFilter they would be automatically disabled.

	const int _startAutoGenPins = utl_GetFirstResourcePgid();
	const utl_IPinML _nullIPinML;
    const utl_PinSRec *_nullPinSRec(&utl_PinSRec::NullPinSRec());
	const Core::ResourceItem *_nullRsrcItem(&Core::ResourceManager::Reference().getNullResourceItem());

	Cosmos::Mutex _fileMutex(true); // Allow recursive locking. 
	std::vector<utl_IPinML> _pinFilterStack;
    Core::Resource _sharedAdapterBoardRsrcs;
	Cosmos::BitMask _globalPinPgidFilter;
	unsigned int _pinFilterUpdate(2); // Update count starts at 2 to never match a 0/1 based utl_iPinML _bldCount.

    std::atomic<bool> _doRsrcActiveCheck(true);
    std::atomic<bool> _pinFilterSet(false);
    bool _hasRsrcSharedPins(false);

	void _updatePinEnables() {
        _pinFilterSet = false; // clear filter so local pin iteration can run.
		_pinFilterUpdate++;
        _globalPinPgidFilter = 0;	// Clear without memory compaction.
		if (!_pinFilterStack.empty()) {
			const utl_IPinML &pins(_pinFilterStack.back());
			if (pins.Valid()) {

				for(utl_IPinMLIter it1(pins.Begin(NO_SITES)); !it1.End(); ++it1) {
                    _globalPinPgidFilter += it1->GetPgid();
                }
                _pinFilterSet = true;
			}
		}
        _doRsrcActiveCheck = !(_hasRsrcSharedPins | _pinFilterSet);
	}

	inline bool _checkGlobalPinEnableState(int pinPgid) {
        if (!_pinFilterSet || (pinPgid >= _startAutoGenPins)) return true;
        Cosmos::Mutex::Lock lockit(_fileMutex);
        return _globalPinPgidFilter[pinPgid];
	}
}

//-------------------------------------------------------------------------------------
// utl_IPinML static filter method interface.
//-------------------------------------------------------------------------------------
void utl_IPinML::SetPinFilter(const utl_IPinML &pfilter)
{
    if (pfilter.Valid()) {
		Cosmos::Mutex::Lock lock(_fileMutex);		
		_pinFilterStack.push_back(pfilter);
		_updatePinEnables();
    }
}

void utl_IPinML::UnsetFilter(bool ClearAll)
{
	Cosmos::Mutex::Lock lock(_fileMutex);
    if (ClearAll)
		_pinFilterStack.clear();
	else if (!_pinFilterStack.empty())
		_pinFilterStack.pop_back();

	_updatePinEnables();
}

const utl_IPinML &utl_IPinML::NullIPinML()
{
	return _nullIPinML;
}

//-------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------
// utl_IPinML class construction / management operations:
utl_IPinML::utl_IPinML():
	Cache(NULL), _bldCount(0), _tbRsrcFiltered(false), _isInternal(false)
{
}

utl_IPinML::utl_IPinML(const utl_IPinML &rhs):
	Cache(rhs.Cache), Filter(rhs.Filter), _activeRsrc(rhs._activeRsrc), _bldCount(rhs._bldCount),
	_tbRsrcFiltered(rhs._tbRsrcFiltered), _isInternal(false) // Copies loose internal setting.
{
	if (Cache)
		Cache->incRefCount();
}

utl_IPinML::~utl_IPinML()
{
	if (Cache && !_isInternal)
		Cache->destroy();

    Cache = 0;
}

utl_IPinML &utl_IPinML::operator = (const utl_IPinML &rhs)
{
	if (this != &rhs) {
		if (Cache) {
			if (_isInternal)  { // InternalIPinML assignment not legal.
				UTL_ReportError(UTL_ERR_INTERNAL,"Internal IPinML assignment illegal");
				return *this;
			}
			Cache->destroy();
		}
		Cache       = rhs.Cache;
		if (Cache) Cache->incRefCount();
		Filter      = rhs.Filter;
		_activeRsrc = rhs._activeRsrc;
		_bldCount   = rhs._bldCount;
		_tbRsrcFiltered = rhs._tbRsrcFiltered;
	}
	return *this;
}

//---------------------------
void utl_IPinML::SetInternal(utl_PinDriverCache &cache, const utl_HWAttr &filter)
{
	if ((Cache != 0) && (Cache != &cache)) // InternalIPinML re-assignment not legal.
		UTL_ReportError(UTL_ERR_INTERNAL,"Internal IPinML reassignment illegal");

	Cache  = &cache;
	Filter = filter;
	_isInternal = true;
	_bldCount   = 0;
	if (Filter.empty()) _activeRsrc = Core::ResourceManager::Reference().getNullResourceItem();
	else _rebuildActiveResource(true);
}

//-------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------
// Basic const geter's
bool utl_IPinML::Valid() const
{
    return (Cache != NULL) && (Cache ->GetParent() != NULL);
} 

const utl_PinDriverCache *utl_IPinML::GetCache() const
{
	return Cache;
}

const utl_HWAttr utl_IPinML::GetHWTypes() const
{
	return Filter;
}

const LTXC::Core::Resource &utl_IPinML::GetFilteredTesterBusResource() const
{
	if (Cache && !_isInternal) // Never let internal PinML active resource get filtered.
		_rebuildActiveResource(Cache->RebuildIfNeeded());

	return _activeRsrc;
}

const LTXC::Core::ResourceId &utl_IPinML::GetInternalTesterBusResourceId() const
{
    if (Cache != NULL)
        return Cache->GetTesterBusResourceId();

    return Core::ResourceManager::Reference().getNullResourceItem();
}

const utl_PinSRec utl_IPinML::GetPinRec(SITE site, int index) const
{
    if ((Cache != NULL) && 
        (site  >= SITE_1) && (site  <= Cache ->GetNumSites()) && 
        (index >=      0) && (index <  Cache ->GetNumPins()))
        return Cache -> GetPinRec(site, index);

    utl_PinSRec ret;
    ret.Set(-1, index, -1, site);
    return ret;
}

const utl_PinSRec utl_IPinML::GetFilteredPinRec(SITE site, int index) const
{
    utl_PinSRec ret;
    if ((Cache != NULL) && 
        (site  >= SITE_1) && (site <= Cache ->GetNumSites()) && 
        (index >=      0) && (index < Cache ->GetNumPins())) {

        ret = Cache -> GetPinRec(site, index);

        if (IsActive(ret, false)) return ret;

        ret.SetInvalid();
        return ret;
    }

    ret.Set(-1, index, -1, site);
    return ret;
}

int utl_IPinML::GetNumPins() const
{
    if (Cache != NULL)
        return Cache -> GetNumPins();

    return 0;
}

int utl_IPinML::GetNumSites() const
{
    if (Cache != NULL)
        return Cache -> GetNumSites();

    return 0;
}

int utl_IPinML::GetNumSRecs() const
{
    if (Cache != NULL)
        return Cache -> GetNumRecs();

    return 0;
}

const utl_HWAttr utl_IPinML::GetAllTypes() const
{
    if (Cache != NULL)
        return Cache -> GetAllTypes();

    return utl_HWAttr();
}

const utl_HWAttr utl_IPinML::GetValidationTypes(int pin_index) const
{
    if (Cache != NULL)
        return Cache -> GetValidationTypes(pin_index);

    return utl_HWAttr();
}

const utl_HWAttr utl_IPinML::GetHWTypes(SITE site) const
{
    if (Cache != NULL)
        return Cache -> GetHWTypes(site);

    return utl_HWAttr();
}

const utl_HWAttr utl_IPinML::GetHWTypes(int pin_index) const
{
    if (Cache != NULL)
        return Cache -> GetHWTypes(pin_index);

    return utl_HWAttr();
}

int utl_IPinML::GetPgid() const
{
    return (Cache != NULL) ? Cache -> GetPgid() : -1;
}

//----------------------------------------------------------------------------
// equality operators.
bool utl_IPinML::operator == (const utl_IPinML &rhs) const
{
	return ((Cache == rhs.Cache) && (Filter == rhs.Filter)) ? true : false;
}

bool utl_IPinML::operator != (const utl_IPinML &rhs) const
{
	return ((Cache != rhs.Cache) || (Filter != rhs.Filter)) ? true : false;
}

bool utl_IPinML::operator < (const utl_IPinML &rhs) const
{
    if ((Cache != NULL) && (rhs.Cache != NULL)) {
		const utl_PinML *lhc =     Cache ->GetParent();
		const utl_PinML *rhc = rhs.Cache ->GetParent();
		if ((lhc != NULL) && (rhc != NULL))
			return (*lhc) < (*rhc);
    }
    return false;
}

bool utl_IPinML::operator <= (const utl_IPinML &rhs) const
{
    if ((Cache != NULL) && (rhs.Cache != NULL)) {
		const utl_PinML *lhc = Cache     ->GetParent();
		const utl_PinML *rhc = rhs.Cache ->GetParent();
		if ((lhc != NULL) && (rhc != NULL))
			return (*lhc) <= (*rhc);
    }
    return false;
}

bool utl_IPinML::operator > (const utl_IPinML &rhs) const
{
    if ((Cache != NULL) && (rhs.Cache != NULL)) {
		const utl_PinML *lhc = Cache     ->GetParent();
		const utl_PinML *rhc = rhs.Cache ->GetParent();
		if ((lhc != NULL) && (rhc != NULL))
			return (*lhc) > (*rhc);
    }
    return false;
}

bool utl_IPinML::operator >= (const utl_IPinML &rhs) const
{
    if ((Cache != NULL) && (rhs.Cache != NULL)) {
		const utl_PinML *lhc = Cache     ->GetParent();
		const utl_PinML *rhc = rhs.Cache ->GetParent();
		if ((lhc != NULL) && (rhc != NULL))
			return (*lhc) >= (*rhc);
    }
    return false;
}

bool utl_IPinML::HasIntersection (const utl_IPinML &rhs) const
{
    if ((Cache != NULL) && (rhs.Cache != NULL)) {
		const utl_PinML *lhc = Cache     ->GetParent();
		const utl_PinML *rhc = rhs.Cache ->GetParent();
		if ((lhc != NULL) && (rhc != NULL))
            return lhc->HasIntersection(*rhc);
    }
    return false;
}

//------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------
// Filter update methods, double check so internal IPinML never gets filtered.
//  This should be impossible because the internal IPinML is always const outside of the cache.

void utl_IPinML::SetFilter(const utl_HWAttr &filter)
{
	if (Cache && !_isInternal) { // Never let internal PinML get filtered.
		Filter = filter;
		_rebuildActiveResource(true); // Reset active resource, looses prior Core::Resource filter.
	}
}

/// This method is used to remove any PinM assigned to a NULL PinType (no connect). The
/// NULL PinType pins are automatically removed when the utl_IPinML is passed to the
/// property but not when the utl_IPinML is fetched from UTL_GetInternalPinML.
void utl_IPinML::DisableInvalidPins()
{
	if (Cache && !_isInternal) { // Never let internal PinML get filtered.
		Filter.DisableInvalidPins();
		_rebuildActiveResource(true); // Reset active resource, looses prior Core::Resource filter.
	}
}

/// This method is used to enable any PinM assigned to a NULL PinType (no connect).
void utl_IPinML::EnableInvalidPins()
{
	if (Cache && !_isInternal) { // Never let internal PinML get filtered.
		Filter.EnableInvalidPins();
		_rebuildActiveResource(true); // Reset active resource, looses prior Core::Resource filter.
	}
}

// *************************************************
// ** iPinML filter order presidence design:
// **  3 levels of filtering.
// **  1= top-level: global static, used from main Unison control flow prior to any threading.
// **       This is the utl_iPinML::SetPinFilter, UnsetFilter interface.
// **       When changed, wipes out the TesterBus Resource filter.
// **  2= HWAttr-objectLocal: used from the upper property/idriver levels for instrument type selection.
// **       This is the utl_iPinML::SetFilter,DisableInvalidPins,EnableInvalidPins
// **       When changed, wipes out the TesterBus Resource filter.
// **  3= TesterBus Resource: used from the lower property/idriver levels for instrument sub-sectioning.
// **       This is the utl_iPinML::FilterToTesterBusRsrc
void utl_IPinML::FilterToTesterBusRsrc(const LTXC::Core::Resource &filter)
{
	if (Cache && !_isInternal) {// Never let internal PinML active resource get filtered.
		Filter.DisableInvalidPins(); // ResourceFiltering disables invalid pin access.
		_rebuildActiveResource(true);
		_activeRsrc &= filter;
		_tbRsrcFiltered = true;
	}
}

//Static method    
void utl_IPinML::HasRsrcSharedPins(const Core::ResourceId &shareGrp)
{
	Cosmos::Mutex::Lock lock(_fileMutex);
    _sharedAdapterBoardRsrcs = shareGrp;
    _hasRsrcSharedPins = !_sharedAdapterBoardRsrcs.empty();
    _doRsrcActiveCheck = !(_hasRsrcSharedPins | _pinFilterSet);
}

bool utl_IPinML::IsActive(const utl_PinSRec &psRec, bool applySite) const
{
	if ((!applySite || utl_Sites::ValidActiveSite(psRec.GetSite())) &&
        (_tbRsrcFiltered ? _activeRsrc.contains(psRec.GetTesterBusResourceItem()) 
         : Filter.Contains(psRec.GetHardwareType()))) {

        return _checkGlobalPinEnableState(psRec.GetPgid());
    }
	return false;
}

bool utl_IPinML::IsRsrcFiltered() const
{
	return _tbRsrcFiltered;
}
    
void utl_IPinML::_rebuildActiveResource(bool force) const
{
	if (force) _bldCount = 0;

    if (!_pinFilterSet) {
        if (_bldCount != 1) {
            _tbRsrcFiltered = false; // Loose tbRsrc filtering.
            _activeRsrc  = Cache->GetTesterBusResourceId();
            _activeRsrc &= Filter.getTesterBusResource();
            _bldCount = 1; // Special case for local filtering only.
        }
    }
    else {
        Cosmos::Mutex::Lock lockit(_fileMutex);
        int matchCount(_pinFilterSet ? _pinFilterUpdate : 1);
        if (_bldCount != matchCount) {
            _bldCount = matchCount; // Set count so not done unless needed.
            _tbRsrcFiltered = false; // Loose tbRsrc filtering.
            _activeRsrc  = Cache->GetTesterBusResourceId();
            _activeRsrc &= Filter.getTesterBusResource();
            if (matchCount > 1) // Pin Filter changes overlay local filtering.
                _activeRsrc &= _pinFilterStack.back().GetFilteredTesterBusResource();
        }
    }
}

//--------------------------------------------------------------
std::ostream &operator<<(std::ostream &ostr, const utl_IPinML &rhs)
{
#ifdef skipit
  int count = 0;
  for(utl_IPinMLIter pi(pins.Begin()); !pi.End(); ++pi) {
	  const utl_PinSRec &psr(*pi);
	  count++;
	  ostr<<"valid: "<<psr.Valid()
		  <<"resource: "<<psr.GetResource()
		  <<"site: "    <<psr.GetSite()
		  <<"pinIndex: "<<psr.GetPinIndex()
		  <<"hwType: "  <<psr.GetHardwareType()
	  instance = psr.GetInstance();
	  slot = psr.GetBoardSlot();
	  boardChannel = psr.GetBoardChannel();
	  pgid = psr.GetPgid();
	  pinIndex = psr.GetPinIndex();
	  site = psr.GetSite();
	  "%d, site: %d, resource: %d, hwType: %d, instance: %d, slot: %d, boardChannel: %d, pgid: %d, pinIndex: %d \n", valid, site, resource, hwType, instance, slot, boardChannel, pgid, pinIndex );a
	}
  
  int numPins;
  bool filterSet;
  pgid = pins.GetPgid();
  numPins = pins.GetNumPins();
  filterSet = pins.IsFilterSet();
  printf("group; pgid: %d, numPins: %d, filterSet: %d \n", pgid, numPins, filterSet);

  printf("pinEnabled; ");
  for (int i=0; i < (numPins * 4); i++) {
	printf("%d", pins.PinEnabled(i));
	if (!((i+1) % 4)){
	  printf("-");
   }
#endif

return ostr;
}

//------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------
// Iteration access methods.
//	enum RedMode { Keep,	///< Keep redundant resources in the PinML
//				   Remove	///< Remove redundant resources in the PinML
utl_IPinMLIter utl_IPinML::Begin(RedMode rmod) const
{
    if (!Cache) 
		return utl_IPinMLIter();

	_rebuildActiveResource(false);
	return utl_IPinMLIter(*this, rmod, utl_IPinMLIter::ITER_FULL, UTL::SITE_1, 0, true);
}

utl_IPinMLIter utl_IPinML::Begin(SITE site, RedMode rmod) const
{
    if (!Cache) 
		return utl_IPinMLIter();

	_rebuildActiveResource(false);
	return utl_IPinMLIter(*this, rmod, utl_IPinMLIter::ITER_BYSITE, site, 0, true);
}

utl_IPinMLIter utl_IPinML::Begin(int pin_index, RedMode rmod) const
{
    if (!Cache) 
		return utl_IPinMLIter();

	_rebuildActiveResource(false);
	return utl_IPinMLIter(*this, rmod, utl_IPinMLIter::ITER_BYINDEX, UTL::SITE_1, pin_index, true);
}

utl_IPinMLIter utl_IPinML::RBegin(RedMode rmod) const
{
    if (!Cache) 
		return utl_IPinMLIter();

	_rebuildActiveResource(false);
	return utl_IPinMLIter(*this, rmod, utl_IPinMLIter::ITER_FULL, UTL::SITE_1, 0, false);
}

utl_IPinMLIter utl_IPinML::RBegin(SITE site, RedMode rmod) const
{
    if (!Cache) 
		return utl_IPinMLIter();

	_rebuildActiveResource(false);
	return utl_IPinMLIter(*this, rmod, utl_IPinMLIter::ITER_BYSITE, site, 0, false);
}

utl_IPinMLIter utl_IPinML::RBegin(int pin_index, RedMode rmod) const
{
    if (!Cache) 
		return utl_IPinMLIter();

	_rebuildActiveResource(false);
	return utl_IPinMLIter(*this, rmod, utl_IPinMLIter::ITER_BYINDEX, UTL::SITE_1, pin_index, false);
}

//--------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
// utl_IPinMLIter empty constructor,  can only be assigned or copied from another iter.
utl_IPinMLIter::utl_IPinMLIter() : 
	Ptr(_nullPinSRec), Start(_nullPinSRec), Last(_nullPinSRec), 
	_parent(&utl_IPinML::NullIPinML()), _iterType(ITER_FULL), _stepSize(1), _redundancyMask(0)
{
}

// copy constructor.
utl_IPinMLIter::utl_IPinMLIter(const utl_IPinMLIter &rhs): 
	Ptr(rhs.Ptr), Start(rhs.Start), Last(rhs.Last),
	_parent(rhs._parent), _iterType(rhs._iterType), _stepSize(rhs._stepSize),
    _redundancyMask(0)
{
	if (rhs._redundancyMask != 0)
		_redundancyMask = new Cosmos::BitMask(*rhs._redundancyMask);
}

// assignment(copy) constructor.
utl_IPinMLIter &utl_IPinMLIter::operator = (const utl_IPinMLIter &rhs)
{
	if (this != &rhs) {
		Ptr   = rhs.Ptr;
		Start = rhs.Start;
		Last  = rhs.Last;

		_parent   = rhs._parent;
		_iterType = rhs._iterType;
		_stepSize = rhs._stepSize;

		if (rhs._redundancyMask) { // Take copy of redmask.
			if (!_redundancyMask) _redundancyMask = new Cosmos::BitMask;
			*_redundancyMask = *rhs._redundancyMask;
		}
		else if (_redundancyMask) {
			delete _redundancyMask; // Delete existing mask and disable checking.
			_redundancyMask = 0;
		}
	}
	return *this;
}

// Main constructor only accessable from IPinML, taking a copy of the internal data at the time of creation.
utl_IPinMLIter::utl_IPinMLIter(const utl_IPinML &p, utl_IPinML::RedMode rm, enum iterMode im, 
							   UTL::SITE site, int idx, bool forwardIter):
	Ptr(_nullPinSRec), Start(_nullPinSRec), Last(_nullPinSRec), 
	_parent(&p), _iterType(im), _stepSize(1), _redundancyMask(0)
{
	const utl_PinDriverCache *cache(_parent->GetCache());
        if (cache != 0 && (cache->GetNumRecs() > 0)) {
		if (site == UTL::NO_SITES) {
			site = UTL::SITE_1;
			if (_iterType == ITER_BYSITE)
				_iterType = ITER_BYPIN;
		}

		switch(_iterType) {
		case ITER_BYSITE:
			if (!utl_Sites::ValidActiveSite(site)) 
				return; // Leave at done default setup.

			Start = &cache->GetPinRec(site,0); // Set to starting site.
			Last  = Start + ((cache->GetNumPins()-1) * cache->GetNumSites());
			_stepSize = cache->GetNumSites();
			break;
			
		case ITER_BYINDEX:
			if ((idx < 0) || (idx >= cache->GetNumPins())) 
				return; // Leave at done default setup.

			Start = &cache ->GetPinRec(UTL::SITE_1, idx);
			Last  = Start + (cache->GetNumSites()-1);
			break;

		default:
			Start = &cache ->GetPinRec(UTL::SITE_1, 0); // Reference first/last element.
			Last  = Start + (cache->GetNumRecs()-1);
			break;
		}
		if ((rm == utl_IPinML::Remove) && cache->HasRedundantRes())
			_redundancyMask = new Cosmos::BitMask; // Remove duplicates only if asked and the group has redundant resources

		// Initialize to begining of iteration.  Inside is sites, outside is pins.
		if (forwardIter) {
			Ptr = Start;
			while (Ptr <= Last) { // advance to next pin until non filtered Rec is found
                const utl_PinSRec &psRec(*Ptr);
                if (_parent->IsActive(psRec, true)) { // Found initial position.
                    if (_redundancyMask) // For redundancy, remember we have selected this UTL_resource.
                        (*_redundancyMask) += psRec.GetResource();
                    return; 
                }
				Ptr += _stepSize;
			}
		}
		else {					// Reverse iterator.
			Ptr = Last;
			while (Ptr >= Start) { // decrement until non filtered Rec is found
                const utl_PinSRec &psRec(*Ptr);
                if (_parent->IsActive(psRec, true)) { // Found initial position.
                    if (_redundancyMask) // For redundancy, remember we have selected this UTL_resource.
                        (*_redundancyMask) += psRec.GetResource();
                    return; 
                }
				Ptr -= _stepSize;
			}
		}
		Ptr = _nullPinSRec; // Start position not found, set to an empty iterator.
	}
}

utl_IPinMLIter::~utl_IPinMLIter()
{
	if (_redundancyMask)
		delete _redundancyMask;
}

//--------------------------------------------------------------------------------------------------
// Our iteration methods (increment and decrement).

utl_IPinMLIter &utl_IPinMLIter::operator ++()
{
    if (Ptr == _nullPinSRec) return *this; // Iteration already done.
#ifdef DEBUG // This is internal usage issue. Limit check to debug builds due to performance impact.
    if (!_parent->GetCache())
        COSMOS_THROW(Cosmos::RuntimeError, "IPinMLIter:inc(++)  Usage error, parent IPinML disappeared", 
                     "Parent IPinML lifetime must be longer than any usage by a IPinMLIter");
#endif // DEBUG
    if (Ptr < Last) {
		if (_iterType == ITER_BYPIN) {
			int nSites(_parent->GetNumSites());
			Ptr = Start + (((Ptr - Start) / nSites) * nSites) + nSites - 1;
		}

		while (Ptr < Last) {
			Ptr += _stepSize;
            const utl_PinSRec &psRec(*Ptr);
            if (_parent->IsActive(psRec, true)) {
                if (!_redundancyMask) return *this; // Return next selection.
                else if (!(*_redundancyMask)[psRec.GetResource()]) { // Not redundant.
                    (*_redundancyMask) += psRec.GetResource(); // Remember we have selected this UTL_resource.
                    return *this; // Return next selection.
                }
            }
		}
    }
	Ptr = _nullPinSRec; // Set to done.
    return *this;
}

utl_IPinMLIter &utl_IPinMLIter::operator -- ()
{
    if (Ptr == _nullPinSRec) return *this; // Iteration already done.
#ifdef DEBUG // This is internal usage issue. Limit check to debug builds due to performance impact.
    if (!_parent->GetCache())
        COSMOS_THROW(Cosmos::RuntimeError, "IPinMLIter:dec(--)  Usage error, parent IPinML disappeared", 
                     "Parent IPinML lifetime must be longer than any usage by a IPinMLIter");
#endif // DEBUG
    if (Ptr > Start) {
		if (_iterType == ITER_BYPIN) {
			int nSites(_parent->GetNumSites());
			Ptr = Start + (((Ptr - Start) / nSites) * nSites);
		}

		while (Ptr > Start) {
			Ptr -= _stepSize;
            const utl_PinSRec &psRec(*Ptr);
            if (_parent->IsActive(psRec, true)) {
                if (!_redundancyMask) return *this; // Return next selection.
                else if (!(*_redundancyMask)[psRec.GetResource()]) { // Not redundant.
                    (*_redundancyMask) += psRec.GetResource(); // Remember we have selected this UTL_resource.
                    return *this; // Return next selection.
                }
            }
		}
	}
	Ptr = _nullPinSRec; // Set to done.
    return *this;
}

//-----------------------------------------------------------------------------------------
int utl_IPinMLIter::GetNumPins() const
{
    return _parent->GetNumPins();
}

bool utl_IPinMLIter::atEnd() const
{
	return Ptr == _nullPinSRec;
}

//-----------------------------------------------------------------------------------------
