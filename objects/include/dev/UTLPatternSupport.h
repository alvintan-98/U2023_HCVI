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

#include "dev/UTLCommonDigitalSupport.h"
#include "dev/UTLCommonPatTypes.h"
#include <string>
#include <set>
#include <vector>
#include <map>

typedef int boolean;


/// @file 
/// @brief Defines digital pattern object and related model support objects and associated @ref ModelSupport APIs.
/// @ingroup ModelSupport
///
/// This file contains model support objects for accesing generic object definition related with
/// pattern objects.  The following classes are defined:
///
/// class UTLPatternNamespaceSupport - Access class for the Pattern Namespace object
///
/// class UTLWFTNameSupport -  Acess class for the WFTName object
///
/// class UTLGCellSupport - Access class for the GCell object
///
/// class UTLGWidSupport - Access class for the GWid object 
///
/// class UTLPatLabelSupport - Access class for the Pattern Label object.
///
/// class UTLPinListIdSupport - Access class for the PinList data.
///
/// class UTLVectorIdSupport - Access class for the VectorId object.
///
/// class UTLPatSelectSupport - Access class for Pattern Select object (per pin Pattern Select data).
///
/// class UTLDirIdSupport - Access class for Direction Id object (per pin direction data).
///
/// class UTLDomainGWidSupport - Access to Mutli-Time-Domain gwid object.
///
/// class UTLDomainPatSelIdSupport  - Access to Mutli-Time-Domain Pattern Select object.
///
/// class UTLDomainDirIdSupport - Access to Mutli-Time-Domain Direction Id object.
///
/// class UTLPatternType - Contains pattern type information.
///
/// class UTLPatternSupport - Access class for the Generic pattern object.
///
/// class UTLPatternSupport - Access class for the Generic pattern object.
///
/// class UTLPatternMicroInstrData - Acces class for the pattern micro-instruction.
///
/// class UTLSrcPatVarSupport - Access to generic source pattern object for a single domain.
///
/// class UTLInstrPatVarSupport - Access to the instrument specific pattern object.
///
/// class UTLInstrVarCacheObj - object used to speed up access to data in the UTLInstrPatVarSupport class.
///
/// class UTLSrcPatVarCacheObj - object used to speed up access to data in the UTLSrcPatVarSupport class.
// ---------------------------------------------------------------------------

/// @cond DoNotProcess
class UTLPatternType;                // forward reference (declared in UTLCommonPatTypes.h)
class UTLDigitalSlice;               // forward reference (declared in UTLCommonDigitalSupport.h)
class UTLDigitalSliceIter;           // forward reference (declared in UTLCommonDigitalSupport.h)
class UTLPatternNamespaceSupport;    // forward reference (declared below)
class UTLWFTNameSupport;             // forward reference (declared below)
class UTLGCellSupport;               // forward reference (declared below)
class UTLGWidSupport;                // forward reference (declared below)
class UTLPatLabelSupport;            // forward reference (declared below)
class UTLPinListIdSupport;           // forward reference (declared below)
class UTLVectorIdSupport;            // forward reference (declared below)
class UTLPatternSupport;             // forward reference (declared below)
class UTLSrcPatVarSupport;           // forward reference (declared below)
class UTLInstrPatVarSupport;         // forward reference (declared below)
class WSVectorDataStorage;           // forward reference
class UTLDirIdSupport;               // forward reference (declared below)
class UTLPatSelectSupport;           // forward reference (declared below)
class UTLDomainGWidSupport;          // forward reference (declared below)
class UTLDomainPatSelIdSupport;      // forward reference (declared below)
class UTLDomainDirIdSupport;         // forward reference (declared below)
namespace UTL {
    class UnsignedM;                 // forward reference (declared in UnsignedVars.h)
}
/// @endcond

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLPatternNamespaceSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLPatternNamespaceSupport class - Class for pattern namespace model support.
// ---------------------------------------------------------------------------

/// @brief %UTLPatternNamespaceSupport class - Digital Model Support
/// The UTLPatternNamespaceSupport class is the pattern namespace support class
/// which contains shared / common pattern information. <br>
/// Note: One or more PatternSetup belong to a PatternNamespace. <br>
///       Formally known as PatternGroup in legacy enVision use model.
class UTLPatternNamespaceSupport : public UTLBaseWrapper {
public:

    // ---------------------------------------------------------------------------
    // General object support
    // ---------------------------------------------------------------------------

    /// Default constructor.
    /// Useful for creating array of PatternNamespace support objects.
    /// For normal usage, get the PatternNamespace from UTLPatternSupport object.
    UTLPatternNamespaceSupport();

    /// Creates new PatternNamespace support object given the identifier.
    /// Useful for creating UTLPatternNamespaceSupport, if its identifier is known.
    /// For normal usage, get the UTLPatternNamespaceSupport from UTLPatternSupport object.
    UTLPatternNamespaceSupport(int cpgid);

    /// Copy constructor
    UTLPatternNamespaceSupport(const UTLPatternNamespaceSupport& ot);

    /// Assignment operator
    UTLPatternNamespaceSupport& operator=(const UTLPatternNamespaceSupport& ot);

    /// Destructor
    ~UTLPatternNamespaceSupport();

    // ---------------------------------------------------------------------------
    // PatternNamespace support: General services
    // ---------------------------------------------------------------------------


    /// This method is used to return the pattern namespace object name.
    /// Returns UTL_VOID, for invalid pattern namespace identifier object.
    UTL::StringS GetName() const;


    // ---------------------------------------------------------------------------
    // PatternNamespace support: Context support
    // ---------------------------------------------------------------------------

    /// This method returns a UTLDigitalSliceIter representing the PatternNamespace object.
    UTLDigitalSliceIter GetDigitalSliceIter() const;

    /// This method returns information about how many digital slices the PatternNamespace object contains.
    /// The number of slices for non multi-time-domain will be 1. If the PatternNamespace contains 
    /// multi-time-domain patterns the number of slices will be > 1. A return value of 0 is invalid.
    int GetNumDigitalSlices() const;

    /// This method returns the number of domains within the PatternNamespace object. <br>
    /// Return value = 1, for valid non multi-time-domain PatternNamespace object.<br>
    /// Return value >= 1, for valid multi-time-domain PatternNamespace object. <br>
    /// Return value = 0, for invalid PatternNamespace object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetNumDomains() const;

    /// This method returns the domain identifier for the domain at the specified domainIdx.
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains() <br>
    /// Return value = 0, for valid non multi-time-domain PatternNamespace object.<br>
    /// Return value > 0, for valid multi-time-domain PatternNamespace object. <br>
    /// Return value = -1, for invalid domainIdx or invalid PatternNamespace object <br>.
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetDomainId(int domainIdx) const;

    /// This method returns the domain name for the domain at the specified domainIdx. <br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains() <br>
    /// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid PatternNamespace object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    UTL::StringS GetDomainName(int domainIdx) const;

    /// This method returns the domain name for the specified digital slice within the PatternNamespace. 
    /// If the slice parameter is invalid this method will return UTL_VOID.
    UTL::StringS GetDomainName(const UTLDigitalSlice &slice) const;

    /// This method returns the domain group name for the doamin at the specified domainIdx. <br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains(). <br>
    /// Returns UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid PatternNamespace object
    /// if the domainIdx is not valid. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    UTL::StringS GetDomainGroupName(int domainIdx) const;

    /// This method returns the domain group name for the specified digital slice within the 
    /// PatternNamespace object. Returns UTL_VOID, for a non multi-time-domain object (DomainId = 0), 
    /// if the PatternNamespace object is invalid or, the slice is not valid.
    UTL::StringS GetDomainGroupName(const UTLDigitalSlice &slice) const;

    /// This method returns the period ratio for the domain at the specified domainIdx. <br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains() <br>
    /// Return value = 1, for valid non multi-time-domain PatternNamespace object.<br>
    /// Return value >= 1, for valid multi-time-domain PatternNamespace object.<br>
    /// Return value = -1, for invalid domainIdx or invalid PatternNamespace object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetPeriodRatio(int domainIdx) const;

    /// This method returns the period ratio for the specified slice within the PatternNamespace object.
    /// If the specified slice is invalid the method will return -1.
    int GetPeriodRatio(const UTLDigitalSlice &slice) const;

    /// This method returns the domain ratio for the domain at specified domainIdx within the PatternNamespace object.<br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains(). <br>
    /// Return value = 1, for a valid non multi-time-domain PatternNamespace object.<br>
    /// Return value >= 1, for a valid multi-time-domain PatternNamespace object.<br>
    /// Return value = -1, for invalid domainIdx or invalid PatternNamespace object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetDomainRatio(int domainIdx) const;

    /// This method returns the domain ratio for the specified slice within the PatternNamespace object.
    /// If the specified slice is invalid the method will return -1..
    int GetDomainRatio(const UTLDigitalSlice &slice) const;

    /// This method returns the number of data ratio variations for the domain at the specified domainIdx. <br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains(). <br>
    /// Return value = 1, for valid non multi-time-domain PatternNamespace object.<br>
    /// Return value > 1, for valid multi-time-domain PatternNamespace object. <br>
    /// Return value = -1, for invalid domainIdx or invalid PatternNamespace object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetNumDataRatio(int domainIdx) const;

    /// This method returns the data ratio of the domain at domainIdx within the PatternNamespace object. <br> 
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains() . <br>
    /// The valid dataRatioIdx value is: 0 <= dataRatioIdx < GetNumDataRatio(domainIdx) <br>
    /// Return value = 1, for valid non multi-time-domain PatternNamespace object.<br>
    /// Return value > 1, for valid multi-time-domain PatternNamespace object. <br>
    /// Return value = -1, for invalid domainIdx or invalid dataRatioIdx or invalid PatternNamespace object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetDataRatio(int domainIdx, int dataRatioIdx) const;

    // ---------------------------------------------------------------------------
    // PatternNamespace support: Pin services
    // ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

    /// This method returns all the Pins of the pattern namespace (includes all domains and all their data ratios). <br>
    /// Return value is valid pins, for valid pattern namespace object. <br>
    /// Return value is invalid/empty pins, for invalid pattern namespace object. <br>
    /// Note: Not all pins will be valid/installed for the physical driver. <br>
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
    const UTL::PinML GetPins() const;

    /// This method returns the Pins of the given digital slice of the pattern namespace. <br>
    /// Return value is valid pins, for valid digSlice context. <br>
    /// Return value is invalid/empty pins, for invalid digSlice context or for invalid pattern namespaceobject. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios. <br>
    ///       Not all pins will be valid/installed for the physical driver. <br>
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
    const UTL::PinML GetPins(const UTLDigitalSlice& digSlice) const;

#endif // !defined(STAND_ALONE)

    /// This method will return the DigitalSlice that the specified Pin is part of. If the
    /// Pin is not part of the pattern namespace object the returned DomainId and DataRatio
    /// will be set to -1.
    const UTLDigitalSlice GetSlice(int pin) const;

    /// This method will return the AliasMap assigned to a specified Pin identifer. If the Pin is
    /// not part of the pattern namespace object an invalid AliasMap will be returned. Check the
    /// Valid method on the returned object to verify the object is valid.
    UTLAliasMapSupport GetAliasMap(int pin) const;

    /// This method returns the number of pattern cell identifiers for the given pin in the pattern namespace.
    /// Return value will be -1, for invalid pattern namespace object or invalid pin identifier.
    int GetNumCellids(int pin) const;

    /// This method returns the pattern cell information: AliasId, WFTRefId and Usage count, for the given pin and cell identifier. <br>
    /// Valid value for cellid is: 0 <= cellid < GetNumCellids(pin)
    /// Return value -1, for invalid pattern namespace object or invalid pin identifier. <br>
    int GetCellData(int pin, int cellid, int& aliasId, int& wftrefId, int& usage) const;

    /// This method returns the pattern cell identifier given Pin, AliasId and WFTRefId. <br>
    /// Return value -1, for invalid pattern namespace object or invalid Pin, AliasId, WFTRefId identifier.
    int GetCellId(int pin, int aliasId, int wftrefId) const;

    /// This method returns the Alias character associated with the specified pin and pattern cell identifier.  <br>
    /// Valid value for cellid is: 0 <= cellid < GetNumCellids(pin)  <br>
    /// Returns ' ' (space) character, if cellId or pin is invalid.  
    const char GetAlias(int pin, int cellId) const;

#if !defined(STAND_ALONE)
    /// This method returns the number of PatternSetup objects that are using this Namespace. <br>
    /// The method will return zero if the Namespace is not valid.
    int GetNumPatternSetups() const;

    /// This method returns a PatternSetup object based on a specified index. The index must
    /// be 0 >= set_index < GetNumPatternSetups(). The returned object will not be valid if
    /// there are any errors.
    const UTL::PatternSetup GetPatternSetup(int setup_index) const;

    /// This method returns a PatternSetup Identifier based on a specified index.  The index
    /// must be: 0 >= setup_index < GetNumPatternSetups(). The returned value will be equal 
    /// to UTLBaseWrapper::InvalidID if there are any errors.
    unsigned int GetPatternSetupId(int setup_index) const;

    /// This method is depreciated. The pattern reload notification is now done in the driver code 
    /// using transaction counts to determine when the pattern needs to be re-loaded.
    void MarkPatternsForReload(int pin, const UTLGCellSupport &gcell);

    /// This method is depreciated. The pattern reload notification is now done in the driver code 
    /// using transaction counts to determine when the pattern needs to be re-loaded.
    void MarkPatternsForReload(const UTLDigitalSlice& digSlice, const UTLGWidSupport &gwid);

    /// This method is depreciated. The pattern reload notification is now done in the driver code 
    /// using transaction counts to determine when the pattern needs to be re-loaded.
    void MarkPatternsForReload(const UTLDigitalSlice& digSlice, const UTLWFTNameSupport &wftname);

    /// This method is depreciated. The pattern reload notification is now done in the driver code 
    /// using transaction counts to determine when the pattern needs to be re-loaded.
    void MarkAllPatternsForReload(const UTLDigitalSlice& digSlice, bool reloadPins, bool reloadPeriod);

    /// This method allocates a new local PinGroup expression and returns handle of it. <br>
    /// Note: The return handle is used with the following API: <br>
    ///       GetLocalExpression()    to obtain the local expression <br>
    ///       ChangeLocalExpression() to change the local expression <br>
    ///       DeleteLocalExpression() to remove the local expression 
    int AllocateLocalPinGroupExpression();

    /// This method deletes a local expression by handle. <br>
    /// Returns true, if delete was successful. <br>
    /// Returns false, otherwise.
    bool DeleteLocalExpression(int handle);

    /// This method change a local expression based off handle to new string. <br>
    /// Returns true, if change was successful. <br>
    /// Returns false, otherwise.
    bool ChangeLocalExpression(int handle, const char* new_string);

    /// This method returns a local expression by given handle.
    /// Returns invalid expression, if handle is invalid.
    UTL::Expression GetLocalExpression(int handle) const;

#endif

};

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLWFTNameSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLWFTNameSupport class - Class for waveform table name model support.
// ---------------------------------------------------------------------------

/// @brief %UTLWFTNameSupport class - Digital Model Support
/// The UTLWFTNameSupport class is sub-object of UTLGWidSupport and UTLGCellSupport object
/// which identifies waveform table reference used within the pattern.
class UTLWFTNameSupport : public UTLBaseWrapper {
public:

    // ---------------------------------------------------------------------------
    // General object support
    // ---------------------------------------------------------------------------

    /// Default constructor.
    /// Useful for creating array of waveform table name support objects.
    /// For normal usage, get the UTLWFTNameSupport from UTLWFCGroupSupport object.
    UTLWFTNameSupport();

    /// Creates new waveform table name support object given the identifier.
    /// Useful for creating UTLWFTNameSupport, if its identifier is known.
    /// For normal usage, get the UTLWFTNameSupport from UTLWFCGroupSupport object.
    UTLWFTNameSupport(const unsigned int wftNameId);

    /// Copy constructor
    UTLWFTNameSupport(const UTLWFTNameSupport& ot);

    /// Assignment operator
    UTLWFTNameSupport& operator=(const UTLWFTNameSupport& ot);

    /// Destructor
    ~UTLWFTNameSupport();

    // ---------------------------------------------------------------------------
    // WFTName specific services
    // ---------------------------------------------------------------------------


    /// This method is used to return the name of the Waveform Reference (time set name). <br>
    /// Returns UTL_VOID, for invalid waveform table name support object.
    UTL::StringS GetName() const;

    /// This method is used to return an id which represents the Waveform Reference Name (time set name).
    int GetWFTRefId();

    /// This method returns true in case the current WFTName represents a PeriodDash ("-") timeset.<br>
    /// Returns false for invalid WFTName object or if it's not a PeriodDash.
    bool IsPeriodDash() const;

    /// This method returns the  pattern NameSpece used in this identifier. <br>
    /// Returns invalid UTLPatternNameSpace, for invalid pattern object.
    const UTLPatternNamespaceSupport GetPatternNameSpace() const;
};

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLGCellSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLGCellSupport class - Class for global cell (GCell) model support.
// ---------------------------------------------------------------------------

/// @brief %UTLGCellSupport class - Digital Model Support
/// The UTLGCellSupport class is sub-object of UTLPatternSupport, UTLCCellSupport and UTLWFCGroupSupport object
/// which identifies combination of alias and waveform table reference used within the pattern.
class UTLGCellSupport : public UTLBaseWrapper {
public:

    // ---------------------------------------------------------------------------
    // General object support
    // ---------------------------------------------------------------------------

    /// Default constructor.
    /// Useful for creating array of GCell support objects.
    /// For normal usage, get the UTLGCellSupport from UTLCCellSupport or UTLWFCGroupSupport object.
    UTLGCellSupport();

    /// Creates new GCell support object given the identifier.
    /// Useful for creating UTLGCellSupport, if its identifier is known.
    /// For normal usage, get the UTLGCellSupport from UTLCCellSupport or UTLWFCGroupSupport object.
    UTLGCellSupport(const unsigned int gCellId);

    /// Copy constructor
    UTLGCellSupport(const UTLGCellSupport& ot);

    /// Assignment operator
    UTLGCellSupport& operator=(const UTLGCellSupport& ot);

    /// Destructor
    ~UTLGCellSupport();

    // ---------------------------------------------------------------------------
    // GCell specific services
    // ---------------------------------------------------------------------------

    /// This method returns the UTLWFTNameSupport object that is used by this GCell at the specified pin.<br>
    /// Returns invalid UTLWFTNameSupport object, if GCellId is invalid.
    const UTLWFTNameSupport GetWFTName(int pin) const;


    /// This method returns the Waveform Reference name (timeset name) for specified pin.<br>
    /// Returns "" (empty) string, if GCellId is invalid.
    UTL::StringS GetWFTRef(int pin) const;

    /// This method returns the pattern NameSpace that is used by this GCell at the specified pin.<br>
    /// Returns invalid UTLPatternNameSpace, for invalid GCell object.
    const UTLPatternNamespaceSupport GetPatternNameSpace(int pin) const;

    /// This method returns the Alias that is used by this GCell on the specified pin.<br>
    /// Returns ' ' (space) character, if gCellId or pin is invalid.
    const char GetAlias(int pin) const;

    /// This method returns the pattern cell identifier for current GCellId.<br>
    /// Returns -1, if GCellId is invalid.
    int GetCellId() const;

    /// This method returns true, if GCellId is a Scan cell. 
    /// Returns false, if GCellId is invalid or is its not a Scan cell.
    bool IsScanCell() const;

    /// This method returns true, if GCellId is a KeepAlive cell. 
    /// Returns false, if GCellId is invalid or is its not a KeepAlive cell.
    bool IsKeepAliveCell() const;

    /// This method returns a UTLGCellSupport for another pin that matches
    /// this GCell. This should be executed on the from GCell and it will
    /// return the to GCell. This will return an invalid GCell if this GCell
    /// is invalid.
    const UTLGCellSupport ConvertGCell(int from_pin, int to_pin);
};

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLGWidSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLGWidSupport class - Class for global waveform identifier (GWid) model support.
// ---------------------------------------------------------------------------

/// @brief %UTLGWidSupport class - Digital Model Support
/// The UTLGWidSupport class is sub-object of UTLPatternSupport and UTLWFCGroupSupport object
/// which identifies unique combination of alias and waveform table reference
/// on per vector bases used within the pattern.
class UTLGWidSupport : public UTLBaseWrapper {
public:

    // ---------------------------------------------------------------------------
    // General object support
    // ---------------------------------------------------------------------------

    /// Default constructor.
    /// Useful for creating array of GWid support objects.
    /// For normal usage, get the UTLGWidSupport from UTLWFCGroupSupport object.
    UTLGWidSupport();

    /// Creates new GWid support object given the identifier.
    /// Useful for creating UTLGWidSupport, if its identifier is known.
    /// For normal usage, get the UTLGWidSupport from UTLWFCGroupSupport object.
    UTLGWidSupport(const unsigned int gwidId);

    /// Copy constructor
    UTLGWidSupport(const UTLGWidSupport& ot);

    /// Assignment operator
    UTLGWidSupport& operator=(const UTLGWidSupport& ot);

    /// Destructor
    ~UTLGWidSupport();

    // ---------------------------------------------------------------------------
    // GWid specific services 
    // ---------------------------------------------------------------------------

    /// This method returns the UTLWFTNameSupport object that GWid is assigned to. <br>
    /// Returns invalid UTLWFTNameSupport object, if GWid is invalid.
    UTLWFTNameSupport GetWFTName() const;


    /// This method returns the Waveform Reference name (timeset name) for this Gwid. <br>
    /// Returns "" (empty) string, if GWid is invalid.
    UTL::StringS GetWFTRef() const;

    /// This method returns true in case the current GWid represents a PeriodDash ("-") timeset.<br>
    /// Returns false for invalid GWid object or if it's not a PeriodDash.
    bool IsPeriodDash() const;

    /// This method returns the AliasGroupId for the specified pin index. <br>
    /// Returns -1, if GWid or pin is invalid.
    int GetAliasGroupId(int pin) const;


    /// This method returns a concatenated set of aliases (part of AliasGroupId) as string for the specified pin.<br>
    /// Returns "" (empty) string, if GWid or pin is invalid.
    const UTL::StringS GetAliases(int pin) const;

    /// This method returns index identifier for current GWid. This value will be unique for each 
    /// unique GWid. Returns -1, if GWid is invalid.
    int GetCellId() const;
};

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLPatLabelSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLPatLabelSupport class - Class for pattern label (Plid) model support.
// ---------------------------------------------------------------------------

/// @brief %UTLPatLabelSupport class - Digital Model Support
/// The UTLPatLabelSupport class is sub-object of UTLPatternSupport object
/// which identifies pattern label information within the source pattern. <br>
/// Note: The value returned from GetID() is unique and zero based.
class UTLPatLabelSupport : public UTLBaseWrapper {
public:

    // ---------------------------------------------------------------------------
    // General object support
    // ---------------------------------------------------------------------------

    /// Default constructor.
    /// Useful for creating array of pattern label support objects.
    /// For normal usage, get the UTLPatLabelSupport from UTLBurstExecSupport or UTLPatternSupport object.
    UTLPatLabelSupport();

    /// Creates new pattern label support object given the identifier.
    /// Useful for creating UTLPatLabelSupport, if its identifier is known.
    /// For normal usage, get the UTLPatLabelSupport from UTLBurstExecSupport or UTLPatternSupport object.
    UTLPatLabelSupport(const unsigned int plId);

    /// Copy constructor
    UTLPatLabelSupport(const UTLPatLabelSupport& ot);

    /// Assignment operator
    UTLPatLabelSupport& operator=(const UTLPatLabelSupport& ot);

    /// Destructor
    ~UTLPatLabelSupport();

    // ---------------------------------------------------------------------------
    // PatLabel specific services
    // ---------------------------------------------------------------------------

    /// This method is used to return the pattern support object for current pattern label.<br>
    /// Returns invalid pattern support object, if pattern label is invalid.
    UTLPatternSupport GetPattern() const;


    /// This method returns the pattern label string.<br>
    /// Returns UTL_VOID, for invalid pattern label support object.
    UTL::StringS GetName() const;


    /// This method returns the number of source pattern vectors between start of
    /// pattern and start of this label in the given digital slice.<br>
    /// Returns -1, if pattern label is invalid.
    int GetStartVector(const UTLDigitalSlice& slice) const;


    /// This method returns the number of source pattern vectors between start of
    /// pattern and through this label in the given digital slice.<br>
    /// Returns -1, if pattern label is invalid.
    int GetEndVector(const UTLDigitalSlice& slice) const;

    /// This method returns the source pattern cycle count between start of
    /// pattern and the start of this label in the given digital slice. The count is
    /// determined by simulating the pattern execution.  <br>
    /// Returns -1, if pattern label is invalid or if the pattern is non-deterministic.
    int GetStartCount(const UTLDigitalSlice& slice) const;

    /// This method returns the source pattern cycle count between start of
    /// pattern and through this label in the given digital slice. The count is
    /// determined by simulating the pattern execution.  <br>
    /// Returns -1, if pattern label is invalid or if the pattern is non-deterministic.
    int GetEndCount(const UTLDigitalSlice& slice) const;

    /// This method returns true if the label is a global label. <br>
    /// Note: A label is defined as a global label, only if it's defined in all domains at the same frame boundry.
    bool IsGlobalLabel() const;

};


// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLPinListIdSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------



// ---------------------------------------------------------------------------
// UTLPinListIdSupport class - Class for PinList identifier model support.
// ---------------------------------------------------------------------------

/// @brief %UTLPinListIdSupport class - Digital Model Support
/// The UTLPinListIdSupport class provides an interface to the PinListId object.
/// This object represents the pins and pin order used for a pattern vector.
/// The PinListId is contained in the UTLVectorIdSupport object. <br>
/// Note: The value returned from GetID() is unique and zero based.
class UTLPinListIdSupport : public UTLBaseWrapper {

 public:
    // ---------------------------------------------------------------------------
    // General object support
    // ---------------------------------------------------------------------------

    /// Default constructor.
    /// Useful for creating array of vector identifier support objects.
    /// For normal usage, get the UTLPinListIdSupport from UTLVectorIdSupport object.
    UTLPinListIdSupport();

    /// Creates new UTLPinListIdSupport support object given the identifier.
    /// Useful for creating UTLPinListIdSupport, if its identifier is known.
    /// For normal usage, get the UTLPinListIdSupport from the UTLVectorIdSupport object.
    UTLPinListIdSupport(int pinListId);

    /// Copy constructor
    UTLPinListIdSupport(const UTLPinListIdSupport& other);

    /// Assignment operator
    UTLPinListIdSupport& operator=(const UTLPinListIdSupport& other);

    /// Destructor
    ~UTLPinListIdSupport();

    // ---------------------------------------------------------------------------
    // PinListId specific services
    // ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)
    
    /// This method returns the PinList name string.
    /// Will return UTL_VOID for vectors not using USeqPins or SubsetPins.
    UTL::StringS GetName() const;

    /// This method return all the Pins for this PinListId object. <br>
    /// Return value is valid pins, for valid PinListId. <br>
    /// Return value is invalid/empty pins, for invalid PinListId.<br>
    /// Note: Not all pins will be valid/installed for the physical driver. <br>
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
    const UTL::PinML GetPins() const;

#endif // !defined(STAND_ALONE)

    /// @cond DoNotProcess
    std::string GetNameString() const;
    std::vector<int> GetPinList() const;
    /// @endcond

};

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLVectorIdSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLVectorIdSupport class - Class for global vector identifer (VectorId) model support.
// ---------------------------------------------------------------------------

/// @brief %UTLVectorIdSupport class - Digital Model Support
/// The UTLVectorIdSupport class is sub-object of UTLPatternSupport object
/// which uniqly identifies the pattern vector (using WFTRef, Pins and GWid usage)
/// within the pattern using global vector identifier. <br>
/// Note: The value returned from GetID() is unique and zero based. <br>
///       This id is global vector id, converted from local vector is using GetLVectorIdToVectorIdLookup().
class UTLVectorIdSupport : public UTLBaseWrapper {
public:

    // ---------------------------------------------------------------------------
    // General object support
    // ---------------------------------------------------------------------------

    /// Default constructor.
    /// Useful for creating array of vector identifier support objects.
    /// For normal usage, get the UTLVectorIdSupport from UTLSrcPatVarSupport object.
    UTLVectorIdSupport();

    /// Creates new pattern vector identifier support object given the identifier.
    /// Useful for creating UTLVectorIdSupport, if its identifier is known.
    /// For normal usage, get the UTLVectorIdSupport from UTLSrcPatVarSupport object.
    UTLVectorIdSupport(const unsigned int gVecId);

    /// Copy constructor
    UTLVectorIdSupport(const UTLVectorIdSupport& ot);

    /// Assignment operator
    UTLVectorIdSupport& operator=(const UTLVectorIdSupport& ot);

    /// Destructor
    ~UTLVectorIdSupport();

    // ---------------------------------------------------------------------------
    // VectorId specific services
    // ---------------------------------------------------------------------------

    /// This method returns the UTLWFTNameSupport object that VectorId is created with. <br>
    /// Returns invalid UTLWFTNameSupport object, if VectorId is invalid.
    const UTLWFTNameSupport GetWFTName() const;
   
    /// This method returns the UTLGWidSupport object that VectorId is created with. <br>
    /// Returns invalid UTLGWidSupport object, if VectorId is invalid.
    const UTLGWidSupport GetGWid() const;

    /// This method returns the UTLDomainGWidSupport object that VectorId is created with. <br>
    /// Returns invalid UTLDomainGWidSupport object, if VectorId is invalid.
    const UTLDomainGWidSupport GetDomainGWid() const;

    /// This method returns the UTLPinListIdSupport object that VectorId is created with. <br>
    /// Returns invalid UTLPinListIdSupport object, if VectorId is invalid.
    UTLPinListIdSupport GetPinListId() const;

};


// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLPatternType class
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
/// @brief %UTLPatternType class - Pattern Types
/// The UTLPatternType class is pattern type object shared between object models
/// (which support various user pattern types) and physical drivers (for support
/// of instrument specific pattern variations).
class UTLPatternType
{
public:

    /// Constructor -
    /// contentId - unique identifier used by the generic pattern or the instrument physical driver to identify 
    ///             various pattern variations.  valid range for contentId is 0 <= contentId < 256.
    /// digTypeId - digital type identifier for the instrument pattern
    ///             valid range for digTypeId is 0 <= digTypeId < 256.
    /// dataRatio - data ratio (e.g., 1, 2, 4, ...) for the instrument pattern
    ///             valid range for dataRatio is 0 <= dataRatio < 256.
    UTLPatternType(unsigned int contentId, unsigned int digTypeId, unsigned int dataRatio);

    /// Copy constrcutor
    UTLPatternType(const UTLPatternType& ot);

    /// Assignment operator
    UTLPatternType& operator=(const UTLPatternType& ot);

    /// Destructor
    ~UTLPatternType();

    /// Returns true, if the PatternType is belongs to generic layer patterns. <br>
    /// Returns false, for the instrument pattern type variations.
    bool IsGenericType() const;

    /// Returns the content type for the current pattern type.
    /// If this object represents a generic pattern the return value will an enumeration from @ref UTLPatternContent.
    /// If this object represents an instrument specific pattern types its value is instrument specific known to its physical driver.
    int GetPatternContent() const;

    /// Returns non-zero digital type identifier (e.g., D96, XS, MPT, ...) for the current pattern variation.
    /// Only applicable for physical driver pattern type variation. Returns Src (=0) for generic pattern type variation.
    int GetDigitalTypeId() const;

    /// Returns non-zero data ratio (e.g., 1, 2, 4, ...) for the pattern variation type
    /// Only applicable for physical driver pattern type variation. Returns 0 for generic pattern type variation.
    int GetDataRatio() const;

    /// Returns a string representing the pattern type
    const char* GetName() const;

    /// @cond DoNotProcess
private:
    UTLPatternType();                  // Default constructor (not implemented)

    struct _bitfields_{
        unsigned int spare      : 6;     // reserved for future usage
        unsigned int generic    : 2;     // 1 for pattern type in generic driver layer, 2 for pattern type in physical driver layer, other values are reserved
        unsigned int content    : 8;     // Logic, Scan, Apg, Kap in generic driver layer or for source pattern, instrument specific in physical driver layer for instrument pattern
        unsigned int digTypeId  : 8;     // Src in generic driver layer, instrument specific in physical driver layer (Ex: D96, XS, MPT, etc.)
        unsigned int data_ratio : 8;     // 0 in generic driver layer, Non zero in physcail driver layer (Ex: 1, 2, 4, 8, etc.)
    };

    union {
        int pat_type;
        _bitfields_ fields;
    };
    /// @endcond
};

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLPatternSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTL_PatterLoadStatusFlags enum - Status flags of the Pattern model object
// ---------------------------------------------------------------------------
/// Pattern status enumeration used by @ref UTLPatternSupport model support object API.
enum UTL_PatternStatusFlags {
    UTL_PAT_SYNC             = 0x00000000,    ///< Pattern is in sync state, no reloading needed
    UTL_PAT_FORCE_RELOAD     = 0x00000001,    ///< User has requested a reload of the pattern
    UTL_PAT_PER_SITE_EXECUTE = 0x00000002,    ///< User has requested that current pattern can be be used in per-site execution
    UTL_PAT_GWID_OUT_OF_SYNC = 0x00080000     ///< GWids are out of sync
};

/// Micro-instruction reference types enumeration used by @ref UTLSrcPatVarSupport model support object API.
enum UTL_MicroRefType {
    UTL_MICRO_REF_JMP = 0,          ///< JMP -  vector contains a JMP micro instr
    UTL_MICRO_REF_JSR = 1,          ///< JSR - vector contains a JSR micro instr
    UTL_MICRO_REF_ENDLOOP_CPU = 2,  ///< ENDLOOP_CPU  - vector contains a ENDLOOP_CPU micro instr
};

/// Pattern block type enumeration used by @ref UTLSrcPatVarSupport model support object API.
enum UTL_SrcBlkType {
    UTL_NormalBlk,  ///< Normal pattern block, contains parallel vector data
    UTL_ScanBlk,    ///< Scan pattern block, contains scan chain data.
};

/// Pattern translation status enumeration used by @ref UTLPatternSupport model support object API.
enum UTL_PatternTranslationStatus {
    UTL_PatternTranslationOK  = 0,     ///< Translation OK
    UTL_PatternTranslationRequired = 1,///< Translation not required 
    UTL_PatternTranslationError = 2,   ///< Translation had an error
};



// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLPatternSupport class - Class for Pattern model support.
// ---------------------------------------------------------------------------

/// @brief %UTLPatternSupport class - Digital Model Support
/// The UTLPatternSupport class is pattern support class.
class UTLPatternSupport : public UTLBaseWrapper {
public:

    // ---------------------------------------------------------------------------
    // Pattern support: General object support
    // ---------------------------------------------------------------------------

    /// Default constructor.
    /// Useful for creating array of pattern support objects.
    /// For normal usage, use the UTLPatternSupport with identifier.
    UTLPatternSupport();

    /// Creates new pattern support object given the identifier.
    /// This is the most common way UTLPatternSupport object is created.
    UTLPatternSupport(const unsigned int patId);

    /// Copy constructor
    UTLPatternSupport(const UTLPatternSupport& ot);

    /// Assignment operator
    UTLPatternSupport& operator=(const UTLPatternSupport& ot);

    /// Destructor
    ~UTLPatternSupport();

    // ---------------------------------------------------------------------------
    // Pattern support: General services
    // ---------------------------------------------------------------------------


    /// This method returns the pattern name.
    /// Returns UTL_VOID, for invalid pattern support object.
    const UTL::StringS GetName() const;


    /// This method returns the PatternNamespace used by the pattern object.
    /// Returns invalid UTLPatternNameSpace, for invalid pattern object.
    const UTLPatternNamespaceSupport GetPatternNameSpace() const;

    // ---------------------------------------------------------------------------
    // Pattern support: Context support
    // ---------------------------------------------------------------------------

    /// This method returns a UTLDigitalSliceIter representing the Pattern object.
    UTLDigitalSliceIter GetDigitalSliceIter() const;

    /// This method returns the number of  digital slices that the Pattern object contains. <br>
    /// The number of slices for non multi-time-domain will be 1. <br>
    /// If the Pattern contains multi-time-domain patterns the number of slices will be > 1. <br>
    /// A return value of 0 is invalid.
    int GetNumDigitalSlices() const;


    /// This method return the number of domains within the Pattern object. <br>
    /// Return value = 1, for valid non multi-time-domain Pattern object. <br>
    /// Return value > 1, for valid multi-time-domain Pattern object. <br>
    /// Return value = 0, for invalid Pattern object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetNumDomains() const;

    /// This method returns the domain identifier for the domain at the specified domainIdx. <br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains(). <br>
    /// Return value = 0, for valid non multi-time-domain Pattern objects. <br>
    /// Return value > 0, for valid multi-time-domain Pattern objects. <br>
    /// Return value = -1, for invalid domainIdx or invalid Pattern object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetDomainId(int domainIdx) const;

    /// This method returns the domain name for the domain at the specified domainIdx. <br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains(). <br>
    /// Returns UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid Pattern object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    UTL::StringS GetDomainName(int domainIdx) const;

    /// This method returns the period ratio for the domain at the specified domainIdx. <br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains(). <br>
    /// Return value = 1, for valid non multi-time-domain Pattern object. <br>
    /// Return value >= 1, for valid multi-time-domain Pattern object. <br>
    /// Return value = -1, for invalid domainIdx or invalid Pattern object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetPeriodRatio(int domainIdx) const;

    /// This method returns the domain ratio for the domain at the specified domainIdx. <br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains(). <br>
    /// Return value = 1, for valid non multi-time-domain Pattern object. <br>
    /// Return value >= 1, for valid multi-time-domain Pattern object. <br>
    /// Return value = -1, for invalid domainIdx or invalid Pattern object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetDomainRatio(int domainIdx) const;

    /// This method return the number of data ratio variations for the domain at the specified domainIdx. <br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains(). <br>
    /// Return value = 1, for valid non multi-time-domain Pattern object. <br>
    /// Return value > 1, for valid multi-time-domain Pattern object. <br>
    /// Return value = -1, for invalid domainIdx or invalid Pattern object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetNumDataRatio(int domainIdx) const;

    /// This method returns the data ratio of the specified dataRatioIdx within the domain at domainIdx. <br>
    /// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains(). <br>
    /// The valid dataRatioIdx value is: 0 <= dataRatioIdx < GetNumDataRatio(domainIdx). <br>
    /// Return value = 1, for valid non multi-time-domain Pattern object. <br>
    /// Return value > 1, for valid multi-time-domain Pattern object. <br>
    /// Return value = -1, for invalid domainIdx or invalid dataRatioIdx or invalid Pattern object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
    int GetDataRatio(int domainIdx, int dataRatioIdx) const;

    // ---------------------------------------------------------------------------
    // Pattern support: Pin services
    // ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

    /// This method returns the Pins of the given digital slice of the Pattern object. <br>
    /// Return value is valid pins, for valid digSlice context. <br>
    /// Return value is invalid/empty pins, for invalid digSlice context or for invalid Pattern object. <br>
    /// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios. <br>
    ///       Not all pins will be valid/installed for the physical driver. <br>
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
    const UTL::PinML GetPins(const UTLDigitalSlice& digSlice) const;

#endif // !defined(STAND_ALONE)

    // ---------------------------------------------------------------------------
    // Pattern support: Contiguous Pattern services
    // ---------------------------------------------------------------------------

    /// This method returns the pattern loaded before the current pattern (if loaded contiguously). <br>
    /// Returns invalid UTLPatternSupport, if Pattern object is invalid or there is no previous contiguous pattern. <br>
    /// Note: Useful for identifying contiguous pattern linkages for evaluating/allocating.
    UTLPatternSupport GetFromPattern() const;

    /// This method returns the pattern loaded after the current pattern (if loaded contiguously). <br>
    /// Returns invalid UTLPatternSupport, if Pattern object is invalid or there is no after contiguous pattern. <br>
    /// Note: Useful for identifying contiguous pattern linkages for evaluating/allocating.
    UTLPatternSupport GetToPattern() const;

    /// This method returns the contiguous pattern identifier for current pattern. <br>
    /// Returns 0 (invalid contiguous identifier), if Pattern object is invalid or contigous identifier is not allocated.
    int GetPMID() const;

    // ---------------------------------------------------------------------------
    // Pattern support: Source Pattern object services
    // ---------------------------------------------------------------------------

    /// This method returns the source pattern variation for the given digital slice. <br>
    /// Returns invalid UTLSrcPatVarSupport, if Pattern object or domain identifer is invalid.
    UTLSrcPatVarSupport GetSourcePatternVar(const UTLDigitalSlice& digSlice) const;

    // ---------------------------------------------------------------------------
    // Pattern support: Instrument (Destination/Translation) Pattern object services
    // ---------------------------------------------------------------------------

    /// This method sets up the instrument specific pattern variations based on given UTLPatternTypes. <br>
    /// Return value = UTL_PatternTranslationError (invalid translation), if no translations were created. <br>
    /// Return value = UTL_PatternTranslationOK (translation setup), good status, setup complete, translations required. <br>
    /// Return value = UTL_PatternTranslationRequired (translation required), good status, setup complete, translations required. <br>
    /// Set the translateAliases parameter to true, if aliases changes require translation of the pattern.
    UTL_PatternTranslationStatus SetupForInstrumentTranslation(const UTLDigitalSlice& digSlice, const std::vector<UTLPatternType>&, bool translateAliases, bool& initial_translation, int& translation_id);

    /// Sets the TranslationStatus for the current translation. The instrument driver needs to call this after the
    /// translation is compiete to inform the generic pattern the status of the translation.
    void SetTranslationStatus(UTL_PatternTranslationStatus status);

    /// This method returns the  instrument specific pattern variation for the given digital slice using. 
    /// the patType parameter as the target pattern type. If the digitalTypeOnly parameter is true,
    /// the search will only use the digitalid componet of the patType and will returnn the first 
    /// UTLInstrPatVarSupport found for that digitalId. <br>   
    /// Returns invalid UTLInstrPatVarSupport if Pattern object or domain identifer is invalid.
    UTLInstrPatVarSupport GetTranslatedPatternVar(const UTLDigitalSlice& digSlice, const UTLPatternType& patType, bool digitalTypeOnly = false) const;

    // ---------------------------------------------------------------------------
    // Pattern support: Other services
    // ---------------------------------------------------------------------------

    /// This method is used to return the status flags for the Pattern object.
    /// Example of flags: UTL_PAT_GWID_OUT_OF_SYNC
    UTL_PatternStatusFlags GetPatternStatus() const;

    /// Check the count values passed in the value parameter to see if they are valid
    /// for the ActiveSites and set the siteValues parameter.  The staus will be true 
    /// if all the values for the  current ActiveSites are valid. If the values are not 
    /// valid an error message will be displayed and the return status will be false.
    bool GetAndCheckCountValues(const UTL::UnsignedM &value, unsigned int  minCount, unsigned int maxCount, const char* apiName, std::vector<unsigned int>& siteValues);

    /// Update the loop count value at the specified vector location
    /// The vector offset is the offset in terms of the source pattern object.
    /// This method only updates the value in the SegmentLookup object, the work-space
    /// is left unchanged.  <br>
    /// Note the siteValues are returned from the UTLPatternSupport::GetAndCheckCountValues method.
    //------------------------------------------------------------------------------------------
    void ChangeSegLookupLoopValue(const UTLDigitalSlice& digSlice, int src_offset, const char* errMsg, const std::vector<unsigned int>& siteValues);

    /// Update the rpt count value at the specified vector location
    /// The vector offset is the offset in terms of the source pattern object.
    /// This method only updates the value in the SegmentLookup object, the work-space
    /// is left unchanged.  <br>
    /// Note the siteValues are returned from the UTLPatternSupport::GetAndCheckCountValues method.
    void ChangeSegLookupRptCountValue(const UTLDigitalSlice& digSlice, int src_offset, const char* errMsg, const std::vector<unsigned int>& siteValues);

    /// Returns true if the sepcified vector location (in terms of the source pattern object)
    /// contains a rpt micro-instruction
    bool ValidRptLocation(const UTLDigitalSlice& digSlice, int src_offset);

    /// Returns true if the sepcified vector location (in terms of the source pattern object)
    /// contains a loop micro-instruction.
    bool ValidLoopCountLocation(const UTLDigitalSlice& digSlice, int src_offset);

    /// Returns true if the sepcified vector location (in terms of the source pattern object)
    /// contains a loop or LCn micro-instruction (ie., LoopA, LoopB, LCA, LCC etc.).  The 
    /// containsLoopInstr parameter will be true if the instruction was a Loop (ie., LoopA, LoopB, etc.)
    bool ValidLoopCountLocation(const UTLDigitalSlice& digSlice, int src_offset, bool& containsLoopInstr);

    /// This method returns 1 if there are at least req_cycles between the start_vec and the
    /// end_vec (if includeEndVec = false, the check will not include the count of the endVec)
    /// It returns 0 if there are not at least req_cycles between the vectors and it
    /// returns -1 if it cannot be determined how many cycles are between the start and stop
    /// vectors (this will occur if there are jmps/jsr/jsri or cjmps which use any COND other
    /// than counters). The return value will be -2 if there are not at least req_cycles beween
    /// the the vectors and the simulation ended because of a stop micro-instruction.
    int CheckCyclesBetweenVecs(const UTLDigitalSlice& digSlice, int start_vec, int end_vec, int req_cycles, bool includeEndVec);

    /// Returns the DomainID for the specified SyncRefId.
    int GetSyncRefDomainId(const unsigned int syncrefid);

    // ---------------------------------------------------------------------------
    // Pattern support: Static services
    // ---------------------------------------------------------------------------

    /// Static method to convert the digital type name to digital type identifier.
    static unsigned int GetDigitalTypeId(const char *digitalTypeName);

    /// Static method to convert the digital type identifier to digital type name.
    static const char* GetDigitalTypeIdName(const unsigned int);

    /// Static method to register a DigitalType name with the test program ojbect.
    /// Used by digital type drivers to report their DigitalType names to the system.
    /// Installed is set to false in the PreInitialize method of the driver, to report
    /// the name and report it as uninstalled.  Then when the driver calls Initialize
    /// RegisterDigitalTypeName is called again and installed is true because the
    /// driver is now installed.
    static void RegisterDigitalTypeName(const char* digitalTypeName, bool installed);

    /// Static method to return the syncref name the corresonds to the specified SyncRefId identifier.
    static const char* GetSyncRefName(const unsigned int);
    
    /// Static method to convert the SyncRef name to SyncRefId identifier.
    static unsigned int GetSyncRefId(const char *syncRefName);

    // Validates the specified Pattern for the active context, Returns the PatternID for the pattern
    // and the Pattern Labelid if the name contained a label. The PatternID will be >= 0 if the 
    // Pattern exists and is in the current active context and the label (if supplied) is valid. 
    // Also the LabelId will be >= 0, if the label is in the pattern.  
    static int ValidatePattern(const UTL::StringS &PatName, const UTL::StringS &MethodName, int& LabelId);

    // Validates the specified Pattern for the active context, Returns the PatternID for the pattern
    // and the Pattern Labelid if the name contained a label. The PatternID will be >= 0 if the 
    // Pattern exists and is in the current active context and the label (if supplied) is valid. 
    // Also the LabelId will be >= 0, if the label is in the pattern.  
    static int ValidatePattern(const UTL::StringM &PatName, const UTL::StringS &MethodName, UTL::IntM& LabelId);

    /// Update the global PinReferenceInfo if the global object is dirty. This should be called
    /// before calling GetPinReferenceInfo to make sure the data is current.
    static void UpdatePinReferenceInfo(const char* refname);

    /// Returns ReferenceType and pins that are associated with the specified Pin Reference
    /// name.  This method is called within context, the PinReference info is scoped per PatSetup.
    static UTL_ReferenceType GetPinReferenceInfo(const char* refname, UTL::PinML& pins);

    /// Validates the pins defined for the specified Pin reference name in the pattern obejct 
    /// contain the pins that are defined in the PatternSetup object. If the pins are not valid
    /// invalid_pins with be returned as true.  Also returns the user pins from the PatternSetup
    /// object, the mux mode type, and pin reference type.
    static UTL_ReferenceType ValidatePinReferenceInfo(const char* refname, UTL::PinML& user_pins,
                                                     bool &invalid_pins, UTL_MuxModeType& mux_mode);


    /// @cond DoNotProcess
    // Get the system pipeline numbers based on the installed digital
    static bool tr_sp_using_hw ();

    /// @endcond

    /// Returns the value of the send pipleline based on all the instruments used by this
    /// pattern. This is used to load the rpt value for vectors which use them, RPT SendPipeline,
    /// micro-instruction.
    int GetPatternSendPipeline();

    /// Returns the value of the match pipleline based on all the instruments used by this
    /// pattern. This is used to load the rpt value for vectors which use the, RPT MatchPipeline,
    /// micro-instruction.
    int GetPatternMatchPipeline();

    /// Tells the generic pattern object what the sendPipeline requirements are for
    /// this instrument (used by SetupPatternTranslation method of the instrument
    /// specific pattern object).
    void SetPatternSendPipeline(int sendPipeline);

    /// Tells the generic pattern object what the matchPipeline requirements are for
    /// this instrument (used by SetupPatternTranslation method of the instrument
    /// specific pattern object).
    void SetPatternMatchPipeline(int matchPipeline);
    static int GetVectorBlockSize();

    // returns rev check value used by TS revision check unit tests
    int GetUnitTestRevCheckValue();

    /// @cond DoNotProcess
    private:
    static std::vector<std::string> DigitalTypeNames;
    static std::vector<std::string> DigitalTypeNamesUnInstalled;
    /// @endcond

};

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLSrcPatVarSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

class MicroInstParser;
// ---------------------------------------------------------------------------
// UTLPatternMicroInstrData class - Class for source pattern micro-instruction data 
// model support.
// ---------------------------------------------------------------------------

/// @brief %UTLPatternMicroInstrData class - Digital Model Support
/// The UTLPatternMicroInstrData class is pattern support class which contains
/// the content of a micro-instruction.  It is returned by the @ref UTLSrcPatVarSupport
/// class for the GetMicroInstrData API. <br>
/// Note: the instruction type enum and operand enums are defined in UTLCommonPatTypes.h

class UTLPatternMicroInstrData {
public:
    /// default construtor, creates empty object
    UTLPatternMicroInstrData();

    /// destructor
    ~UTLPatternMicroInstrData();
    void Clear();

    /// Copy constructor
    UTLPatternMicroInstrData& operator=(const UTLPatternMicroInstrData& ot);

    /// Compare the contens of the object, check to see the objects are identical.
    bool operator==(const UTLPatternMicroInstrData& ot) const;

    /// Returns true if ot object is less than this object. Used so the UTLPatternMicroInstrData
    /// can be put into an std::map container.
    bool operator<(const UTLPatternMicroInstrData& ot) const;

    /// Returns an unsigned int that represents the micro-instruction. The UTLGenericMicroInstr enum defines
    /// the contents of the instructions. <br>
    /// Note this value can contain more that one instruction. For example
    /// if the user instruction was <RPT 10, CA-->, the return value would be 0x0000010B 
    /// (0x0000000B = UTL_GENERIC_REPEATk for the RPT, and 0x00000100 = UTL_GENERIC_DCA for the CA--).
    unsigned int GetInstr() const;

    /// Returns the operand to the micro-instruction, The contents of the operand is dependent on the 
    /// instruction type (e.g., for the COND micro-instruction the operand will be one of the values in
    /// the UTLMicroInstrConditions enum,, the operand for RPT will be an unsigned int value, etc,). 
    unsigned int GetOperand() const;

    /// Returns an unsigned int which has bit fields for each of the PinReference types that are used
    /// in this micro-instruction. The PinReference instruction bits are defined in UTLPinReferenceInstrs.
    /// If the micro-instruction contains more than one pin reference multiple bits will be set.For example,
    /// if the micro-instruction is <NEXT Ref1, HOLD Ref2>, the value will be 0x00000C00, 0x00000400 for 
    /// the NEXT  and 0x00000800 for the HOLD.
    unsigned int GetPinReferenceInstrs() const;

    /// Returns a string which represents the micro-instruction.
    std::string GetInstStr() const;

    /// Returns true if the instruction is NOP
    bool IsNOP() const;

    /// Returns true if the instruction uses the RPT SendPipeline syntax
    bool ContainsSendPipeline() const;

    /// Returns true if the instruction uses the RPT MatchPipeline syntax
    bool ContainsMatchPipeline() const;

    /// Returns true if the instruction is a RPT micro-instruction that is not combined
    /// with any other instructions.
    bool IsRptOnly() const;

    /// Returns true if the instruction is a RPT micro-instruction that is combined
    /// with other instructions (e.g., <RPT 10, CC-->
    bool IsRptWithOther() const;

    ///  Returns true if the instruction is not a RPT or NOP only.
    bool IsCategoryOther() const;

    ///  Returns true if the instruction contains a START PinReference instruction.
    bool ContainsStart() const { return startused.size() > 0; }

    ///  Returns true if the instruction contains a BEXT PinReference instruction.
    bool ContainsNext()  const { return nextused.size() > 0; }

    ///  Returns true if the instruction contains a HOLD PinReference instruction.
    bool ContainsHold()  const { return holdused.size() > 0; }

    ///  Returns true if the instruction contains a ALIGN PinReference instruction.
    bool ContainsAlign() const { return alignused.size() > 0; }

    ///  Returns true if the instruction contains a TRIG Syncref instruction.
    bool ContainsTrig()  const { return trigused.size() > 0;}

    ///  Returns true if the instruction contains a RESYNC Syncref instruction.
    bool ContainsResync()  const { return resyncused.size() > 0; }
    
    /// Returns a set of integers, one integer for each PinRefrence which uses the NEXT instruction.
    /// The integers contained in this set are the Pin Reference identifiers that represent
    ///.the PinReference defined in the pattern.
    const std::set<int>& GetNextUsed() const;

    /// Returns a set of integers, one integer for each PinRefrence which uses the HOLD instruction.
    /// The integers contained in this set are the Pin Reference identifiers that represent
    ///.the PinReference defined in the pattern.
    const std::set<int>& GetHoldUsed() const;

    /// Returns a set of integers, one integer for each PinRefrence which uses the START instruction.
    /// The integers contained in this set are the Pin Reference identifiers that represent
    ///.the PinReference defined in the pattern.
    const std::set<int>& GetStartUsed() const;

    /// Returns a set of integers, one integer for each PinRefrence which uses the ALIGN instruction.
    /// The integers contained in this set are the Pin Reference identifiers that represent
    ///.the PinReference defined in the pattern.
    const std::set<int>& GetAlignUsed() const;

    /// Returns a set of integers, one integer for each Syncref which uses the TRIG instruction.
    /// The integers contained in this set are the Syncref identifiers that represent
    ///.the Syncrefs defined in the pattern.
    const std::set<int>& GetTrigUsed() const;

    /// Returns a set of integers, one integer for each Syncref which uses the RESYNC instruction.
    /// The integers contained in this set are the Syncref identifiers that represent
    ///.the Syncrefs defined in the pattern.
    const std::set<int>& GetResyncUsed() const;
    
    /// Returns the label name associated with reference instructions (i.e., JMP label1)
    const char* GetLabelName()  { return labelname.c_str(); }
    int GetLabelOffset()        { return labeloffset; }

    
    /// Display the contents of the object.
    void DebugDump() const;
    
// @cond INTERNAL
    UTLPatternMicroInstrData(MicroInstParser* parser, const UTLSrcPatVarSupport& srcPatLV, const char*label_name, int label_ofset);     
    UTLPatternMicroInstrData(unsigned int inst, unsigned int operand);

 private:

    std::string GetType1Str() const;
    std::string GetType2Str() const;
    std::string GetPinReferenceStr() const;
    
    friend class UTLSrcPatVarSupport;
    
    unsigned int                  instr;
    unsigned short                pinRefInstrs;
    unsigned int                  value;
    bool                          sendPipeline;
    bool                          matchPipeline;

    std::set<int>                 trigused;  // contains an integer for each TriggerRefId that is used in a EVTRIG trefname instr
    std::set<int>                 resyncused;  // contains an integer for each TriggerRefId that is used in a EVSYNC trefname instr
    std::set<int>                 startused; // contains an integer for each PinReferenceId that is used in a START dspcontrolref instr
    std::set<int>                 nextused;  // contains an integer for each PinReferenceId that is used in a NEXT dspcontrolref instr
    std::set<int>                 holdused;  // contains an integer for each PinReferenceId that is used in a HOLD dspcontrolref instr
    std::set<int>                 alignused;  // contains an integer for each PinReferenceId that is used in a ALIGN instr
    std::string                   labelname;
    int                           labeloffset;
/// @endcond
    
};


/// UTLScanLoadSupportData struct used by @ref UTLSrcPatVarSupport support object API.
struct UTLScanLoadSupportData
{
    UTLScanLoadSupportData(int srcVec, int chainSize): SrcVec(srcVec), ChainSize(chainSize) {}
    int SrcVec;     ///< Source Vector Offset of scan chain.
    int ChainSize;  ///< Number of elements in the scan chain on this vector.
};

class UTLInstrVarCacheObj;
class UTLSrcPatVarCacheObj;

// ---------------------------------------------------------------------------
// UTLSrcPatVarSupport class - Class for source pattern variation model support.
// ---------------------------------------------------------------------------

/// @brief %UTLSrcPatVarSupport class - Digital Model Support
/// The UTLSrcPatVarSupport class is the source pattern variation support class.
/// The source pattern variation is created for each source pattern domain.
/// For non multi-time-domain there is single source pattern variation.
/// For multi-time-domain there is single source pattern variation per domain.
/// 
/// For normal usage, the UTLSrcPatVarSupport is obtained from UTLPatternSupport.
/// Use GetDigitalSliceIter() to iterate over data ratios within the source pattern.
/// <br>
/// Note: A pin of source pattern might need translation to multiple digital types.
///       Use GetValidDigitalTypePins() to get list of all valid pins for a digital type.
/// 
/// @code
/// void my_source_pattern_task(const int srcPatVarId)
/// {
///     UTLSrcPatVarSupport SrcPatSupport(srcPatVarId);
///     int digTypeId = UTLPatternSupport::GetDigitalTypeId("XS");
///     UTLDigitalSliceIter dsIter = SrcPatSupport.GetDigitalSliceIter();
///     for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
///         ...
///         ...
///         std::vector<int> validPins;
///         int numPins = SrcPatSupport.GetValidDigitalTypePins(*dsIter, digTypeId, validPins);
///         if (numPins == 0) continue; // no pins for the given data ratio pattern slice for the digital type
///         for (int pIdx = 0; pIdx < numPins; ++pIdx) {
///             std::vector<int> pinLCellToGCellLU = SrcPatSupport.GetLCellIdToGCellIdLookup(validPins[pIdx]);
///             ...
///         }
///         ...
///     }
///     ...
/// }
/// @endcode
class UTLSrcPatVarSupport : public UTLBaseWrapper {
public:

    enum PinListType {
        UTL_PAT_SRC_SUBSET_PIN_TYPE,      /**< SubsetPins type pinlist */
        UTL_PAT_SRC_USEQ_PIN_TYPE         /**< USeqPins type pinlist   */
    };

    // ---------------------------------------------------------------------------
    // Source Pattern Variation support: General object support
    // ---------------------------------------------------------------------------

    /// Default constructor.
    /// Useful for creating array of pattern support objects.
    /// For normal usage, the UTLSrcPatVarSupport is obtained from UTLPatternSupport.
    UTLSrcPatVarSupport();

    /// Creates new pattern support object given the identifier.
    /// For normal usage, the UTLSrcPatVarSupport is obtained from UTLPatternSupport.
    UTLSrcPatVarSupport(const unsigned int srcPatVarId);

    /// Copy constructor
    UTLSrcPatVarSupport(const UTLSrcPatVarSupport& ot);

    /// Assignment operator
    UTLSrcPatVarSupport& operator=(const UTLSrcPatVarSupport& ot);

    /// Destructor
    ~UTLSrcPatVarSupport();

    // ---------------------------------------------------------------------------
    // Source Pattern Variation support: General services
    // ---------------------------------------------------------------------------


    /// This method returns the pattern name. <br>
    /// Returns UTL_VOID, for invalid source pattern support object.
    const std::string GetName() const;
    // const UTL::StringS GetName() const;

    /// This method returns the pattern MameSpace support object for pattern. <br>
    /// Returns invalid UTLPatternNameSpace, for invalid source pattern.
    const UTLPatternNamespaceSupport GetPatternNameSpace() const;

    /// This method returns the parent pattern support object. <br>
    /// Returns invalid UTLPatternSupport, for invalid source pattern.
    UTLPatternSupport GetParent() const;

    /// This method returns the source pattern type. <br>
    /// Returns invalid UTLPatternType, for invalid source pattern. <br>
    /// Note: Use GetPatternContent() identifies the pattern type (e.g., Logic, Scan, ...).
    UTLPatternType GetPatternType() const;


    /// Returns the translation type for current pattern
    UTL_TranslationType GetTranslationType() const;

    /// This method return the translation vector for partial translation. <br>
    /// Returns -1, if partial translation is not valid for the instrument pattern.
    int GetTranslationVec() const;


    // APIs for DomainGWid support

    /// This method is used to return a set of DomainGWid for the source pattern.
    /// Use UTLDomainGWidSupport to get per slice GWids for given DomainGWid. <br>
    /// Returns empty set, for invalid source pattern or if pattern does not contain DomainGWid.
    void GetGWidsByDomain(std::set<unsigned int>& domainGWidSupport) const;

    /// This method is used to return the per vector local DomainGWid for given blockNum.
    /// Use UTLDomainGWidSupport to get per slice GWids for given DomainGWid. <br>
    /// The valid blockNum value is: 0 <= blockNum < GetNumBlocks(). <br>
    /// Note: The returned vector identifier is local to the pattern. To use it for UTLDomainGWidSupport, <br>
    ///       first convert it from local to global domain direction identifier using GetLDomainGWidToDomainGWidLookup() lookup.<br>
    /// Returns empty vector, for invalid source pattern, blockNum or if pattern does not contain DomainGWid.
    void GetVectorGWidsByDomain(int blockNum, std::vector<unsigned int>& domainGWidSupport) const;

    /// This method is used to return a set of GWids for the given digital slice of the pattern.
    /// Use UTLGWidSupport object to get additional information for given GWid. <br>
    /// Returns empty set, for invalid source pattern, digital slice or if pattern does not contain GWid.
    void GetGWidsBySlice(const UTLDigitalSlice& digSlice, std::set<unsigned int>& gwidSupport) const;

    /// This method returns vector of GWid identifier (one per vector) for given digital slice block of source pattern.
    /// The valid blockNum value is: 0 <= blockNum < GetNumDigitalSliceBlocks(). <br>
    /// Returns empty vector, if either the blockNum or source pattern is invalid or pattern does not contain GWid identifiers. <br>
    /// Note: The returned vector identifier is local to the pattern. To use it for UTLGWidSupport, <br>
    ///       first convert it from local to global GWid identifier using GetLGWidToGWidLookup() lookup. <br>
    ///       Use UTLGWidSupport for getting more information given the global vector identifier.
    void GetVectorGWidsBySlice(const UTLDigitalSlice& digSlice, int blockNum, std::vector<unsigned int>& gwidSupport) const;

    /// This method returns the  local GWID identifier to global GWID identifier lookup. <br>
    /// Note: local GWID identifier is local to current pattern. <br>
    ///       global GWID identifier is its equivalent identifier in the test program scope. <br>
    /// Normally used to convert local identifier returned by GetVectorGWidsBySlice() to equivalent global identifier. <br>
    /// Returns empty vector, for invalid source pattern or if pattern does not contain GWID identifiers.
    std::vector<unsigned int> GetLGWidToGWidLookup() const;

    /// This method returns the local domain GWID identifier to global domain GWID identifier lookup. <br>
    /// Note: local domain GWID identifier is local to current pattern. <br>
    ///       global domain GWID identifier is its equivalent identifier in the test program scope .<br>
    /// Normally used to convert local identifier returned by GetVectorGWidsByDomain() to equivalent global identifier. <br>
    /// Returns empty vector, for invalid source pattern or if pattern does not contain domain GWID identifiers.
    std::vector<unsigned int> GetLDomainGWidToDomainGWidLookup() const;


    // APIs for DomainPatSelId support

    /// This method is used to return a set of DomainPatSelId for the source pattern.
    /// Use UTLDomainPatSelIdSupport to get per slice PatSelIds for given DomainPatSelId. 
    /// Returns empty set, for invalid source pattern or if pattern does not contain DomainPatSelId.
    void GetPatSelIdsByDomain(std::set<unsigned int>& domainPatSelIdSupport) const;

    /// This method is used to return the per vector local DomainPatSelId for given blockNum.
    /// Use UTLDomainPatSelIdSupport to get per slice PatSelIds for given DomainPatSelId. <br>
    /// The valid blockNum value is: 0 <= blockNum < GetNumBlocks(). <br>
    /// Note: The returned vector identifier is local to the pattern. To use it for UTLDomainPatSelIdSupport,<br>
    ///       first convert it from local to global domain direction identifier using GetLDomainPSelIdToDomainPSelIdLookup() lookup. <br>
    /// Returns empty vector, for invalid source pattern, blockNum or if pattern does not contain DomainPatSelId.
    void GetVectorPatSelIdsByDomain(int blockNum, std::vector<unsigned int>& domainPatSelIdSupport) const;

    /// This method is used to return a set of PatSelId for the given digital slice of the pattern.
    /// Use UTLPatSelectSupport to get additional information for given PatSelId <br>
    /// Returns empty set, for invalid source pattern, digital slice or if pattern does not contain PatSelId.
    void GetPatSelIdsBySlice(const UTLDigitalSlice& digSlice, std::set<unsigned int>& patSelIdSupport) const;

    /// This method returns a vector of pattern select identifier (one per vector) for given digital slice block of source pattern.<br>
    /// The valid blockNum value is: 0 <= blockNum < GetNumDigitalSliceBlocks().
    /// Returns empty vector, if either the blockNum or source pattern is invalid or pattern does not contain pattern select identifiers.<br>
    /// Note: The returned vector identifier is local to the pattern. To use it for UTLPatSelectSupport,<br>
    ///       first convert it from local to global pattern select identifier using GetLPSelIdToPSelIdLookup() lookup.<br>
    /// Note: Use UTLPatSelectSupport for getting more information given the global pattern select identifier.
    void GetVectorPatSelIdsBySlice(const UTLDigitalSlice& digSlice, int blockNum, std::vector<unsigned int>& patSelIdSupport) const;

    /// This method returns the local pattern select identifier to global pattern select identifier lookup.<br>
    /// Note: local pattern select identifier is local to current pattern.<br>
    ///       global pattern select identifier is its equivalent identifier in the test program scope. <br>
    /// Normally used to convert local identifier returned by GetVectorPatSelIdsBySlice() to equivalent global identifier. <br>
    /// Returns empty vector, for invalid source pattern or invalid pin.
    std::vector<unsigned int> GetLPSelIdToPSelIdLookup() const;

    /// This method returns the local domain pattern select identifier to global domain pattern select identifier lookup. <br>
    /// Note: local domain pattern select identifier is local to current pattern. <br>
    ///       global domain pattern select identifier is its equivalent identifier in the test program scope.<br>
    /// Normally used to convert local identifier returned by GetVectorPatSelIdsByDomain() to equivalent global identifier.<br>
    /// Returns empty vector, for invalid source pattern or if pattern does not contain domain pattern select identifiers.
    std::vector<unsigned int> GetLDomainPSelIdToDomainPSelIdLookup() const;

    // APIs for DomainDirId support

    /// This method is used to return a set of DomainDirId for the source pattern.
    /// Use UTLDomainDirIdSupport to get per slice DirIds for given DomainDirId.
    /// Returns empty set, for invalid source pattern or if pattern does not contain DomainDirId.
    void GetDirIdsByDomain(std::set<unsigned int>& domainDirIdSupport) const;

    /// This method is used to return the per vector local DomainDirId for given blockNum. <br>
    /// Use UTLDomainDirIdSupport to get per slice DirId for given DomainDirId. <br>
    /// The valid blockNum value is: 0 <= blockNum < GetNumBlocks(). <br>
    /// Note: The returned vector identifier is local to the pattern. To use it for UTLDomainDirIdSupport, <br>
    ///       first convert it from local to global domain direction identifier using GetLDomainDirIdToDomainDirIdLookup() lookup.<br>
    /// Returns empty vector, for invalid source pattern, blockNum or if pattern does not contain domain DomainDirId.
    void GetVectorDirIdsByDomain(int blockNum, std::vector<unsigned int>& domainDirIdsSupport) const;

    /// This method is used to return a set of DirId for the given digital slice of the pattern.
    /// Use UTLDirIdSupport object to get additional information for given DirId.
    /// Returns empty set, for invalid source pattern, digital slice or if pattern does not contain DirId.
    void GetDirIdsBySlice(const UTLDigitalSlice& digSlice, std::set<unsigned int>& dirIdSupport) const;

    /// This method returns a vector of direction identifier (one per vector) for given digital slice block of source pattern.<br>
    /// The valid blockNum value is: 0 <= blockNum < GetNumDigitalSliceBlocks().<br>
    /// Returns empty vector, if either the blockNum or source pattern is invalid or pattern does not contain direction identifiers. <br>
    /// Note: The returned vector identifier is local to the pattern. To use it for UTLDirIdSupport, <br>
    ///       first convert it from local to global direction identifier using GetLDirIdToDirIdLookup() lookup.<br>
    /// Note: Use UTLDirIdSupport for getting more information given the global vector identifier.
    void GetVectorDirIdsBySlice(const UTLDigitalSlice& digSlice, int blockNum, std::vector<unsigned int>& dirIdSupport) const;

    /// This method returns the local direction identifier to global direction identifier lookup. <br>
    /// Note: local direction idntifier is local to current pattern.<br>
    ///       global direction identifier is its equivalent identifier in the test program scope.<br>
    /// Normally used to convert local identifier returned by GetVectorDirIdsBySlice() to equivalent global identifier.<br>
    /// Returns empty vector, for invalid source pattern.
    std::vector<unsigned int> GetLDirIdToDirIdLookup() const;

    /// This method returns the local domain direction identifier to global domain direction identifier lookup. <br>
    /// Note: local domain direction idntifier is local to current pattern.<br>
    ///       global domain direction identifier is its equivalent identifier in the test program scope.<br>
    /// Normally used to convert local identifier returned by GetVectorDirIdsByDomain() to equivalent global identifier.<br>
    /// Returns empty vector, for invalid source pattern or if pattern does not contain domain direction identifiers.
    std::vector<unsigned int> GetLDomainDirIdToDomainDirIdLookup() const;

    /// This method returns the local cell id to namespace cell id lookup for given pin.<br>
    /// Note: local cell id is local to current pattern.<br>
    ///       namespace cell id is its equivalent id in the pattern namespace.<br>
    /// Returns empty vector, for invalid source pattern or invalid pin.
    std::vector<int> GetLCellIdToCellIdLookup(const int pin) const;

    /// This method return the local cell id to global cell id lookup for given pin.<br>
    /// Note: local cell id is local to current pattern.<br>
    ///       global cell id is its equivalent id in the test program scope.<br>
    /// Returns empty vector, for invalid source pattern or invalid pin.
    std::vector<unsigned int> GetLCellIdToGCellIdLookup(const int pin) const;

    /// This method returns the local vector id to global vector id lookup.<br>
    /// Note: local vector id is local to current pattern.<br>
    ///       vector id is its equivalent id in the test program scope.<br>
    /// Returns empty vector, for invalid source pattern.
    std::vector<int> GetLVectorIdToVectorIdLookup() const;

    /// This method returns the number of vectors (size) in the soruce pattern.
    /// Returns -1, for invalid source pattern.  If blk_type == UTL_ScanBlk
    /// the number of scan elements in the pattern will be returned otherwise
    /// the number of user vectors in the pattern will be returned.
    int GetPatternSize(UTL_SrcBlkType blk_type = UTL_NormalBlk) const;

    /// This method returns the number of blocks in the source pattern.
    /// Returns 0, for invalid source pattern.  If blk_type == UTL_ScanBlk
    /// the number of scan blocks will be returned otherwise the
    /// number of Normal (parallel) vector blocks will be returned.
    int GetNumBlocks(UTL_SrcBlkType blk_type = UTL_NormalBlk) const;

    /// This method returns the number of blocks in the source pattern for given digital slice.<br>
    /// Returns 0, for invalid source pattern.  If blk_type == UTL_ScanBlk <br>
    /// the number of scan blocks will be returned otherwise the
    /// number of Normal (parallel) vector blocks will be returned.<br>
    /// Note: Use this API for identifying number of blocks to use for the following APIs:<br>
    ///       void GetVectorPatSelIdsBySlice(const UTLDigitalSlice&, int, std::vector<unsigned int>&);<br>
    ///       void GetVectorDirIdsBySlice(const UTLDigitalSlice&, int, std::vector<unsigned int>&);<br>
    ///       int GetVectorData(int, UTL_SrcBlkType, int, short int*, int, bool, bool, bool);
    int GetNumDigitalSliceBlocks(const UTLDigitalSlice& digSlice, UTL_SrcBlkType blk_type = UTL_NormalBlk) const;

    /// This method returns the number of labels in the source pattern.
    /// Returns 0, for invalid source pattern.
    bool ContainsLabels() const;


    /// This method returns a vector of cellids that are used by the specified pin in the
    /// source PatternLV. <br> 
    /// Note: the UTLPatternNamespaceSupport object can be used to get the contents of the Cell. <br>
    /// Returns true if everything goes well.
    bool GetCellIds(int pin, std::set<int> &cellIds) const;

    // Returns true if the alias for a pin have different alias for one or more data
    // ratio elements (e.g. for DataRatio 8 if any of the 8 aliases for that vector on
    // a pin are different this method will return true. This is used for Data Ratio
    // translations for HW that does not support HW DataRatio > 1.
    bool DataRatioAliasesDiffer();

    /// Returns the name of a PinReference given the index.
    const char* GetPinReferenceNameByIndex(int index) const;

    /// This method returns the name of an pgid used for error reporting.
    const char* GetPinName(int pin) const;

    /// This method returns the label name at the specified vector offset and label_index.
    const char* GetLabel(int vector_offset, int label_index = 0) const;
    
    /// This method returns the number of labels on the specified vector.
    int GetNumLabels(int vector_offset) const;

    /// This method returns the number of micro-instruction references that are contained
    /// int the pattern. The micro-instruction references contain the information needed to
    /// resolve the labels used by micro-instructions in the pattern.
    int GetNumMicroInstrRefs() const;
    
    //--------------------------------------------------------------------------------
    // Returns data from Reference Table.
    //--------------------------------------------------------------------------------
    /// Returns the micro=instruction reference information. This information includes the following: <br>
    /// refname - The reference name (label name being resolved) <br>
    /// offset  - The offest from the begining of the source pattern object where the reference is used.<br>
    /// resolved_addr - The location where the reference label is found in the resolving pattern object.<br>
    /// ref_type - This is the type of reference i.e., JMP, JSR or ENDLOOOP_CPU <br>
    /// The return value of the method is the UTLSrcPatVarSupport object where the label is resolved.
    UTLSrcPatVarSupport GetMicroInstrRef(int ref_index, const char* &refname, int& offset, int& resolved_addr, UTL_MicroRefType& ref_type);

    /// This method returns a vector of pgid values for all the pins in source pattern (includes all their data ratios).
    /// Return value empty for invalid source pattern.
    std::vector<int> GetPinList() const;

    /// This method returns a vector of pgid values for all the pins that are dirty in source patternlv
    std::vector<int> GetDirtyPins() const;

    // Clear the dirty pin list in the source patternlv after the data has been loaded.
    void ClearDirtyPns(); 

    // ---------------------------------------------------------------------------
    // Source Pattern Variation support: Context support
    // ---------------------------------------------------------------------------

    /// This method returns a UTLDigitalSliceIter representing the source pattern. <br>
    /// Note: For source pattern, it iterates on different data ratios.
    UTLDigitalSliceIter GetDigitalSliceIter() const;

    /// This method returns the domain identifier for the source pattern. <br>
    /// Return value = 0, for valid non multi-time-domain source pattern. <br>
    /// Return value > 0, for valid multi-time-domain source pattern. <br>
    /// Return value = -1, for invalid source pattern.
    int GetDomainId() const;

    /// This method returns the domain name for the source pattern. <br>
    /// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid source pattern.
    UTL::StringS GetDomainName() const;

    /// This method returns the domain group name for the source pattern. <br>
    /// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid source pattern.
    UTL::StringS GetDomainGroupName() const;

    /// This method returns the period ratio for the source pattern. <br>
    /// Return value = 1, for valid non multi-time-domain source pattern. <br>
    /// Return value >= 1, for valid multi-time-domain source pattern. <br>
    /// Return value = -1, for invalid domainIdx or invalid source pattern.
    int GetPeriodRatio() const;

    /// This method returns the domain ratio for the source pattern. <br>
    /// Return value = 1, for valid non multi-time-domain source pattern. <br>
    /// Return value >= 1, for valid multi-time-domain source pattern. <br>
    /// Return value = -1, for invalid domainIdx or invalid source pattern.
    int GetDomainRatio() const;

    /// This method returns the number of data ratio variation within the source pattern. <br>
    /// Return value >= 1, for valid non multi-time-domain source pattern. <br>
    /// Return value >= 1, for valid multi-time-domain source pattern. <br>
    /// Return value = -1, for invalid domainIdx or invalid source pattern.
    int GetNumDataRatio() const;

    /// This method returns the data ratio of the dataRatioIdx ratio within the source pattern. <br>
    /// The valid dataRatioIdx value is: 0 <= dataRatioIdx < GetNumDataRatio(). <br>
    /// Return value >= 1, for valid non multi-time-domain source pattern. <br>
    /// Return value >= 1, for valid multi-time-domain source pattern. <br>
    /// Return value = -1, for invalid domainIdx or invalid dataRatioIdx or invalid source pattern.
    int GetDataRatio(int dataRatioIdx) const;

    /// This method returns the source file and line number from the source pattern vector number. <br>
    /// Return value = true, on success. <br>
    /// Return value = false, for invalid pattern source object or invalid sourceVec.
    bool GetFileAndLine(unsigned int sourceVec, std::string& FileName, int &LineNum) const;

    /// This method returns the number of PinLists of the specified PinListType. <br>
    /// Return 0, if there are no PinList of given PinListType. <br>
    /// Return 0, for invalid source pattern
    int GetNumPinLists(const PinListType& type) const;

#if !defined(STAND_ALONE)

    /// This method returns the PinList name for the given PinListType and index. <br>
    /// The valid index value is: 0 <= index < GetNumPinLists(type). <br>
    /// Return UTL_VOID, for invalid type, index or invalid source pattern.
    UTL::StringS GetPinListName(const PinListType& type, int index) const;

    // ---------------------------------------------------------------------------
    // Source Pattern Variation support: Pin services
    // ---------------------------------------------------------------------------

    /// This method returns all the Pins of the source pattern (includes all their data ratios). <br>
    /// Return value is UTL_VOID for an invalid source pattern. <br>
    /// Note: Not all pins will be valid/installed for the physical driver. <br>
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.<br>
    const UTL::PinML GetPins() const;

    /// This method returns all the Pins of the source pattern for the given PinListType and index (includes all their data ratios). <br>
    /// The valid index value is: 0 <= index < GetNumPinLists(type). <br>
    /// Return value is UTL_VOD for an invalid source pattern. <br>
    /// Note: Not all pins will be valid/installed for the physical driver. <br>
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement. 
    const UTL::PinML GetPinListPins(const PinListType& type, int index) const;

#endif // !defined(STAND_ALONE)

    /// This method returns the number of pins for the given digital slice which have given digTypeId (determination is based on PinUsage information from the Pattern).
    /// The return vector validPins contains pin identifiers of the valid digital type pins of the given digital slice context. <br>
    /// Note: Use UTLPatternSupport::GetDigitalTypeId() to convert digital type name to digital type identifier. <br>
    /// Returns 0, if there are no pins of digital type for the digital slice.
    int GetValidDigitalTypePins(const UTLDigitalSlice& digSlice, int digTypeId, std::vector<int> &validPins) const;

    // ---------------------------------------------------------------------------
    // Source Pattern Variation support: User reference definition services
    // ---------------------------------------------------------------------------

    /// This method returns the number of pin reference defined in the source pattern for the given refType. <br>
    /// Returns 0, if there are no pin references of refType in source pattern.
    int GetNumPinReferences(const UTL_ReferenceType refType) const;

    /// This method returns the  PinRefernce identifier for the specified reference. <br>
    /// The valid refIndex value is: 0 <= refIndex < GetNumReference(refType). <br>
    /// Returns -1 if source pattern or refIndex is invalid.
    int  GetPinReferenceId(const UTL_ReferenceType refType, int refIndex) const;


#if !defined(STAND_ALONE)
    /// This method returns the name of the identified reference. <br>
    /// The valid refIndex value is: 0 <= refIndex < GetNumReference(refType). <br>
    /// Returns UTL_VOID, if source pattern or refIndex is invalid.
    const UTL::StringS GetPinReferenceName(const UTL_ReferenceType refType, int refIndex) const;
#endif

    /// @cond DoNotProcess
    std::string GetPinReferenceNameString(const UTL_ReferenceType refType, int refIndex) const;
    /// @endcond

    /// This method returns the PinRefenceType for the specified PinReferenceId
    UTL_ReferenceType GetPinReferenceType(int pinRefId);

    /// Static method to convert the SyncRefId identifier to SyncRefName name.
    static const char* GetSyncRefName(const unsigned int);

    /// This method returns the map of SyncRefUsages.
    /// The map is indexed by the SyncRefId and contains a vector of pairs.
    /// The first pair value is the pattern vector offset with TRIG or RESYNC micro instruction.
    /// The second pair value is the the corresponding micro-instruction identifier. <br>
    /// Note: Use GetMicroInstrData(microInstId) to get more details given the micro-instruction identifier. 
    void GetSyncRefUsages (std::map<int, std::vector<std::pair<int,int> > > &sync_ref_usages) const;


#if !defined(STAND_ALONE)

    /// This method returns pins associated with the identified reference. <br>
    /// The valid refIndex value is: 0 <= refIndex < GetNumPinReferences(refType). <br>
    /// Returns invalid pins, if source pattern or refIndex is invalid.
    const UTL::PinML GetPinReferencePins(const UTL_ReferenceType refType, int refIndex) const;

    /// This method returns a pgid which contains all the DspSend pins for the Source PaternLV ojbect.
    int GetDspSendPins() const;


#endif // !defined(STAND_ALONE)

    /// This method returns a vector of pgids associated with the identified reference. <br>
    /// The valid refIndex value is: 0 <= refIndex < GetNumPinReferences(refType). <br>
    /// Returns invalid pins, if source pattern or refIndex is invalid.
    const std::vector<int> GetPinReferencePinList(const UTL_ReferenceType refType, int refIndex) const;

    // ---------------------------------------------------------------------------
    // ---------------------------------------------------------------------------

    /// @cond DoNotProcess
    /// @endcond

    /// This method returns the vector data for the given blockNum and pin. <br>
    /// The valid blockNum value is: 0 <= blockNum < GetNumDigitalSliceBlocks(). <br>
    /// The block_type specifies whether to get the data form a Nomral (Parallel) vector block or a Scan block.
    /// The pin (Pin Identifier) is one of the pins obtained by GetPins().
    /// The caller is responsible for providing a large enought buffer to store the vector data information.
    /// The buffer_size identifies the size of buffer passed in. <br>
    /// Note: For the uncompressed data the size is in terms of short int and for compressed data the size is in terms of bytes.
    /// The compressData flag identifies whether the vector data should be returned in LTXC proprietary zip format or uncompressed.
    /// The completeLoad flag identifies whether the vector data should be returned only when block/pin is dirty (completeLoad is false) or should be returned unconditionally (completeLoad is true).<br>
    /// Returns the number of vector data (short int) returned in the buffer for the uncompressed data. <br>
    /// Returns the number of vector data (bytes)     returned in the buffer for the   compressed data.<br>
    /// Returns -1 (as error), if either the blockNum or pin or source pattern is invalid or buffer is not large enought for return data.
    int GetVectorData(int blockNum, UTL_SrcBlkType block_type, int pin, short int* buffer, int buffer_size, bool compressData, bool completeLoad, bool force_seek = true) const;


    /// This method returns a vector of micro-instruction identifiers (one per vector) for given the block of the source pattern. <br>
    /// The valid blockNum value is: 0 <= blockNum < GetNumBlocks(). <br>
    /// Returns an empty vector, if either the blockNum or source pattern is invalid. <br>
    /// Note: Use GetMicroInstrData(microInstId) to get more details given the micro-instruction identifier.
    std::vector<int> GetMicroInstrIds(int blockNum, bool completeLoad) const;

    /// This method returns a vector of Vector identifiers (one per vector) for given block of source pattern. <br>
    /// The valid blockNum value is: 0 <= blockNum < GetNumBlocks(). <br>
    /// Returns an empty vector, if either the blockNum or source pattern is invalid. <br>
    /// Note: The returned vector identifier is local to the pattern. To use it for UTLVectorIdSupport, <br>
    ///       first convert it from local to global vector id using GetLVectorIdToVectorIdLookup() lookup. <br>
    /// Note: Use UTLVectorIdSupport for getting more information given the global vector identifier. 
    std::vector<int> GetVectorIds(int blockNum, bool completeLoad) const;

    /// This method returns detail micro-instruction information given the micro-instruction identifier. <br>
    /// Note: Use GetMicroInstrIds(blockNum) for getting list of micro-instruction identifiers per vector.
    UTLPatternMicroInstrData GetMicroInstrData(const int microInstId) const;

    /// This method returns true if the pattern contains any micro-instructions besides RPT and NOP.
    bool ContainsNonRptInstructions() const;

    /// This removes the cached data used by GetMicroInstrData method.  This should be done at the end
    /// of pattern translation to make sure the cachse stays update to date.
    void RemoveMicroDataCache();


    // ---------------------------------------------------------------------------
    // Source pattern support: Other services
    // ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

    /// This method returns the scan pins defined in the source pattern.
    /// Returns UTL_VOID if source pattern is invalid or there are no scan pins.
    const UTL::PinML GetScanPins() const;

#endif // !defined(STAND_ALONE)

    /// This method a vector of pgid values for all the scan pins in source pattern. <br>
    /// Return value is valid pins, for valid source pattern. <br>
    /// Return value is empty vector for invalid source pattern.
    std::vector<int> GetScanPinList() const;


    /// This method returns a vector of the source pattern vector offsets which contain scan chains
    std::vector<std::pair<int, int> > GetScanVectorList() const;

    /// This method returns a vector of scan chain data for the specified vecor_offset and pin pgid.
    std::vector<int> GetScanVectorData (int vector_offset, int pgid) const;

    /// This method returns the number of background vectors defined in the source pattern. <br>
    /// Returns 0, if there are background vectors defined in the source pattern.
    int GetNumBackgroundVectors() const;

    /// This method returns the background vector for the specified index. <br>
    /// The valid bgIdx value is: 0 <= bgIdx < GetNumBackgroundVectors(). <br>
    /// Returns 0, if there are background vectors defined in the source pattern.
    std::vector<short int> GetBackgroundVectorData(int bgIdx) const;

    // Returns the vector offset of the first vector contained the specified block number
    int GetBlockStartOffset(const int blockNum, UTL_SrcBlkType block_type = UTL_NormalBlk) const;

    // Returns the vector offset of the first vector contained the specified block number and slice
    int GetDigitalSliceBlockStartOffset(const UTLDigitalSlice& slice, const int blockNum, UTL_SrcBlkType block_type = UTL_NormalBlk) const;

    // Returns whether that block is dirty (due to change)
    bool IsBlockDirty(const int blockNum, UTL_SrcBlkType block_type = UTL_NormalBlk) const;

    // Returns whether that block for the specified DigitalSlice is dirty (due to change)
    bool IsDigitalSliceBlockDirty(const UTLDigitalSlice& slice, const int blockNum, UTL_SrcBlkType block_type = UTL_NormalBlk) const;

    // Clears the dirty flag for the specified block after the block has been loaded.
    // This is used by the LoadSlice method when loading patterns after incremental edits.
    bool ClearBlockDirty(const int blockNum, UTL_SrcBlkType block_type = UTL_NormalBlk) const;

    // Clears the dirty flag for the specified block and digital slice after the block has been loaded.
    // This is used by the LoadSlice method when loading patterns after incremental edits.
    bool ClearDigitalSliceBlockDirty(const UTLDigitalSlice& slice, const int blockNum) const;

    /// This method returns the size of the specified block. <br>
    /// Return value -1, for invalid pattern source object or invalid blockNum.
    int GetBlockSize(int blockNum, UTL_SrcBlkType block_type = UTL_NormalBlk) const;

    /// This method returns the size of the specified block and digial slice. <br>
    /// Return value -1, for invalid pattern source object or invalid blockNum.
    int GetDigitalSliceBlockSize(const UTLDigitalSlice& slice, int blockNum, UTL_SrcBlkType block_type = UTL_NormalBlk) const;

    /// Returns the location of the specified label (Format: LabelName) in terms of the offset from the
    /// begining of the source pattern object. If the specified label does not exist -1 will be returned.
    int GetLabelLocation(const char* labelName) const;

    // Returns a lookup between the ScanId which is a 2 bit value stored in the scan vector data
    // and the lcellid which corresponds to that ScanId for the specified pin. This lookup is 
    // used when loading the Scan Vector data.
    std::vector<short int> GetScanIdToLCellId(int pin);

    /// Returns a per vector array which contains the scan chain length. If the vector is 
    /// not a scan vector the length will be 0.  If the pattern is not a UTL_SCAN_PAT an
    /// empty array will be returned.
    std::vector<int> GetScanLengthBlockData(int block_num);

    /// Returns an array of structs which contains the VecOffset and ChainLen for each
    /// scan chain in the specified block.
    std::vector<UTLScanLoadSupportData> GetScanBlockData(int blockNum);

    /// Returns a string which contains the micro-instruction for the specified vector. The
    /// string will be empty if the vector does not contain a micro-instruction.
    std::string GetMicroInstr(int srcOffset) const;

    /// Returns true if the pattern defines a Default Vector.
    bool DefaultVectorDefined();

    /// Returns array of cellids per pgid. Each pin can have one or more cellids. "If the DataRatio
    /// is 1 for the pgid, the array will be one element, if the DataRatio for a pgid is > 1, the array
    /// will contain and element for each DataRatio index. The size of the array for each pgid
    /// is that pins DataRatio.
    std::vector<std::vector<short int>> GetDefaultVectorCellIds();

    void ForcePatternReload();

/// @cond DoNotProcess
private:
    friend class UTLSrcPatVarCacheObj;

    bool                 cache_enabled;
    WSVectorDataStorage* m_ws_ptr;
    WSVectorDataStorage* m_scan_ws_ptr;

    // Return pointer to Workspace VectorDataStorage from source pattern
    WSVectorDataStorage* GetWSPtr(int data_ratio = 1) const;
    WSVectorDataStorage* GetScanWSPtr() const;

    /// Enables caching the WorkSpace pointers to speed up pattern load and pattern translation.
    /// Caching is disabled by default. Use with caution, Enable the caching at the start 
    /// of Load/Translation and Disable the cache at the end of the Load/Translation.
    void EnableCache();

    /// Disables caching the WorkSpace pointers.
    void DisableCache();

/// @endcond
};

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLInstrPatVarSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @brief %UTLInstrPatVarSupport class - Digital Model Support
/// The UTLInstrPatVarSupport class is the source pattern variation support class.
/// The source pattern variation is created for each source pattern domain.
/// For non multi-time-domain there is single source pattern variation.
/// For multi-time-domain there is single source pattern variation per domain.
/// 
/// For normal usage, the UTLInstrPatVarSupport is obtained from UTLPatternSupport.
/// Use GetDigitalSliceIter() to iterate over data ratios within the source pattern.
///
/// Note: A pin of source pattern might need translation to multiple digital types. <br>
///       Use GetValidDigitalTypePins() to get list of all valid pins for a digital type.
/// 
/// @code
/// void my_instrument_pattern_task(const int instPatVarId)
/// {
///     UTLInstrPatVarSupport InstPatSupport(instPatVarId);
///     ...
///     bool allocStatus = InstPatSupport.AllocTSData(dest_block_num, BLOCK_DATA_SIZE, sizeof(unsigned int), UTLInstrPatVarSupport::UTL_INST_PAT_RAW);
///     ...
///     bool writeStatus = m_destLV.SetTSBlockData(dest_block_num, BLOCK_DATA_SIZE, &bufSize, sizeof(int));
///     ...
/// }
/// @endcode
class UTLInstrPatVarSupport : public UTLBaseWrapper {
public:

    enum InstrmentControlFlag {
        UTL_INST_PAT_RAW,      /**< No compression. Save raw data.*/
        UTL_INST_PAT_GZIP,     /**< Use gzip to compression data.*/
        UTL_INST_PAT_LTXZIP    /**< Use LTX propriety zip to compress data.*/
    };

    // ---------------------------------------------------------------------------
    // Instrument Pattern Variation support: General object support
    // ---------------------------------------------------------------------------

    /// Default constructor.
    /// Useful for creating array of pattern support objects.
    /// For normal usage, the UTLInstrPatVarSupport is obtained from UTLPatternSupport.
    UTLInstrPatVarSupport();

    /// Creates new pattern support object given the identifier.
    /// For normal usage, the UTLInstrPatVarSupport is obtained from UTLPatternSupport.
    UTLInstrPatVarSupport(const unsigned int instPatVarId);

    /// Copy constructor
    UTLInstrPatVarSupport(const UTLInstrPatVarSupport& ot);

    /// Assignment operator
    UTLInstrPatVarSupport& operator=(const UTLInstrPatVarSupport& ot);

    /// Destructor
    ~UTLInstrPatVarSupport();

    // ---------------------------------------------------------------------------
    // Instrument Pattern Variation support: General services
    // ---------------------------------------------------------------------------


    /// This method returns the pattern name.
    /// Returns UTL_VOID, for invalid source pattern.
    const UTL::StringS GetName() const;


    /// This method returns the parent pattern support object. <br>
    /// Returns invalid UTLPatternSupport, for invalid source pattern.
    UTLPatternSupport GetParent() const;

    /// This method returns the instrument pattern type. <br>
    /// Returns invalid UTLPatternType for invalid instrument pattern object. <br>
    /// Note: Use GetPatternContent() identifies the instrument specific pattern type (e.g., CPM, DPM, ... for XS).
    UTLPatternType GetPatternType() const;

    // ---------------------------------------------------------------------------
    // Instrument Pattern Variation support: Source pattern services
    // ---------------------------------------------------------------------------

    // Returns the source pattern support object
    UTLSrcPatVarSupport GetSourcePatLV() const;

    // ---------------------------------------------------------------------------
    // Instrument Pattern Variation support: Instrument pattern services
    // ---------------------------------------------------------------------------

    /// Used by the translation to mark current instrument pattern variation not used.<br>
    /// Note: It does not removes its contents from the compiled binary file.
    void SetPatternNotUsed();

    /// Returns the translation type for current instument pattern variation.
    UTL_TranslationType GetTranslationType() const;

    /// This method is used to force complete retranslation of the source pattern for
    /// this digital type.
    void ForceRetranslation();

    /// This method is used to force the pattern to be reloaded
    void ForceReload();


    /// This method returns the number of blocks in the instrument pattern.
    /// Returns 0, for invalid instrument pattern.
    int GetNumBlocks() const;

    // ---------------------------------------------------------------------------
    // Instrument Pattern Variation support: Context support
    // ---------------------------------------------------------------------------

    /// This method returns the domain identifier for the instrument pattern. <br>
    /// Return value = 0, for valid non multi-time-domain instrument pattern.<br>
    /// Return value > 0, for valid multi-time-domain instrument pattern. <br>
    /// Return value = -1, for invalid instrument pattern.
    int GetDomainId() const;

    // ---------------------------------------------------------------------------
    // Instrument Pattern Variation support: Pin services
    // ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

    /// This method returns all the Pins of the instrument pattern.<br>
    /// Return value is valid pins, for valid instrument pattern.<br>
    /// Return value is invalid/empty pins, for invalid instrument pattern.<br>
    /// Note: Not all pins will be valid/installed for the physical driver.<br>
    ///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
    const UTL::PinML GetPins() const;

#endif // !defined(STAND_ALONE)



    /// This method returns a vector of pgid values for all the pins in source pattern (includes all their data ratios).<br>
    /// Return value is valid pins for valid source pattern.<br>
    /// Return value is empty vector for invalid source pattern.
    std::vector<int> GetPinList() const;

    // ---------------------------------------------------------------------------
    // Instrument Pattern Variation support: Instrument pattern translation services
    // ---------------------------------------------------------------------------

    /// This method returns the translation vector for a partial translation. This
    /// is the source pattern vector that was modified by the user. 
    /// Returns -1, if partial translation is not valid for the instrument pattern.
    int GetTranslationVec() const;

    /// This methods writes contents of the InstrVar object to the upf file.. The method
    /// is used by the translaor when the translation in complete. The return value
    /// will be 0 if there werw no erors, and less than zero if there were errors writing
    /// to the file.
    int CloseInstrVarFile();

    /// This method flushes the existing block information to file. It is used during pattern
    /// translation to write the block to the file before starting the translation of th next
    /// block.
    void WriteVectorBlock();

    // ---------------------------------------------------------------------------
    // Used for managing the data memory for given TS Pattern Load Variation
    // ---------------------------------------------------------------------------

    /// This method allocates the global data memory for the specified data index.
    /// If the data memory is already present it is presized to given size before returning.
    /// If data memory is not present it is allocated for the size before returning.
    /// The compresion mode for the data memory is also set based on controlFlag. <br>
    /// Returns false for invalid data index or size.
    bool AllocTSData(int tsDataIndex, int size, InstrmentControlFlag controlFlag);

    /// This method returns the instrument specific global data memory for the specified data index.
    /// Caller is responsible for providing large enought buffer to store the global data memory information.
    /// The compressData flag identifies whether the memory data should be returned in LTXC proprietary zip format or uncompressed. <br>
    /// Returns the number of data (bytes) returned in the buffer. <br>
    /// Returns -1 (as error), for invalid data index or buffer_size.
    int GetTSData(int tsDataIndex, void* buffer, int buffer_size, bool compressData) const;

    /// This method writes the specified usar data into the global data memory for the specified data index.
    /// This memory was previously allocated by calling the AllocTSData method. The data will be
    /// written to the memory using the type of compression that was defined in the AllocTSData method.
    /// Returns false for invalid data index or if the Alloc was not done for the specified data index.
    bool SetTSData(int tsDataIndex, void* buffer, int buffer_size);

    /// This method allocates data memory to store block data for specified block number and data index.
    /// If the data memory is already present it is presized to given size before returning.
    /// If data memory is not present it is allocated for the size before returning.
    /// The compresion mode for the data memory is also set based on controlFlag. <br>
    /// Returns false, for invalid block number or data index or size.
    bool AllocTSBlockData(int blockNum, int tsDataIndex, int size, InstrmentControlFlag controlFlag);

    /// This method return data from the instrument specific block memory for the given block number and data index.
    /// Caller is responsible for providing large enought buffer to store the block data information.
    /// The compressData flag identifies whether the data memory should be returned compressed or uncompressed.
    /// The compression mode is setup by the AllocTSBlockData method and can be LTXC proprietary zip or zlib... <br>
    /// Returns the number of data (bytes) returned in the buffer.<br>
    /// Returns -1 (as error), for invalid block number or data index or buffer_size.
    int GetTSBlockData(int blockNum, int tsDataIndex, void* buffer, int buffer_size, bool compressData, bool complete_load, bool force_seek = true) const;

    /// This method writes the specified user data into the block data memory for the specified data index.
    /// This memory was previously allocated by calling the AllocTSBlockData method. The data will be
    /// written to the memory using the type of compression that was defined in the AllocTSData method.<br>
    /// Returns false for invalid data index, blockNum or if the Alloc was not done for the specified data index and blockNum.
    bool SetTSBlockData(int blockNum, int tsDataIndex, void* buffer, int buffer_size);


/// @cond DoNotProcess
private:

    friend class UTLInstrVarCacheObj;

    bool                 cache_enabled;
    WSVectorDataStorage* m_ws_ptr;

    // Return pointer to Workspace VectorDataStorage from source pattern
    WSVectorDataStorage* GetWSPtr() const;

    /// Enables caching the WorkSpace pointers to speed up pattern load and pattern translation.
    /// Caching is disabled by default. Use with caution, Enable the caching at the start
    /// of Load/Translation and Disable the cache at the end of the Load/Translation.
    void EnableCache();

    /// Disables caching the WorkSpace pointers.
    void DisableCache();
    

/// @endcond
};



/// @brief UTLInstrVarCacheObj class - Digital Model Support
/// The UTLInstrVarCacheObj class is used to  Enable/Disable caching of the PatternWorkSpace
/// pointers in the UTLInstrPatVarSupport object for the current scope. The constructor Enables 
/// the caching of the PatternWorkspace pointers and the destructor disables the caching of the pointers.
class UTLInstrVarCacheObj {
public:
    UTLInstrVarCacheObj(UTLInstrPatVarSupport* instr_patlv): patlv(instr_patlv) { if (patlv) patlv->EnableCache(); }
    ~UTLInstrVarCacheObj() { if (patlv) patlv->DisableCache(); patlv = NULL; }
private:
    UTLInstrPatVarSupport* patlv;
};


/// @brief UTLSrcPatVarCacheObj class - Digital Model Support
/// The UTLInstrVarCacheObj class is used to  Enable/Disable caching of the PatternWorkSpace
/// pointers in the UTLSrcPatVarSupport object for the current scope. The constructor Enables 
/// the caching of the PatternWorkspace pointers and the destructor disables the caching of the pointers.
class UTLSrcPatVarCacheObj {
public:
    UTLSrcPatVarCacheObj (UTLSrcPatVarSupport* src_patlv): patlv(src_patlv) { if (patlv) patlv->EnableCache(); }
    ~UTLSrcPatVarCacheObj() { if (patlv) patlv->DisableCache(); patlv = NULL; }
private:
    UTLSrcPatVarSupport* patlv;
};

// ---------------------------------------------------------------------------
// UTLPatSelectSupport class - Class for global pattern select model support.
// ---------------------------------------------------------------------------
/// @brief %UTLPatSelectSupport class - Digital Model Support
/// The UTLPatSelectSupport class is sub-object of UTLSrcPatVarSupport object
/// which identifies combination of per pin pattern select information.
class UTLPatSelectSupport : public UTLBaseWrapper {
public:
    UTLPatSelectSupport();
    UTLPatSelectSupport(unsigned int id);
    UTLPatSelectSupport(const UTLPatSelectSupport &ot);
    ~UTLPatSelectSupport();

    UTLPatSelectSupport &operator=(const UTLPatSelectSupport &);

    /// Returns the pattern select value of the specified pin. If this is called on a
    /// pin that is not part of the object the method will return UTL::InvalidPatSel.
    UTL::PatSelField GetPatternSelect(int pin) const;

    /// Return the PatSelId index if successful, otherwise, return -1.
    int GetPatSelIdIndex() const;

private:
};

// ---------------------------------------------------------------------------
// UTLDirIdSupport class - Class for global direction id  model support.
// ---------------------------------------------------------------------------
/// @brief %UTLDirIdSupport class - Digital Model Support
/// The UTLDirIdSupport class is sub-object of UTLSrcPatVarSupport object
/// which identifies combination of per pin direction information.
class UTLDirIdSupport : public UTLBaseWrapper {
public:
    UTLDirIdSupport();
    UTLDirIdSupport(unsigned int id);
    UTLDirIdSupport(const UTLDirIdSupport &ot);
    ~UTLDirIdSupport();

    UTLDirIdSupport &operator=(const UTLDirIdSupport &);

    /// Returns the direction value of the specified pin. If this is called on a
    /// pin that is not part of the object the method will return -1.
    int GetDirection(int pin) const;

    /// Returns a vector that represents a direction value for each pin for this
    /// direction id.  
    std::vector<int> GetDirectionData () const;

private:
};

// ---------------------------------------------------------------------------
// UTLDomainGWidSupport class - Class for DomainGWid model support.
// ---------------------------------------------------------------------------
/// @brief %UTLDomainGWidSupport class - Digital Model Support
/// The UTLDomainGWidSupport class is sub-object of UTLSrcPatVarSupport object
/// which identifies combination of Alias Group Identifiers per pin and domain.
class UTLDomainGWidSupport : public UTLBaseWrapper {
public:
    // ---------------------------------------------------------------------------
    // DomainGWidSupport: General object support
    // ---------------------------------------------------------------------------
    struct DomainGWidStruct {
        UTLDigitalSlice digSlice;
        std::vector<unsigned int> gwidSupport;
    };

    /// Default constructor.
    /// Useful for creating array of domain gwid support objects.
    /// For normal usage, use the UTLDomainGWidSupport with identifier.
    UTLDomainGWidSupport();

    /// Creates new domain gwid support object given the identifier.
    /// This is the most common way UTLDomainGWidSupport object is created.
    UTLDomainGWidSupport(unsigned int id);

    /// Copy constructor
    UTLDomainGWidSupport(const UTLDomainGWidSupport& ot);

    /// Assignment operator
    UTLDomainGWidSupport& operator=(const UTLDomainGWidSupport& ot);

    /// Destructor
    ~UTLDomainGWidSupport();

    // ---------------------------------------------------------------------------
    // DomainGWidSupport: Services
    // ---------------------------------------------------------------------------

    /// This method returns the GWids used to build the DomainGWid for the given digital slice.
    /// Use UTLGWidSupport for getting more information given the GWid. <br>
    /// Returns empty GWids, for invalid DomainGWid support object.
    void GetGWidIds(const UTLDigitalSlice& digSlice, std::vector<unsigned int>& gwidSupport) const;

    /// This method returns a vector of DomainGWidStruct for current DomainGWid.
    /// Use UTLGWidSupport for getting more information given the GWid. <br>
    /// Returns empty GWids, for invalid DomainGWid support object.
    void GetGWidIds(std::vector<DomainGWidStruct>& domainGWids) const;
};

// ---------------------------------------------------------------------------
// UTLDomainPatSelIdSupport class - Class for DomainPatSelId model support.
// ---------------------------------------------------------------------------
/// @brief %UTLDomainPatSelIdSupport class - Digital Model Support
/// The UTLDomainPatSelIdSupport class is sub-object of UTLSrcPatVarSupport object
/// which identifies combination of Pattern Select Identifiers per pin and domain.
class UTLDomainPatSelIdSupport : public UTLBaseWrapper {
public:
    // ---------------------------------------------------------------------------
    // DomainPatSelIdSupport: General object support
    // ---------------------------------------------------------------------------
    struct DomainPatSelIdStruct {
        UTLDigitalSlice digSlice;
        std::vector<unsigned int> patSelIdSupport;
    };

    /// Default constructor.
    /// Useful for creating array of UTLDomainPatSelIdSupport objects.
    /// For normal usage, use the UTLDomainPatSelIdSupport with identifier.
    UTLDomainPatSelIdSupport();

    /// Creates new domain PatSelId support object given the identifier.
    /// This is the most common way UTLDomainPatSelIdSupport object is created.
    UTLDomainPatSelIdSupport(unsigned int id);

    /// Copy constructor
    UTLDomainPatSelIdSupport(const UTLDomainPatSelIdSupport& ot);

    /// Assignment operator
    UTLDomainPatSelIdSupport& operator=(const UTLDomainPatSelIdSupport& ot);

    /// Destructor
    ~UTLDomainPatSelIdSupport();

    // ---------------------------------------------------------------------------
    // DomainPatSelIdSupport: Services
    // ---------------------------------------------------------------------------

    /// This method returns the PatSelId used to build the DomainPatSelId for the given digital slice.<br>
    /// Use UTLPatSelectSupport for getting more information given the PatSelId. <br>
    /// Returns empty PatSelId, for invalid DomainPatSelId support object.
    void GetPatSelIds(const UTLDigitalSlice& digSlice, std::vector<unsigned int>& patSelIdSupport) const;

    /// This method returns the vector of DomainPatSelIdStruct for current DomainPatSelId. <br>
    /// Use UTLPatSelectSupport for getting more information given the PatSelId. <br>
    /// Returns empty PatSelId, for invalid DomainPatSelId support object.
    void GetPatSelIds(std::vector<DomainPatSelIdStruct>& domainPatSelIds) const;
};

// ---------------------------------------------------------------------------
// UTLDomainDirIdSupport class - Class for DomainDirId model support.
// ---------------------------------------------------------------------------
/// @brief %UTLDomainDirIdSupport class - Digital Model Support
/// The UTLDomainDirIdSupport class is sub-object of UTLSrcPatVarSupport object
/// which identifies combination of Direction Identifiers per pin and domain.
class UTLDomainDirIdSupport : public UTLBaseWrapper {
public:
    // ---------------------------------------------------------------------------
    // DomainDirIdSupport: General object support
    // ---------------------------------------------------------------------------
    struct DomainDirIdStruct {
        UTLDigitalSlice digSlice;
        std::vector<unsigned int> dirIdSupport;
    };

    /// Default constructor.
    /// Useful for creating array of UTLDomainDirIdSupport objects.
    /// For normal usage, use the UTLDomainDirIdSupport with identifier.
    UTLDomainDirIdSupport();

    /// Creates new domain DirId support object given the identifier.
    /// This is the most common way UTLDomainDirIdSupport object is created.
    UTLDomainDirIdSupport(unsigned int id);

    /// Copy constructor
    UTLDomainDirIdSupport(const UTLDomainDirIdSupport& ot);

    /// Assignment operator
    UTLDomainDirIdSupport& operator=(const UTLDomainDirIdSupport& ot);

    /// Destructor
    ~UTLDomainDirIdSupport();

    // ---------------------------------------------------------------------------
    // DomainDirIdSupport: Services
    // ---------------------------------------------------------------------------

    /// This method returns the DirIds used to build the DomainDirId for the given digital slice. <br>
    /// Use UTLDirIdSupport for getting more information given the DirId. <br>
    /// Returns empty DirIds, for invalid DomainDirId support object.
    void GetDirIds(const UTLDigitalSlice& digSlice, std::vector<unsigned int>& dirIdSupport) const;

    /// This method returns a vector of DomainDirIdStruct for current DomainDirId. <br>
    /// Use UTLDirIdSupport for getting more information given the DirId.<br>
    /// Returns empty DirIds, for invalid DomainDirId support object.
    void GetDirIds(std::vector<DomainDirIdStruct>& domainDirIds) const;
};

// ---------------------------------------------------------------------------
















