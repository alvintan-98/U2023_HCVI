/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <vector>
#include <UTLPatternSupport.h>
#include "include/dev/PinSupport.h"
#include <PatternGroup.hxx>

#if !defined(STAND_ALONE)
#include "UTL_GenBurstExec.h"
#else
#endif

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLDigitalSlice class - Class to uniquely identifying the pattern slice for one
// of the digital support object (UTLPatternSupport, UTLBurstExecSupport,
// UTLBurstLoaderSupport, UTLWFCompilerSupport).
// ---------------------------------------------------------------------------

/// @brief %Digital Slice class - Extended digital support functionality
/// @par
/// The UTLDigitalSlice class is used to uniquely identifying the pattern slices
/// for the digital support object (UTLPatternSupport, UTLBurstExecSupport,
/// UTLBurstLoaderSupport, UTLWFCompilerSupport).
/// Valid domain_id are >= 0 (+ve number, e.g., 0, 1, 5, ...).
/// Valid dataRatio are >= 1 (+ve number, e.g., 1, 2, 4, 8, ...).
/// @par Example
/// @code
/// void my_burst_object_task(const int burstId)
/// {
///     UTLBurstExecSupport BES(burstId);
///     UTLDigitalSliceIter iter = BES.GetDigitalSliceIter();
///     for (iter.Begin(); !iter.End(); ++iter) {
///         // Use the iter to get digital slice information
///         int soc = BES.GetStopOnCount(*iter);
///         ...
///         // OR create instance of the UTLDigitalSlice for passing to support methods
///         UTLDigitalSlice DS = (*iter);
///         int domain = DS.GetDomainId();
///         int dataRatio  = DS.GetDataRatio();
///         int soc = BES.GetStopOnCount(UTLDigitalSlice(domain, dataRatio));
///         ...
///     }
/// }
/// @endcode


/// @par
/// Default constructor.
/// Useful for creating array of digital slice context objects. They will all have domainId = 0, dataRatio = 1 by default.
/// For normal usage, use the constructor with domain and data ratio.
UTLDigitalSlice::
UTLDigitalSlice() :
    _domainId(0),
    _dataRatio(1)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

/// @par
/// This method return domain name of current digital slice.
/// Returns UTL_VOID, for DomainId = 0 or any invalid domainId.
UTL::StringS UTLDigitalSlice::
GetDomainName() const
{
    UTL::StringS domain_name;
    UTL_PSBurstManager *gen_setup = UTL_BurstManager::instance() -> GetActivePatSetup();
    const EVO_PatSetup *setup = (gen_setup != NULL) ? gen_setup -> GetPatSetup() : NULL;
    const EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
    if (clock != NULL) {
        int domainIdx = clock -> FindDomainIndex(_domainId);
        if (domainIdx >= 0)
            return setup -> GetDomainName(domainIdx);
    }
    return domain_name;
}

#endif // !defined(STAND_ALONE)

/// @par
/// This method returns the domain index of the active PatternSetup
/// for this Domain.
int UTLDigitalSlice::
GetDomainIndex() const
{
#if !defined(STAND_ALONE)
    UTL_PSBurstManager *gen_setup = UTL_BurstManager::instance() -> GetActivePatSetup();
    const EVO_PatSetup *setup = (gen_setup != NULL) ? gen_setup -> GetPatSetup() : NULL;
    const EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
    if (clock != NULL) {
        int slice_index = clock -> FindSliceIndex(_domainId, _dataRatio);
        return clock -> GetDomainIndex(slice_index);
    }
#endif
    return 0;
}

/// @par
/// This method returns the data ratio index of the active PatternSetup
/// for this Domain and Data Ratio.
int UTLDigitalSlice::
GetDataRatioIndex() const
{
#if !defined(STAND_ALONE)
    UTL_PSBurstManager *gen_setup = UTL_BurstManager::instance() -> GetActivePatSetup();
    const EVO_PatSetup *setup = (gen_setup != NULL) ? gen_setup -> GetPatSetup() : NULL;
    const EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
    if (clock != NULL) {
        int slice_index = clock -> FindSliceIndex(_domainId, _dataRatio);
        return clock -> GetDataRatioIndex(slice_index);
    }
#endif
    return 0;
}

/// @par
/// This method returns the domain ratio of the active PatternSetup
/// for this Domain and DataRatio.
int UTLDigitalSlice::
GetDomainRatio() const
{
#if !defined(STAND_ALONE)
    UTL_PSBurstManager *gen_setup = UTL_BurstManager::instance() -> GetActivePatSetup();
    const EVO_PatSetup *setup = (gen_setup != NULL) ? gen_setup -> GetPatSetup() : NULL;
    const EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
    if (clock != NULL) {
        int slice_index = clock -> FindSliceIndex(_domainId, _dataRatio);
        return clock -> GetDomainRatio(slice_index);
    }
#endif
    return 1;
}

/// @par
/// This method returns the slice index of the active PatternSetup
/// for this Domain and Data Ratio (unfiltered index).
int UTLDigitalSlice::
GetSliceIndex() const
{
#if !defined(STAND_ALONE)
    UTL_PSBurstManager *gen_setup = UTL_BurstManager::instance() -> GetActivePatSetup();
    const EVO_PatSetup *setup = (gen_setup != NULL) ? gen_setup -> GetPatSetup() : NULL;
    const EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
    if (clock != NULL)
        return clock -> FindSliceIndex(_domainId, _dataRatio);
#endif
    return 0;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLDigitalSliceIter class - Iterator class for sequencing through all the
// pattern slices of given one of the digital support object (UTLPatternSupport,
// UTLBurstExecSupport, UTLBurstLoaderSupport, UTLWFCompilerSupport).
// The order will be for each domain then unique data ratio.
// Optionally it can be configured to sequence through a specified domain or
// digital type.
// ---------------------------------------------------------------------------

/// @brief %Domain, DataRatio (Digital Slice) iterator for the digital support objects - Extended digital support functionality
/// @par
/// The UTLDigitalSliceIter class is used to sequencing through all the pattern slices
/// of given one of the digital support object (UTLPatternSupport, UTLBurstExecSupport,
/// UTLBurstLoaderSupport, UTLWFCompilerSupport).
/// The order will be for each domain then unique data ratio.
/// Optionally it can be configured to sequence through a specified domain or digital type.
/// @par Example
/// @code
/// void my_burst_object_task(const int burstId)
/// {
///     UTLBurstExecSupport BES(burstId);
///     UTLDigitalSliceIter iter = BES.GetDigitalSliceIter();
///     for (iter.Begin(); !iter.End(); ++iter) {
///         // Use the iter to get digital slice information
///         int domain = (*iter).GetDomainId();
///         int dataRatio = (*iter).GetDataRatio();
///         ...
///         // OR use the iter by passing the UTLDigitalSlice to support methods
///         int soc = BES.GetStopOnCount(*iter);
///         ...
///     }
/// }
/// @endcode

/// @par
/// Default constructor.
/// Useful for creating array of iterators.
/// For normal usage, use the other constructors with support object as input parameter.
UTLDigitalSliceIter::
UTLDigitalSliceIter() :
    _NameSpaceId(-1),
    _NumDomains(0),
    _CurDomainIdx(-1),
    _NumDomainDataRatios(0),
#if defined(STAND_ALONE)
    _CurDomainDataRatioIdx(-1)
#else
    _CurDomainDataRatioIdx(-1),
    _HwFilter()
#endif

{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new digital slice context iterator to give domain identifier and data ratio for pattern support.
UTLDigitalSliceIter::
UTLDigitalSliceIter(const UTLPatternSupport& patSupport) :
    _NameSpaceId(-1),
    _NumDomains(0),
    _CurDomainIdx(-1),
    _NumDomainDataRatios(0),
#if defined(STAND_ALONE)
    _CurDomainDataRatioIdx(-1)
#else
    _CurDomainDataRatioIdx(-1),
    _HwFilter()
#endif

{
#if !defined(PHASE_EV_LIB)
    UTLPatternNamespaceSupport pgnamespace = patSupport.GetPatternNameSpace();
    _NameSpaceId = pgnamespace.GetID();

    _NumDomains = pgnamespace.GetNumDomains();
    _CurDomainIdx = 0;
    _NumDomainDataRatios = pgnamespace.GetNumDataRatio(_CurDomainIdx);
    _CurDomainDataRatioIdx = 0;
#endif
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new digital slice context iterator to give data ratio for source pattern variation support.
UTLDigitalSliceIter::
UTLDigitalSliceIter(const UTLSrcPatVarSupport& srcPatVarSupport) :
    _NameSpaceId(-1),
    _NumDomains(0),
    _CurDomainIdx(-1),
    _NumDomainDataRatios(0),
#if defined(STAND_ALONE)
    _CurDomainDataRatioIdx(-1)
#else
    _CurDomainDataRatioIdx(-1),
    _HwFilter()
#endif

{
#if !defined(PHASE_EV_LIB)
    UTLPatternNamespaceSupport pgnamespace = srcPatVarSupport.GetPatternNameSpace();
    _NameSpaceId = pgnamespace.GetID();

    _NumDomains = pgnamespace.GetNumDomains();
    _CurDomainIdx = 0;
    _NumDomainDataRatios = pgnamespace.GetNumDataRatio(_CurDomainIdx);
    _CurDomainDataRatioIdx = 0;
#endif
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new digital slice context iterator to give data ratio for the namespace support.
UTLDigitalSliceIter::
UTLDigitalSliceIter(const UTLPatternNamespaceSupport& nameSpaceSupport) :
    _NameSpaceId(nameSpaceSupport.GetID()),
    _NumDomains(0),
    _CurDomainIdx(-1),
    _NumDomainDataRatios(0),
#if defined(STAND_ALONE)
    _CurDomainDataRatioIdx(-1)
#else
    _CurDomainDataRatioIdx(-1),
    _HwFilter()
#endif

{
#if !defined(PHASE_EV_LIB)
    _NumDomains = nameSpaceSupport.GetNumDomains();
    _CurDomainIdx = 0;
    _NumDomainDataRatios = nameSpaceSupport.GetNumDataRatio(_CurDomainIdx);
    _CurDomainDataRatioIdx = 0;
#endif
}


#if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// Creates new digital slice context iterator to give domain identifier and data ratio for pattern burst loader support.
UTLDigitalSliceIter::
UTLDigitalSliceIter(const UTLBurstLoaderSupport& blSupport) :
    _NameSpaceId(-1),
    _NumDomains(0),
    _CurDomainIdx(-1),
    _NumDomainDataRatios(0),
    _CurDomainDataRatioIdx(-1),
    _HwFilter()

{
#if !defined(PHASE_EV_LIB)
    UTLPatternNamespaceSupport pgnamespace = blSupport.GetPatternNameSpace();
    _NameSpaceId = pgnamespace.GetID();

    _NumDomains = pgnamespace.GetNumDomains();
    _CurDomainIdx = 0;
    _NumDomainDataRatios = pgnamespace.GetNumDataRatio(_CurDomainIdx);
    _CurDomainDataRatioIdx = 0;
#endif
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new digital slice context iterator to give domain identifier and data ratio for pattern burst execution support.
UTLDigitalSliceIter::
UTLDigitalSliceIter(const UTLBurstExecSupport& beSupport):
    _NameSpaceId(-1),
    _NumDomains(0),
    _CurDomainIdx(-1),
    _NumDomainDataRatios(0),
    _CurDomainDataRatioIdx(-1),
    _HwFilter()

{
#if !defined(PHASE_EV_LIB)
    UTLPatternNamespaceSupport pgnamespace = beSupport.GetPatternNameSpace();
    _NameSpaceId = pgnamespace.GetID();

    _NumDomains = pgnamespace.GetNumDomains();
    _CurDomainIdx = 0;
    _NumDomainDataRatios = pgnamespace.GetNumDataRatio(_CurDomainIdx);
    _CurDomainDataRatioIdx = 0;
#endif
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new digital slice context iterator to give domain identifier and data ratio for waveform compile support.
UTLDigitalSliceIter::
UTLDigitalSliceIter(const UTLWFCompilerSupport& wfcSupport):
    _NameSpaceId(-1),
    _NumDomains(0),
    _CurDomainIdx(-1),
    _NumDomainDataRatios(0),
    _CurDomainDataRatioIdx(-1),
    _HwFilter()

{
#if !defined(PHASE_EV_LIB)
    UTLPatternNamespaceSupport pgnamespace = wfcSupport.GetPatternNameSpace();
    _NameSpaceId = pgnamespace.GetID();

    _NumDomains = pgnamespace.GetNumDomains();
    _CurDomainIdx = 0;
    _NumDomainDataRatios = pgnamespace.GetNumDataRatio(_CurDomainIdx);
    _CurDomainDataRatioIdx = 0;
#endif
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new digital slice context iterator to give domain identifier and data ratio for digital setup support.
UTLDigitalSliceIter::
UTLDigitalSliceIter(const UTLDigitalSetupSupport& dsSupport):
    _NameSpaceId(-1),
    _NumDomains(0),
    _CurDomainIdx(-1),
    _NumDomainDataRatios(0),
    _CurDomainDataRatioIdx(-1),
    _HwFilter()

{
#if !defined(PHASE_EV_LIB)
    UTLPatternNamespaceSupport pgnamespace = dsSupport.GetPatternNameSpace();
    _NameSpaceId = pgnamespace.GetID();

    _NumDomains = pgnamespace.GetNumDomains();
    _CurDomainIdx = 0;
    _NumDomainDataRatios = pgnamespace.GetNumDataRatio(_CurDomainIdx);
    _CurDomainDataRatioIdx = 0;
#endif
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// Copy constructor
UTLDigitalSliceIter::
UTLDigitalSliceIter(const UTLDigitalSliceIter& ot):
    _NameSpaceId(ot._NameSpaceId),
    _NumDomains(ot._NumDomains),
    _CurDomainIdx(ot._CurDomainIdx),
    _NumDomainDataRatios(ot._NumDomainDataRatios),
#if defined(STAND_ALONE)
    _CurDomainDataRatioIdx(ot._CurDomainDataRatioIdx)
#else
    _CurDomainDataRatioIdx(ot._CurDomainDataRatioIdx),
    _HwFilter(ot._HwFilter)
#endif
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Assignment operator
UTLDigitalSliceIter& UTLDigitalSliceIter::
operator=(const UTLDigitalSliceIter& ot)
{
    _NameSpaceId = ot._NameSpaceId;
    _NumDomains = ot._NumDomains;
    _CurDomainIdx = ot._CurDomainIdx;
    _NumDomainDataRatios = ot._NumDomainDataRatios;
    _CurDomainDataRatioIdx = ot._CurDomainDataRatioIdx;
#if !defined(STAND_ALONE)
    _HwFilter = ot._HwFilter;
#endif // !defined(STAND_ALONE)
    return *this;
}

// ---------------------------------------------------------------------------

/// @par 
/// Destructor
UTLDigitalSliceIter::
~UTLDigitalSliceIter()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// The Begin method sets up an iteration of the UTLDigitalSliceIter.
/// This version is used to iterate over all data ratios of all the domains.
void UTLDigitalSliceIter::
Begin()
{
#if !defined(PHASE_EV_LIB)
    _CurDomainIdx = 0;
    UTLPatternNamespaceSupport pgnamespace(_NameSpaceId);
    _NumDomainDataRatios = pgnamespace.GetNumDataRatio(_CurDomainIdx);
    _CurDomainDataRatioIdx = 0;
#endif
}

#if !defined(STAND_ALONE)

/// @par
/// The Begin method sets up an iteration of the UTLDigitalSliceIter.
/// This version is used to iterate over all data ratios of all the domains.
void UTLDigitalSliceIter::
Begin(const utl_HWAttr& filter)
{
#if !defined(PHASE_EV_LIB)
    _CurDomainIdx = 0;
    UTLPatternNamespaceSupport pgnamespace(_NameSpaceId);
    _NumDomainDataRatios = pgnamespace.GetNumDataRatio(_CurDomainIdx);
    _CurDomainDataRatioIdx = 0;
    _HwFilter = filter;

    if (filter.empty() == false) {
	
	// check to see if this slice contains pins that are of the specified hwAttr type
	EV_Cpgid cpgid(_NameSpaceId);
	EVP_PatternGroup* pg_ptr = cpgid.GetPatternGroup();
	if (pg_ptr != NULL) {
	    int data_ratio = pg_ptr->GetDataRatio(_CurDomainIdx, _CurDomainDataRatioIdx);
	    utl_HWAttr all_types = pg_ptr->GetSlicePinAttrs(_CurDomainIdx, data_ratio);
	    if (all_types.Contains(_HwFilter) == false) 
		// get the next valid slice
		this->operator++();
	}
    }
#endif
}

#endif // !defined(STAND_ALONE)


// ---------------------------------------------------------------------------

/// @par
/// Pre increment iterator operator.
UTLDigitalSliceIter& UTLDigitalSliceIter::
operator++()
{
#if !defined(PHASE_EV_LIB)
    bool valid_slice = false;
    bool filter_enabled = false;

#if !defined(STAND_ALONE)
    if (_HwFilter.empty() == false)
	filter_enabled = true;
#endif // !defined(STAND_ALONE)


    while (valid_slice == false && _CurDomainIdx < _NumDomains) {
	if ((_CurDomainDataRatioIdx + 1) >= _NumDomainDataRatios) {
	    _CurDomainIdx++;
	    if (_CurDomainIdx < _NumDomains) {
		UTLPatternNamespaceSupport pgnamespace(_NameSpaceId);
		_NumDomainDataRatios = pgnamespace.GetNumDataRatio(_CurDomainIdx);
		_CurDomainDataRatioIdx = 0;
	    }
	    else
		_CurDomainDataRatioIdx = 0;
	}
	else {
	    _CurDomainDataRatioIdx++;
	}

	// check to see if this slice contains pins that are of the specified hwAttr type
	if (filter_enabled) {
#if !defined(STAND_ALONE)
	    EV_Cpgid cpgid(_NameSpaceId);
	    EVP_PatternGroup* pg_ptr = cpgid.GetPatternGroup();
	    if (pg_ptr != NULL) {
                int data_ratio = pg_ptr->GetDataRatio(_CurDomainIdx, _CurDomainDataRatioIdx);
		utl_HWAttr all_types = pg_ptr->GetSlicePinAttrs(_CurDomainIdx, data_ratio);
		if (all_types.Contains(_HwFilter)) 
		    valid_slice = true;
	    }
#endif // !defined(STAND_ALONE)
	}
	else
	    valid_slice = true;
    }
#endif
    return *this;
}

// ---------------------------------------------------------------------------

/// @par
/// Post increment iterator operator.
UTLDigitalSliceIter UTLDigitalSliceIter::
operator++(int)
{
    UTLDigitalSliceIter result = (*this);
    ++(*this);
    return result;
}

// ---------------------------------------------------------------------------

/// @par
/// The End method returns true when the iterator hits the end of the digital slices. This method is used to terminate the iterator.
bool UTLDigitalSliceIter::
End() const
{
    bool end = false;
    if ((_CurDomainIdx >= _NumDomains && _CurDomainDataRatioIdx == 0) || _NumDomainDataRatios == 0)
        end = true;
    return end;
}

// ---------------------------------------------------------------------------

/// @par
/// The operator dref is used to access the current UTLDigitalSlice from the iterator. The precedence
/// of the operator can be lower than other operations so sometimes you may need to enclose the
/// the iterator and the asterisk in parenthesis to get your code to compile correctly.
const UTLDigitalSlice UTLDigitalSliceIter::
operator*() const
{
#if !defined(PHASE_EV_LIB)
    UTLPatternNamespaceSupport pgnamespace(_NameSpaceId);
    int data_ratio = pgnamespace.GetDataRatio(_CurDomainIdx, _CurDomainDataRatioIdx);
    int domain_id = pgnamespace.GetDomainId(_CurDomainIdx);
    UTLDigitalSlice slice(domain_id, data_ratio);
#else
    UTLDigitalSlice slice(0, 1);
#endif
    return slice;
}

/// @par
/// This method will return the number of unfiltered slices on the Namespace of the object that is being
/// iterated. This is provided so arrays can be sized previous to iteration.
int UTLDigitalSliceIter::
GetNumSlices() const
{
    int num = 1;
#if !defined(STAND_ALONE)
    EV_Cpgid cpgid(_NameSpaceId);
    EVP_PatternGroup* pg_ptr = cpgid.GetPatternGroup();
#else
    EVP_PatternGroup* pg_ptr = SAC_TestProg::GetPatternGroup(0);
#endif
    if (pg_ptr != NULL) {
        num = 0;
        int ndomains = pg_ptr -> GetNumDomains();
        for (int ii = 0; ii < ndomains; ii++)
            num += pg_ptr -> GetNumDataRatios(ii);
    }
    return num;
}

// ---------------------------------------------------------------------------
// UTLAliasMapSupport class - Class for alias map model support object.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------


UNO_AliasMap* UTLAliasMapSupport::GetAliasMapPtr() const
{
    unsigned int aliasMapId = GetID();
    if (aliasMapPtr == NULL | cacheEnabled == false) {
#if !defined(STAND_ALONE)
        ((UTLAliasMapSupport*)(this))->aliasMapPtr = EV_CURTP->GetAliasMap(aliasMapId);
#else
        ((UTLAliasMapSupport*)(this))->aliasMapPtr = SAC_TestProg::GetAliasMap(aliasMapId);
#endif 
    }
    return aliasMapPtr;
}

void UTLAliasMapSupport::EnableCache()
{
    cacheEnabled = true;
    aliasMapPtr = NULL;
}

void UTLAliasMapSupport::DisableCache()
{
    cacheEnabled = false;
    aliasMapPtr = NULL;
}

// ---------------------------------------------------------------------------

/// @par
/// Default constructor.
/// Useful for creating array of UTLAliasMapSupport objects.
/// For normal usage, use the UTLAliasMapSupport with identifier.
UTLAliasMapSupport::UTLAliasMapSupport() :
    UTLBaseWrapper(UTLBaseWrapper::ALIAS_MAP),
        cacheEnabled(false),
        aliasMapPtr(NULL)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new UTLAliasMapSupport object given the identifier.
/// This is the most common way UTLAliasMapSupport object is created.
UTLAliasMapSupport::UTLAliasMapSupport(const unsigned int aliasMapId) :
    UTLBaseWrapper(UTLBaseWrapper::ALIAS_MAP, aliasMapId),
        cacheEnabled(false),
        aliasMapPtr(NULL)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Copy constructor
UTLAliasMapSupport::UTLAliasMapSupport(const UTLAliasMapSupport& ot) :
    UTLBaseWrapper(UTLBaseWrapper::ALIAS_MAP, ot.GetID())
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Assignment operator
UTLAliasMapSupport& UTLAliasMapSupport::operator=(const UTLAliasMapSupport& ot)
{
    SetID(ot.GetID());
    return (*this);
}

// ---------------------------------------------------------------------------

/// @par
/// Destructor
UTLAliasMapSupport::~UTLAliasMapSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
// AliasMap support: General services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)
/// @par
/// This method is used to return the AliasMap object name.
/// Returns UTL_VOID for invalid AliasMap object.
UTL::StringS UTLAliasMapSupport::GetParentName() const
{
    UNO_AliasMap* AliasMap = GetAliasMapPtr();
    if (AliasMap != NULL)
        return (UTL::StringS(AliasMap->GetName()));
    return (UTL::StringS());
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method return the number of alias groups within the AliasMap object.
/// Returns -1 for invalid AliasMap object.
int UTLAliasMapSupport::GetNumAliasGroups() const
{
    UNO_AliasMap* AliasMap = GetAliasMapPtr();
    if (AliasMap != NULL)
        return (AliasMap->GetNumberOfGroups());
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the NumData defined for the aliasGroupIdx alias group.
/// Returns -1 for invalid AliasMap object or invalid aliasGroupIdx.
int UTLAliasMapSupport::GetGroupNumData(int aliasGroupIdx) const
{
    UNO_AliasMap* AliasMap = GetAliasMapPtr();
    if (AliasMap != NULL)
        return (AliasMap->GetGroupNumData(aliasGroupIdx));
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the number of aliases defined for the aliasGroupIdx alias group.
/// Returns -1 for invalid AliasMap object or invalid aliasGroupIdx.
int UTLAliasMapSupport::GetNumAliases(int aliasGroupIdx) const
{
    UNO_AliasMap* AliasMap = GetAliasMapPtr();
    if (AliasMap != NULL)
        return (AliasMap->GetNumAliases(aliasGroupIdx));
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the alias information in UTLAliasInfo for the given aliasIdx within the alias group.
/// Returns invalid UTLAliasInfo for invalid AliasMap object or invalid aliasIdx.
UTLAliasMapSupport::UTLAliasInfo UTLAliasMapSupport::GetAliasInfo(int aliasGroupIdx, int aliasIdx) const
{
    UTLAliasInfo AliasInfo;
    AliasInfo.Alias = '\0';
    AliasInfo.RefAlias = '\0';
    AliasInfo.AliasData = -1;
    AliasInfo.AliasId = -1;
    AliasInfo.AliasGroupId = -1;
    AliasInfo.AliasSource = UTL_AM_SRC_UNDEFINED;
    AliasInfo.AliasDirection = UTL_AM_DIR_UNDEFINED;
    AliasInfo.ScanAliasDirection = UTL_AM_SCAN_DIR_UNDEFINED;
    UNO_AliasMap* AliasMap = GetAliasMapPtr();
    if (AliasMap != NULL) {
        UNAM_SOURCE source = UNAM_SOURCE_UNDEF;
        UNAM_DIR dir = UNAM_DIR_UNDEF;
        AliasInfo.Alias = AliasMap->GetAliasData(aliasGroupIdx, aliasIdx, source, dir, AliasInfo.AliasData, AliasInfo.RefAlias);
        AliasInfo.AliasId = AliasMap->AliasToAliasId(AliasInfo.Alias);
        AliasInfo.AliasGroupId = AliasMap->AliasToAliasGroupId(AliasInfo.Alias);
        if (AliasInfo.RefAlias > 0) {
            AliasInfo.AliasData = AliasMap->GetAliasData(AliasInfo.RefAlias);   
            dir = AliasMap->GetAliasDirection(AliasInfo.RefAlias);
        }
        AliasInfo.AliasSource = (UTLAliasSource)source; // 1-to-1 mapping between UNAM_SOURCE and UTLAliasSource
        AliasInfo.AliasDirection = (UTLAliasDirection)dir; // 1-to-1 mapping between UNAM_DIR and UTLAliasDirection
        AliasInfo.ScanAliasDirection = (UTLAliasScanDirection)(AliasMap->GetAliasScanDirection(aliasGroupIdx, aliasIdx));
    }
    return (AliasInfo);
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// AliasMap support: AliasGroupId services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// This method return the AliasGroupId of the aliasGroupIdx alias group.
/// Returns -1 for invalid AliasMap object or invalid aliasGroupIdx.
int UTLAliasMapSupport::GetAliasGroupId(int aliasGroupIdx) const
{
    UNO_AliasMap* AliasMap = GetAliasMapPtr();
    if (AliasMap != NULL) {
        const char* groupAliases = AliasMap -> GetGroupAliases(aliasGroupIdx);
        if ((groupAliases != NULL) && (groupAliases[0] != '\0')) {
            return (AliasMap -> AliasToAliasGroupId (groupAliases[0]));
        }
    }
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the number of aliases defined for the given aliasGroupId.
/// Note: The aliasGroupId can be obtained using GetAliasGroupId(idx) or from UTLCCellSupport.
/// Returns -1 for invalid AliasMap object or invalid aliasGroupId.
int UTLAliasMapSupport::GetNumAliasesForAliasGroupId(int aliasGroupId) const
{
    UNO_AliasMap* AliasMap = GetAliasMapPtr();
    if (AliasMap != NULL) {
        const char* groupAliases = AliasMap -> GetAliasesByGroupId(aliasGroupId);
        if (groupAliases != NULL) {
            return (strlen(groupAliases));
        }
    }
    return -1;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the alias information in UTLAliasInfo for the given aliasIdx within the AliasGroupId alias group.
/// Returns invalid UTLAliasInfo for invalid AliasMap object or invalid aliasGroupId or invalid aliasIdx.
UTLAliasMapSupport::UTLAliasInfo UTLAliasMapSupport::GetAliasInfoForAliasGroupId(int aliasGroupId, int aliasIdx) const
{
    UTLAliasInfo AliasInfo;
    AliasInfo.Alias = '\0';
    AliasInfo.RefAlias = '\0';
    AliasInfo.AliasData = -1;
    AliasInfo.AliasId = -1;
    AliasInfo.AliasGroupId = -1;
    AliasInfo.AliasSource = UTL_AM_SRC_UNDEFINED;
    AliasInfo.AliasDirection = UTL_AM_DIR_UNDEFINED;
    AliasInfo.ScanAliasDirection = UTL_AM_SCAN_DIR_UNDEFINED;
    UNO_AliasMap* AliasMap = GetAliasMapPtr();
    if (AliasMap != NULL) {
        UNAM_SOURCE source = UNAM_SOURCE_UNDEF;
        UNAM_DIR dir = UNAM_DIR_UNDEF;
        const char* groupAliases = AliasMap -> GetAliasesByGroupId(aliasGroupId);
        if ((groupAliases != NULL) && (aliasIdx < strlen(groupAliases))) {
            char aliasChar = groupAliases[aliasIdx];
            if (AliasMap->GetAliasData(aliasChar, source, dir, AliasInfo.AliasData, AliasInfo.RefAlias) == true) {
                AliasInfo.Alias = aliasChar;
                AliasInfo.AliasId = AliasMap->AliasToAliasId(AliasInfo.Alias);
                AliasInfo.AliasGroupId = AliasMap->AliasToAliasGroupId(AliasInfo.Alias);
                if (AliasInfo.RefAlias > 0) {
                    AliasInfo.AliasData = AliasMap->GetAliasData(AliasInfo.RefAlias);   
                    dir = AliasMap->GetAliasDirection(AliasInfo.RefAlias);
                }
                AliasInfo.AliasSource = (UTLAliasSource)source; // 1-to-1 mapping between UNAM_SOURCE and UTLAliasSource
                AliasInfo.AliasDirection = (UTLAliasDirection)dir; // 1-to-1 mapping between UNAM_DIR and UTLAliasDirection
                AliasInfo.ScanAliasDirection = (UTLAliasScanDirection)(AliasMap->GetAliasScanDirection(aliasChar));
            }
        }
    }
    return (AliasInfo);
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// AliasMap support: Alias services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// This method return the alias information in UTLAliasInfo for the given alias character.
/// Returns invalid UTLAliasInfo for invalid AliasMap object or invalid alias character.
UTLAliasMapSupport::UTLAliasInfo UTLAliasMapSupport::GetAliasInfo(char aliasChar) const
{
    UTLAliasInfo AliasInfo;
    AliasInfo.Alias = '\0';
    AliasInfo.RefAlias = '\0';
    AliasInfo.AliasData = -1;
    AliasInfo.AliasId = -1;
    AliasInfo.AliasGroupId = -1;
    AliasInfo.AliasSource = UTL_AM_SRC_UNDEFINED;
    AliasInfo.AliasDirection = UTL_AM_DIR_UNDEFINED;
    AliasInfo.ScanAliasDirection = UTL_AM_SCAN_DIR_UNDEFINED;
    UNO_AliasMap* AliasMap = GetAliasMapPtr();
    if (AliasMap != NULL) {
        UNAM_SOURCE source = UNAM_SOURCE_UNDEF;
        UNAM_DIR dir = UNAM_DIR_UNDEF;
        if (AliasMap->GetAliasData(aliasChar, source, dir, AliasInfo.AliasData, AliasInfo.RefAlias) == true) {
            AliasInfo.Alias = aliasChar;
            AliasInfo.AliasId = AliasMap->AliasToAliasId(AliasInfo.Alias);
            AliasInfo.AliasGroupId = AliasMap->AliasToAliasGroupId(AliasInfo.Alias);
            if (AliasInfo.RefAlias > 0) {
                AliasInfo.AliasData = AliasMap->GetAliasData(AliasInfo.RefAlias);   
                dir = AliasMap->GetAliasDirection(AliasInfo.RefAlias);
            }
            AliasInfo.AliasSource = (UTLAliasSource)source; // 1-to-1 mapping between UNAM_SOURCE and UTLAliasSource
            AliasInfo.AliasDirection = (UTLAliasDirection)dir; // 1-to-1 mapping between UNAM_DIR and UTLAliasDirection
            AliasInfo.ScanAliasDirection = (UTLAliasScanDirection)(AliasMap->GetAliasScanDirection(aliasChar));
        }
    }
    return (AliasInfo);
}

int UTLAliasMapSupport::GetAliasGroupIndex(char aliasChar) const
{
    UNO_AliasMap* AliasMap = GetAliasMapPtr();
    if (AliasMap != NULL) {
	int aliasgroupid = AliasMap -> AliasToAliasGroupId(aliasChar);
  	if (aliasgroupid >= 0) {
	    int ngroups = AliasMap ->GetNumberOfGroups();
	    for (int ii = 0; ii < ngroups; ii++) {
		const char *aliases = AliasMap -> GetGroupAliases(ii);
		if ((aliases != NULL) && (AliasMap -> AliasToAliasGroupId(aliases[0]) == aliasgroupid))
		    return ii;
   	    }
	}
    }
    return -1;
}

int UTLAliasMapSupport::GetAliasIndexInGroup(char aliasChar) const
{
    UNO_AliasMap* AliasMap = GetAliasMapPtr();
    if (AliasMap != NULL) {
	int aliasgroupid = AliasMap -> AliasToAliasGroupId(aliasChar);
  	if (aliasgroupid >= 0) {
	    int ngroups = AliasMap ->GetNumberOfGroups();
	    for (int ii = 0; ii < ngroups; ii++) {
		const char *aliases = AliasMap -> GetGroupAliases(ii);
		if ((aliases != NULL) && (AliasMap -> AliasToAliasGroupId(aliases[0]) == aliasgroupid)) {
		    int nalias = AliasMap -> GetNumAliases(ii);
		    for (int zz = 0; zz < nalias; zz++)
			if (aliases[zz] == aliasChar)
			    return zz;
		    return -1;
		}
   	    }
	}
    }
    return -1;
}

int UTLAliasMapSupport::GetAliasGroupIdIndex(int aliasGroupId) const
{
    UNO_AliasMap* AliasMap = GetAliasMapPtr();
    if (AliasMap != NULL) {
  	if (aliasGroupId >= 0) {
	    int ngroups = AliasMap ->GetNumberOfGroups();
	    for (int ii = 0; ii < ngroups; ii++) {
		const char *aliases = AliasMap -> GetGroupAliases(ii);
		if ((aliases != NULL) && (AliasMap -> AliasToAliasGroupId(aliases[0]) == aliasGroupId))
		    return ii;
   	    }
	}
    }
    return -1;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
