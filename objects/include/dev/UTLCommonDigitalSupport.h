/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// @file 
/// @brief Defines common digital model support objects as part of @ref ModelSupport APIs.
/// @ingroup ModelSupport
///
/// This file contains common digital model support objects used across digital support layer.
///
/// class UTLDigitalSlice - Uniquely identifying the pattern slices for various digital support objects.
///
/// class UTLDigitalSliceIter - Iterator to sequencing through all the pattern slices of given digital support object.
///
/// class UTLAliasMapSupport - Model support class to get the AliasMap information.

#include "dev/UTL_BaseWrapper.h"
#include <vector>

#if !defined(STAND_ALONE)
#include "dev/PinSupport.h"
#endif

// ---------------------------------------------------------------------------

/// @cond DoNotProcess
class UTLPatternSupport;          // forward reference (declared in UTLPatternSupport.h)
class UTLSrcPatVarSupport;        // forward reference (declared in UTLPatternSupport.h)
class UTLPatternNamespaceSupport; // forward reference (declared in UTLPatternSupport.h)
class UTLBurstExecSupport;        // forward reference (declared in UTLBurstSupport.h)
class UTLBurstLoaderSupport;      // forward reference (declared in UTLBurstSupport.h)
class UTLWFCompilerSupport;       // forward reference (declared in UTLPatSetupSupport.h)
class UTLDigitalSetupSupport;     // forward reference (declared in UTLPatSetupSupport.h)
class UTLDigitalSlice;            // forward reference (declared delow)
class UTLDigitalSliceIter;        // forward reference (declared delow)
class UTLAliasMapSupport;         // forward reference (declared delow)
class UNO_AliasMap;               // forward reference (delclared in EVO_AliasMap.hxx)
/// @endcond

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLDigitalSlice class - Class to uniquely identifying the pattern slice for one
// of the digital support object (UTLPatternSupport, UTLBurstExecSupport,
// UTLBurstLoaderSupport, UTLWFCompilerSupport).
// ---------------------------------------------------------------------------

/// @brief %Digital Slice class - Extended digital support functionality
///
/// The UTLDigitalSlice class is used to uniquely identifying the pattern slices
/// for the digital support object (UTLPatternSupport, UTLBurstExecSupport,
/// UTLBurstLoaderSupport, UTLWFCompilerSupport, ...).
/// Valid domain_id are >= 0 (+ve number, e.g., 0, 1, 5, ...).
/// Valid dataRatio are >= 1 (+ve number, e.g., 1, 2, 4, 8, ...).
///
/// @par Example
///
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
class UTLDigitalSlice {
public:

    /// Default constructor.
    /// Useful for creating array of digital slice context objects. They will all have domainId = 0, dataRatio = 1 by default.
    /// For normal usage, use the constructor with domain and data ratio.
    UTLDigitalSlice();

    /// Creates new digital slice context object given domain identifier and data ratio.<br>
    /// Valid domain identifier values are >=0 (+ve number, e.g., 0, 1, 5, ...).<br>
    /// Valid data ratio values are >= 1 (+ve number, e.g., 1, 2, 4, 8, ...).
    UTLDigitalSlice(int domainId, int dataRatio) : _domainId(domainId), _dataRatio(dataRatio) { /* empty */ }

    /// Copy constructor
    UTLDigitalSlice(const UTLDigitalSlice& ot) : _domainId(ot._domainId), _dataRatio(ot._dataRatio) { /* empty */ }

    /// Assignment operator
    UTLDigitalSlice& operator=(const UTLDigitalSlice& ot)
    {
        _word = ot._word;
        return (*this);
    }

    /// Destructor
    ~UTLDigitalSlice()
    {
        _domainId = -1;
        _dataRatio = 0;
    }

    /// Comparison operator. Returns true, if other digital slice matches with current digital slice.
    bool operator==(const UTLDigitalSlice &ot) const
    {
        return (_word == ot._word) ? true : false;
    }

    /// Comparison operator. Returns true, if other digital slice does not matches with current digital slice.
    bool operator!=(const UTLDigitalSlice &ot) const
    {
        return (_word == ot._word) ? false : true;
    }

    /// Comparison operator. Returns true, if current digital slice is of smaller data ratio / domain id as compard to other digital slice.
    bool operator<(const UTLDigitalSlice &ot) const
    {
        return (_domainId == ot._domainId) ? (_dataRatio < ot._dataRatio) : (_domainId < ot._domainId);
    }

    /// Comparison operator. Returns true, if other digital slice is of greater data ratio / domain id as compard to other digital slice.
    bool operator<=(const UTLDigitalSlice &ot) const
    {
        return (_domainId == ot._domainId) ? (_dataRatio <= ot._dataRatio) : (_domainId <= ot._domainId);
    }

    /// Comparison operator. Returns true, if current digital slice is of greater data ratio / domain id as compard to other digital slice.
    bool operator>(const UTLDigitalSlice &ot) const
    {
        return (_domainId == ot._domainId) ? (_dataRatio > ot._dataRatio) : (_domainId > ot._domainId);
    }

    /// Comparison operator. Returns true, if current digital slice is of greater data ratio / domain id as compard to other digital slice.
    bool operator>=(const UTLDigitalSlice &ot) const
    {
        return (_domainId == ot._domainId) ? (_dataRatio >= ot._dataRatio) : (_domainId >= ot._domainId);
    }

    /// Returns encoded value which represent unique DigitalSlice
    operator int() const
    {
        return _word;
    }

    /// Returns the domain identifier of current digital slice.<br>
    /// Valid domain identifier values are >=0 (+ve number, e.g., 0, 1, 5, ...).
    int GetDomainId() const
    {
        return (_domainId);
    }

    /// Returns the data ratio of current digital slice.<br>
    /// Valid data ratio values are >= 1 (+ve number, e.g., 1, 2, 4, 8, ...).
    int GetDataRatio() const
    {
        return (_dataRatio);
    }

#if !defined(STAND_ALONE)
    /// This method return domain name of current digital slice.<br>
    /// Returns UTL_VOID, for DomainId = 0 or any invalid domainId.
    UTL::StringS GetDomainName() const;

#endif // !defined(STAND_ALONE)

    /// This method returns the slice index of the active PatternSetup
    /// for this Domain and Data Ratio (unfiltered index).
    int GetSliceIndex() const;

    /// This method returns the domain index of the active PatternSetup
    /// for this Domain.
    int GetDomainIndex() const;
  
    /// This method returns the data ratio index of the active PatternSetup
    /// for this Domain and Data Ratio.
    int GetDataRatioIndex() const;

    /// This method returns the domain ratio of the active PatternSetup
    /// for this Domain and Data Ratio.
    int GetDomainRatio() const;

    /// @cond DoNotProcess
    UTLDigitalSlice(int id) : _word(id) { /* empty */ }
private:
    union {
        struct {
            short _domainId;
            short _dataRatio;
        };
        int _word;
    };
    /// @endcond
};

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
///
/// The UTLDigitalSliceIter class is used to sequencing through all the pattern slices
/// of given one of the digital support object (UTLPatternSupport, UTLBurstExecSupport,
/// UTLBurstLoaderSupport, UTLWFCompilerSupport, ...).
/// The order will be for each domain then unique data ratio.
/// Optionally it can be configured to sequence through a specified domain or digital type.
///
/// @par Example
///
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
class UTLDigitalSliceIter {
public:

    /// Default constructor.
    /// Useful for creating array of iterators.
    /// For normal usage, use the other constructors with support object as input parameter.
    UTLDigitalSliceIter();

    /// Creates new digital slice context iterator to give domain identifier and data ratio for pattern support.
    UTLDigitalSliceIter(const UTLPatternSupport& patSupport);

    /// Creates new digital slice context iterator to give data ratio for source pattern variation support.
    UTLDigitalSliceIter(const UTLSrcPatVarSupport& srcPatVarSupport);

    /// Creates new digital slice context iterator to give data ratio for the namespace support.
    UTLDigitalSliceIter(const UTLPatternNamespaceSupport& nameSpaceSupport);

    /// Creates new digital slice context iterator to give domain identifier and data ratio for pattern burst loader support.
    UTLDigitalSliceIter(const UTLBurstLoaderSupport& blSupport);

    /// Creates new digital slice context iterator to give domain identifier and data ratio for pattern burst execution support.
    UTLDigitalSliceIter(const UTLBurstExecSupport& beSupport);

    /// Creates new digital slice context iterator to give domain identifier and data ratio for waveform compile support.
    UTLDigitalSliceIter(const UTLWFCompilerSupport& wfcSupport);

    /// Creates new digital slice context iterator to give domain identifier and data ratio for digital setup support.
    UTLDigitalSliceIter(const UTLDigitalSetupSupport& dsSupport);

    /// Copy constructor
    UTLDigitalSliceIter(const UTLDigitalSliceIter& ot);

    /// Assignment operator
    UTLDigitalSliceIter& operator=(const UTLDigitalSliceIter& ot);

    /// Destructor
    ~UTLDigitalSliceIter();

    /// The Begin method sets up an iteration of the UTLDigitalSliceIter.<br>
    /// This version is used to iterate over all data ratios of all the domains.
    void Begin();

#if !defined(STAND_ALONE) 

    /// The Begin method sets up an iteration of the UTLDigitalSliceIter.<br>
    /// This version is used to iterate over all data ratios of all the domains.
    void Begin(const utl_HWAttr& filter);

#endif // !defined(STAND_ALONE) 

    /// Pre increment iterator operator.
    UTLDigitalSliceIter& operator++();

    /// Post increment iterator operator.
    UTLDigitalSliceIter operator++(int);

    /// The End method returns true when the iterator hits the end of the digital slices. This method is used to terminate the iterator.
    bool End() const;

    /// The operator dref is used to access the current UTLDigitalSlice from the iterator. The precedence
    /// of the operator can be lower than other operations so sometimes you may need to enclose the
    /// the iterator and the asterisk in parenthesis to get your code to compile correctly.
    const UTLDigitalSlice operator*() const;

    /// This method will return the number of unfiltered slices on the Namespace of the object that is being
    /// iterated. This is provided so arrays can be sized previous to iteration.
    int GetNumSlices() const;

    /// @cond DoNotProcess
private:
    int _NameSpaceId;
    int _NumDomains;
    int _CurDomainIdx;
    int _NumDomainDataRatios;
    int _CurDomainDataRatioIdx;

#if !defined(STAND_ALONE) 
     utl_HWAttr _HwFilter;
#endif // !defined(STAND_ALONE) 

    /// @endcond
};

// ---------------------------------------------------------------------------
// UTLAliasMapSupport class - Class for alias map model support object.
// ---------------------------------------------------------------------------

/// @brief %UTLAliasMapSupport class - Extended digital support functionality
///
/// The UTLAliasMapSupport class is used to get the AliasMap information.
///
/// @par Example
///
/// @code
/// void my_wfcompiler_task(const int wfcId)
/// {
///     UTLWFCompilerSupport WFCSupport(wfcId);
///     ...
///     UTLAliasMapSupport AliasMapSupport = WFCSupport.GetAliasMap(validPin);
///     int numAliasGroups = AliasMapSupport.GetNumAliasGroups();
///     ...
///     UTLAliasMapSupport::UTLAliasInfo AliasInfo = AliasMapSupport.GetAliasInfo(aliasChar);
///     ...
/// }
/// @endcode
class UTLAliasMapSupport : public UTLBaseWrapper {
public:

    /// @brief Enum for UTLAliasSource.* alias info
    enum UTLAliasSource {
        UTL_AM_SRC_UNDEFINED,    ///< Source not defined or invalid
        UTL_AM_SRC_PATTERN,      ///< Pattern source
        UTL_AM_SRC_APG,          ///< APG source
        UTL_AM_SRC_REGSEND,      ///< Register Send source
        UTL_AM_SRC_REGSEND_I,    ///< Register Send Invert source
        UTL_AM_SRC_DSPSEND,      ///< DSP Send source
        UTL_AM_SRC_PREVIOUS      ///< Previous source
    };

    /// @brief Enum for UTLAliasDirection.* alias info
    enum UTLAliasDirection {
        UTL_AM_DIR_UNDEFINED,    ///< Direction not defined or invalid
        UTL_AM_DIR_INPUT,        ///< Input direction
        UTL_AM_DIR_OUTPUT,       ///< Output direction
        UTL_AM_DIR_MASK,         ///< Mask
        UTL_AM_DIR_BOTH          ///< Both Input/Output direction
    };

    /// @brief Enum for UTLAliasScanDirection.* alias info
    enum UTLAliasScanDirection {
        UTL_AM_SCAN_DIR_UNDEFINED,    ///< Scan Direction not defined or invalid
        UTL_AM_SCAN_DIR_INPUT,        ///< Input Scan direction
        UTL_AM_SCAN_DIR_OUTPUT        ///< Output Scan direction
    };

    /// @brief Struct for UTLAliasMapSupport.* alias info
    struct UTLAliasInfo {
        char                  Alias;               ///< Alias character, '\0' if not a valid alias
        char                  RefAlias;            ///< RefAlias character, '\0' if not a reference alias
        int                   AliasData;           ///< Alias data, -1 if not a valid alias
        int                   AliasId;             ///< Unique Alias identifier, -1 if not a valid alias
        int                   AliasGroupId;        ///< Unique AliasGroup identifier, -1 if not a valid alias
        UTLAliasSource        AliasSource;         ///< Alias source, UTL_AM_SRC_UNDEFINED if not a valid alias
        UTLAliasDirection     AliasDirection;      ///< Alias direction, UTL_AM_DIR_UNDEFINED if not a valid alias
        UTLAliasScanDirection ScanAliasDirection;  ///< Alias scan direction, UTL_AM_SCAN_DIR_UNDEFINED if not a valid alias or not a scan alias
    };

    /// Default constructor.<br>
    /// Useful for creating array of UTLAliasMapSupport objects.<br>
    /// For normal usage, use the UTLAliasMapSupport with identifier.
    UTLAliasMapSupport();

    /// Creates new UTLAliasMapSupport object given the identifier.<br>
    /// This is the most common way UTLAliasMapSupport object is created.
    UTLAliasMapSupport(const unsigned int aliasMapId);

    /// Copy constructor
    UTLAliasMapSupport(const UTLAliasMapSupport& ot);

    /// Assignment operator
    UTLAliasMapSupport& operator=(const UTLAliasMapSupport& ot);

    /// Destructor
    ~UTLAliasMapSupport();

    // ---------------------------------------------------------------------------
    // AliasMap support: General services
    // ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

    /// This method is used to return the AliasMap object name.<br>
    /// Returns UTL_VOID for invalid AliasMap object.
    UTL::StringS GetParentName() const;

#endif // !defined(STAND_ALONE)

    /// This method return the number of alias groups within the AliasMap object.<br>
    /// Returns -1 for invalid AliasMap object.
    int GetNumAliasGroups() const;

    /// This method return the NumData defined for the aliasGroupIdx alias group.<br>
    /// Returns -1 for invalid AliasMap object or invalid aliasGroupIdx.
    int GetGroupNumData(int aliasGroupIdx) const;

    /// This method return the number of aliases defined for the aliasGroupIdx alias group.<br>
    /// Returns -1 for invalid AliasMap object or invalid aliasGroupIdx.
    int GetNumAliases(int aliasGroupIdx) const;

    /// This method return the alias information in UTLAliasInfo for the given aliasIdx within the alias group.<br>
    /// Returns invalid UTLAliasInfo for invalid AliasMap object or invalid aliasIdx.
    UTLAliasMapSupport::UTLAliasInfo GetAliasInfo(int aliasGroupIdx, int aliasIdx) const;

    // ---------------------------------------------------------------------------
    // AliasMap support: AliasGroupId services
    // ---------------------------------------------------------------------------

    /// This method return the AliasGroupId of the aliasGroupIdx alias group.<br>
    /// Returns -1 for invalid AliasMap object or invalid aliasGroupIdx.
    int GetAliasGroupId(int aliasGroupIdx) const;

    /// This method return the number of aliases defined for the given aliasGroupId.<br>
    /// Note: The aliasGroupId can be obtained using GetAliasGroupId(idx) or from UTLCCellSupport.<br>
    /// Returns -1 for invalid AliasMap object or invalid aliasGroupId.
    int GetNumAliasesForAliasGroupId(int aliasGroupId) const;

    /// This method return the alias information in UTLAliasInfo for the given aliasIdx within the AliasGroupId alias group.<br>
    /// Returns invalid UTLAliasInfo for invalid AliasMap object or invalid aliasGroupId or invalid aliasIdx.
    UTLAliasMapSupport::UTLAliasInfo GetAliasInfoForAliasGroupId(int aliasGroupId, int aliasIdx) const;

    // ---------------------------------------------------------------------------
    // AliasMap support: Alias services
    // ---------------------------------------------------------------------------

    /// This method return the alias information in UTLAliasInfo for the given alias character.<br>
    /// Returns invalid UTLAliasInfo for invalid AliasMap object or invalid alias character.
    UTLAliasMapSupport::UTLAliasInfo GetAliasInfo(char aliasChar) const;

    /// This method returns the group index for the specified alias character. It will return
    /// negative one if the alias character is not part of the AliasMap object.
    int GetAliasGroupIndex(char aliasChar) const;

    /// This method returns the index into the group for the specified alias character. It will
    /// will return negative one if the alias is not part of the AliasMap object.
    int GetAliasIndexInGroup(char aliasChar) const;

    /// This method returns the the group index for the specified AliasGroupId. It will
    /// return negative one if the AliasGroupId is not part of the AliasMap object.
    int GetAliasGroupIdIndex(int aliasGroupId) const;

    /// Enables caching the AliasMap pointer to speed up pattern load and pattern translation.
    /// Caching is disabled by default. Use with caution, Enable the caching at the start
    /// of Load/Translation and Disable the cache at the end of the Load/Translation.
    void EnableCache();

    /// Disables caching the AliasMap pointer.
    void DisableCache();


 private:

    bool           cacheEnabled;
    UNO_AliasMap*  aliasMapPtr;

    // Return pointer to UNO_AliasMap object
    UNO_AliasMap* GetAliasMapPtr() const;


};


/// @brief UTLAliasMapCacheObj class - Digital Model Support
/// The UTLAliasMapCacheObj class is used to  Enable/Disable caching of the AliasMap
/// pointers in the UTLAliasMapSupport object for the current scope. The constructor Enables 
/// the caching of the AliasMap pointers and the destructor disables the caching of the pointers.
class UTLAliasMapCacheObj {
public:
    UTLAliasMapCacheObj(UTLAliasMapSupport* aliasMapSupport): aliasMap(aliasMapSupport) { if (aliasMap) aliasMap->EnableCache(); }
    ~UTLAliasMapCacheObj() { if (aliasMap) aliasMap->DisableCache(); aliasMap = NULL; }
private:
    UTLAliasMapSupport* aliasMap;
};



// ---------------------------------------------------------------------------

// ***************************************************************************** 
/// The UTL_DigitalFailRecord structure represents a single failure in UTLDigitalFailsCache class.
/// GetArray() API returns array of these fail records.
/// This is provided as a service and thus the driver writer is not required to use it.
struct UTL_DigitalFailRecord {
    unsigned int FailCount;                             // Fail cycle for this record
    std::vector<unsigned int> PinIndex;                 // One bit per pin index of the user Pin Group

    /// Default constructor.
    UTL_DigitalFailRecord() : FailCount(0), PinIndex()
    {
    }
    /// Copy constructor.
    UTL_DigitalFailRecord(const UTL_DigitalFailRecord &ot) : FailCount(ot.FailCount), PinIndex(ot.PinIndex)
    {
    }
    /// Assignment constructor.
    UTL_DigitalFailRecord &operator = (const UTL_DigitalFailRecord &ot);

    /// Merge another record into this record. This will not merge anything if the FailCount
    /// variables do not match or the length of the PinIndex variables do not match.
    UTL_DigitalFailRecord &operator |= (const UTL_DigitalFailRecord &ot);

    /// Set the FailCount value and initilize the PinIndex variable.
    void SetFail(unsigned int cycle, int npins)
    { 
        FailCount = cycle; 
        PinIndex.resize((npins + ((sizeof(unsigned int) * 8) - 1)) / (sizeof(unsigned int) * 8));
    }

    /// Set a pin index as failing.
    void SetPinFail(int pin_index)
    {
        PinIndex[pin_index / (sizeof(unsigned int) * 8)] |= (0x80000000 >> (pin_index & ((sizeof(unsigned int) * 8) - 1)));
    }
};

/// An array of UTLDigitalSlice indexes, each with an array of Site indexes, each with an arbitrary array of Fail records.
typedef std::vector<std::vector<std::vector<UTL_DigitalFailRecord> > > UTLDigitalFailArray;

// ---------------------------------------------------------------------------

