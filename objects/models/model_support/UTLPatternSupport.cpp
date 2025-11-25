// ***************************************************************************** 
// UTLPatternSupport.cpp
// Pattern Model object support library functions and classes
// ***************************************************************************** 


#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#include <PatternGroupSupport.hxx>

#else // #if defined(STAND_ALONE)

#include <utl_PinML.h>
#include <WFTData.hxx>
#include <utl_Expression.h>

#endif // else part of #if defined(STAND_ALONE)

#include <RunTimeData.hxx>
#include <dev/UTLPropertyManager.h>



#include <TriggerRefId.hxx>
#include <Cpgid.hxx>
#include <PatternGroup.hxx>
#include <TIPattern.hxx>
#include <ltxzip_obj.hxx>
#include <boost/container/flat_map.hpp>
#include <GenericMicroInstr.h>

#include "ShmemMutex.h"

using namespace UTL;
using namespace LTXC;
using namespace std;

extern int ev_i_am_utlrt;

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

static EVP_PatternGroup* UTLSupportGetPatternGroup(int cpgidv)
{
    EV_Cpgid cpgid(cpgidv);
    return (cpgid.GetPatternGroup());
}

// ---------------------------------------------------------------------------

static EVO_TIPattern* UTLSupportGetTIPattern(int patidv)
{
    if (patidv >= 0) {
#if !defined(STAND_ALONE)
        return ((EVO_TIPattern*)EV_CURTP->GetTIPattern(patidv));
#else
        return ((EVO_TIPattern*)SAC_TestProg::GetTIPattern(patidv));
#endif
    }
    return ((EVO_TIPattern*)NULL);
}

// ---------------------------------------------------------------------------

static PatternLV* UTLSupportGetPatternLV(int patlvidv)
{
    if (patlvidv >= 0) {
#if !defined(STAND_ALONE)
        return ((PatternLV*)EV_CURTP->GetPatternLV(patlvidv));
#else
        return ((PatternLV*)SAC_TestProg::GetPatternLV(patlvidv));
#endif // !defined(STAND_ALONE)
    }
    return ((PatternLV*)NULL);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLPatternNamespaceSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLPatternNamespaceSupport class - Class for pattern namespace model support.
// ---------------------------------------------------------------------------

/// @brief %UTLPatternNamespaceSupport class - Digital Model Support
/// @par
/// The UTLPatternNamespaceSupport class is pattern namespace support class
/// which have shared / common pattern information.
/// Note: One or more PatternSetup belong to a PatternNamespace.
///       Formally known as PatternGroup in legacy enVision use model.

// ---------------------------------------------------------------------------
// General object support
// ---------------------------------------------------------------------------

/// @par
/// Default constructor.
/// Useful for creating array of PatternNamespace support objects.
/// For normal usage, get the PatternNamespace from UTLPatternSupport object.
UTLPatternNamespaceSupport::
UTLPatternNamespaceSupport() :
    UTLBaseWrapper(NAMESPACE)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new PatternNamespace support object given the identifier.
/// Useful for creating UTLPatternNamespaceSupport, if its identifier is known.
/// For normal usage, get the UTLPatternNamespaceSupport from UTLPatternSupport object.
UTLPatternNamespaceSupport::
UTLPatternNamespaceSupport(int cpgid) :
    UTLBaseWrapper(NAMESPACE, cpgid)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Copy constructor
UTLPatternNamespaceSupport::
UTLPatternNamespaceSupport(const UTLPatternNamespaceSupport& ot) :
    UTLBaseWrapper(NAMESPACE, ot.GetID()) 
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Assignment operator
UTLPatternNamespaceSupport& UTLPatternNamespaceSupport::
operator=(const UTLPatternNamespaceSupport& ot)
{
    SetID(ot.GetID());
    return (*this);
}

// ---------------------------------------------------------------------------

/// @par
/// Destructor
UTLPatternNamespaceSupport::
~UTLPatternNamespaceSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// PatternNamespace support: General services
// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)
/// @par
/// This method is used to return the pattern namespace object name.
/// Returns UTL_VOID, for invalid pattern namespace identifier object.
UTL::StringS UTLPatternNamespaceSupport::
GetName() const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return (pg_ptr->GetDisplayName());
    return (UTL::StringS());
}
#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// PatternNamespace support: Context support
// ---------------------------------------------------------------------------

/// @par
/// This method return a UTLDigitalSliceIter representing the PatternNamespace object.
UTLDigitalSliceIter UTLPatternNamespaceSupport::
GetDigitalSliceIter() const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    int num_data_ratios = pg_ptr->GetNumDataRatios(0);
    
    UTLDigitalSliceIter iter(*this);
    return iter;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return information about how many digital slices the PatternNamespace object contains.
/// Return valid values are (>= 1). For non multi-time-domain the number of slices will be 1. It the
/// PatternNamespace contains multi-time-domain patterns the number of slices will be > 1. A return
/// value of 0 is invalid.
int UTLPatternNamespaceSupport::
GetNumDigitalSlices() const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return (pg_ptr->GetNumDigitalSlices());
    return (0);
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the number of domains within the PatternNamespace object.
/// Return value = 1, for valid non multi-time-domain PatternNamespace object.
/// Return value > 1, for valid multi-time-domain PatternNamespace object.
/// Return value = 0, for invalid PatternNamespace object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLPatternNamespaceSupport::
GetNumDomains() const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return (pg_ptr->GetNumDomains());
    return (0);
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the domain identifier for the domain at the specified domainIdx within the 
/// PatternNamespace object. The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 0, for valid non multi-time-domain PatternNamespace object.
/// Return value > 0, for valid multi-time-domain PatternNamespace object.
/// Return value = -1, for invalid domainIdx or invalid PatternNamespace object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLPatternNamespaceSupport::
GetDomainId(int domainIdx) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return (pg_ptr->GetDomainId(domainIdx));
    return (-1);
}

// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)
/// @par
/// This method returns the domain name for the domain at the specified domainIdx within the PatternNamespace 
/// object. The valid domainIdx value is: 0 <= domainIdx < GetNumDomains(). Returns UTL_VOID, for 
/// non multi-time-domain (DomainId = 0) or invalid PatternNamespace object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
UTL::StringS UTLPatternNamespaceSupport::
GetDomainName(int domainIdx) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL) {
        EVP_DomainId domainId(pg_ptr->GetDomainId(domainIdx));
	return UTL::StringS(domainId.GetDomainName());
    }
    return UTL_VOID;
}

/// @par
/// This method returns the domain name for the specified digital slice within the PatternNamespace 
/// object. Returns UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid PatternNamespace object.
UTL::StringS UTLPatternNamespaceSupport::
GetDomainName(const UTLDigitalSlice &slice) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if ((pg_ptr != NULL) && (slice.GetDomainId() >= 0)) {
        EVP_DomainId domainId(slice.GetDomainId());
	return UTL::StringS(domainId.GetDomainName());
    }
    return UTL_VOID;
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the domain group name for the doamin at the specified domainIdx domain within the 
/// PatternNamespace object. The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Returns UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid PatternNamespace object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
UTL::StringS UTLPatternNamespaceSupport::
GetDomainGroupName(int domainIdx) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return (UTL::StringS(pg_ptr->GetDomainGroupName(domainIdx)));
    return UTL_VOID;
}

/// @par
/// This method returns the domain group name for the specified digital slice within the 
/// PatternNamespace object. Returns UTL_VOID, for non multi-time-domain (DomainId = 0) 
/// or invalid PatternNamespace object.
UTL::StringS UTLPatternNamespaceSupport::
GetDomainGroupName(const UTLDigitalSlice &slice) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if ((pg_ptr != NULL) && (slice.GetDomainId() >= 0)) {
        int domainIdx = pg_ptr -> GetDomainIndex(slice.GetDomainId());
        return (UTL::StringS(pg_ptr->GetDomainGroupName(domainIdx)));
    }
    return UTL_VOID;
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method returns the period ratio for the domain at the specified domainIdx within the 
/// PatternNamespace object. The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 1, for valid non multi-time-domain PatternNamespace object.
/// Return value >= 1, for valid multi-time-domain PatternNamespace object.
/// Return value = -1, for invalid domainIdx or invalid PatternNamespace object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLPatternNamespaceSupport::
GetPeriodRatio(int domainIdx) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return (pg_ptr->GetPeriodRatio(domainIdx));
    return (-1);
}

/// @par
/// This method returns the period ratio for the specified digital slice within the 
/// PatternNamespace object. Return value = 1, for valid non multi-time-domain 
//  PatternNamespace object. Return value >= 1, for valid multi-time-domain 
/// PatternNamespace object. Return value = -1, for invalid domainIdx or invalid 
/// PatternNamespace object.
int UTLPatternNamespaceSupport::
GetPeriodRatio(const UTLDigitalSlice &slice) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if ((pg_ptr != NULL) && (slice.GetDomainId() >= 0)) {
        int domainIdx = pg_ptr -> GetDomainIndex(slice.GetDomainId());
        return (pg_ptr->GetPeriodRatio(domainIdx));
    }
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the domain ratio for the domain at specified domainIdx within the PatternNamespace object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 1, for valid non multi-time-domain PatternNamespace object.
/// Return value >= 1, for valid multi-time-domain PatternNamespace object.
/// Return value = -1, for invalid domainIdx or invalid PatternNamespace object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLPatternNamespaceSupport::
GetDomainRatio(int domainIdx) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return (pg_ptr->GetDomainRatio(domainIdx));
    return (-1);
}

/// @par
/// This method returns the domain ratio for the specified digital slice within the PatternNamespace object.
/// Return value = 1, for valid non multi-time-domain PatternNamespace object.
/// Return value >= 1, for valid multi-time-domain PatternNamespace object.
/// Return value = -1, for invalid domainIdx or invalid PatternNamespace object.
int UTLPatternNamespaceSupport::
GetDomainRatio(const UTLDigitalSlice &slice) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if ((pg_ptr != NULL) && (slice.GetDomainId() >= 0)) {
        int domainIdx = pg_ptr -> GetDomainIndex(slice.GetDomainId());
        return (pg_ptr->GetDomainRatio(domainIdx));
    }
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the number of data ratio variation for the domain at the specified domainIdx
/// of the PatternNamespace object. The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 1, for valid non multi-time-domain PatternNamespace object.
/// Return value > 1, for valid multi-time-domain PatternNamespace object.
/// Return value = -1, for invalid domainIdx or invalid PatternNamespace object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLPatternNamespaceSupport::
GetNumDataRatio(int domainIdx) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL) {
        return (pg_ptr->GetNumDataRatios(domainIdx));
    }
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the data ratio of the specified dataRatioIdx within the domain at domainIdx within
/// the PatternNamespace object./ The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// The valid dataRatioIdx value is: 0 <= dataRatioIdx < GetNumDataRatio(domainIdx)
/// Return value = 1, for valid non multi-time-domain PatternNamespace object.
/// Return value > 1, for valid multi-time-domain PatternNamespace object.
/// Return value = -1, for invalid domainIdx or invalid dataRatioIdx or invalid PatternNamespace object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLPatternNamespaceSupport::
GetDataRatio(int domainIdx, int dataRatioIdx) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL) {
        return (pg_ptr->GetDataRatio(domainIdx, dataRatioIdx));
    }
    return (-1);
}

// ---------------------------------------------------------------------------
// PatternNamespace support: Pin services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

/// @par
/// This method returns all the Pins of the pattern namespace (includes all domains and all their data ratios).
/// Return value is valid pins, for valid pattern namespace object.
/// Return value is invalid/empty pins, for invalid pattern namespace object.
/// Note: Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
const UTL::PinML UTLPatternNamespaceSupport::
GetPins() const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return (UTL_GetPinMLFromPgid(pg_ptr->GetGroupPins()));
    return (UTL_VOID);
}

/// @par
/// This method returns the Pins of the given digital slice of the pattern namespace.
/// Return value is valid pins, for valid digSlice context.
/// Return value is invalid/empty pins, for invalid digSlice context or for invalid pattern namespaceobject.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
///       Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
const UTL::PinML UTLPatternNamespaceSupport::
GetPins(const UTLDigitalSlice& digSlice) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL) {
	int domain_index = pg_ptr -> GetDomainIndex(digSlice.GetDomainId());
	return pg_ptr -> GetDataRatioPinML(domain_index, digSlice.GetDataRatio());
    }
    return (UTL_VOID);
}

#endif // !defined(STAND_ALONE)

/// @par
/// This method will return the DigitalSlice that the specified Pin is part of. If the
/// Pin is not part of the pattern namespace object the returned DomainId and DataRatio
/// will be set to negative one.
const UTLDigitalSlice UTLPatternNamespaceSupport::
GetSlice(int pin) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL) {
	int domain_id, data_ratio;
	if (pg_ptr -> GetPinContext(pin, domain_id, data_ratio))
	    return UTLDigitalSlice(domain_id, data_ratio);
    }
    return UTLDigitalSlice(-1, -1);
}

/// @par
/// This method will return the AliasMap assigned to a specified Pin identifer. If the pin is
/// not part of the pattern namespace object an invalid AliasMap will be returned. Check the
/// Valid method on the returned object to verify the object is valid.
UTLAliasMapSupport UTLPatternNamespaceSupport::
GetAliasMap(int pin) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL) {
	const UNO_AliasMap *amap = pg_ptr -> GetAliasMap(pin);
	if (amap != NULL)
	    return UTLAliasMapSupport(amap -> GetId());
    }
    return UTLAliasMapSupport();
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the number of pattern cell identifiers for the given pin in the pattern namespace.
/// Return value -1, for invalid pattern namespace object or invalid pin identifier.
int UTLPatternNamespaceSupport::
GetNumCellids(int pin) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return (pg_ptr->GetNumCells(pin));
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the pattern cell details: AliasId, WFTRefId and Usage count for the given pin and cell identifier.
/// Return value -1, for invalid pattern namespace object or invalid pin identifier.
/// Valid value for cellid is: 0 <= cellid < GetNumCellids(pin)
int UTLPatternNamespaceSupport::
GetCellData(int pin, int cellid, int& aliasId, int& wftrefId, int& usage) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return (pg_ptr->GetCellData(pin, cellid, aliasId, wftrefId, usage));
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the pattern cell identifier given Pin, AliasId and WFTRefId.
/// Return value -1, for invalid pattern namespace object or invalid Pin, AliasId, WFTRefId identifier.
int UTLPatternNamespaceSupport::
GetCellId(int pin, int aliasId, int wftrefId) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return (pg_ptr->GetCellId(pin, aliasId, wftrefId));
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the Alias character for the specified pin and pattern cell identifier.
/// Returns ' ' (space) character, if cellId or pin is invalid.
/// Valid value for cellid is: 0 <= cellid < GetNumCellids(pin)
const char UTLPatternNamespaceSupport::
GetAlias(int pin, int cellId) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return (pg_ptr->GetAlias(pin, cellId));
    return (' ');
}

#if !defined(STAND_ALONE)
/// @par
/// This method returns the number of PatternSetup objects that are associated with this NameSpace.
int UTLPatternNamespaceSupport::
GetNumPatternSetups() const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
	return pg_ptr -> GetNumPatSetups();
    return 0;
}

/// @par
/// This method returns the PatternSetup support objects for the specified setupIndex.
/// The valid setupIndex value is: 0 <= domainIdx < GetNumPatternSetups()
const UTL::PatternSetup UTLPatternNamespaceSupport::
GetPatternSetup(int setupIndex) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL) {
	const EVO_PatSetup *setup = pg_ptr -> GetPatSetup(setupIndex);
	if (setup != NULL)
	    return UTL::PatternSetup(setup -> GetName());
    }
    return UTL::PatternSetup();
}

/// @par
/// This method returns the PatternSetup support object identifier for the specified setupIndex.
/// The valid setupIndex value is: 0 <= domainIdx < GetNumPatternSetups()
unsigned int UTLPatternNamespaceSupport::
GetPatternSetupId(int setupIndex) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL) {
	const EVO_PatSetup *setup = pg_ptr -> GetPatSetup(setupIndex);
	if (setup != NULL)
	    return setup -> GetDigitalId();
    }
    return UTLBaseWrapper::InvalidID;
}


void UTLPatternNamespaceSupport::
MarkPatternsForReload(int pin, const UTLGCellSupport &gcell)
{
}

void UTLPatternNamespaceSupport::
MarkPatternsForReload(const UTLDigitalSlice& digSlice, const UTLGWidSupport &gwid_support)
{
}

void UTLPatternNamespaceSupport::
MarkPatternsForReload(const UTLDigitalSlice& digSlice, const UTLWFTNameSupport &wftname)
{
}

void UTLPatternNamespaceSupport::
MarkAllPatternsForReload(const UTLDigitalSlice& digSlice, bool reloadPins, bool reloadGlobals)
{
}

int UTLPatternNamespaceSupport::
AllocateLocalPinGroupExpression()
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL) {
        int handle = pg_ptr -> AllocateLocalExpr();
        if (handle >= 0) {
            Expr *ee = pg_ptr -> GetLocalExpr(handle);
            if (ee != NULL) {
                ee -> FixType(EXPR_PIN);
                return handle;
            }
        }
    }
    return -1;
}

bool UTLPatternNamespaceSupport::
DeleteLocalExpression(int handle)
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL)
        return pg_ptr -> GetLocalExpr(handle);
    return false;
}

bool UTLPatternNamespaceSupport::
ChangeLocalExpression(int handle, const char* new_string)
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL) {
        Expr *ee = pg_ptr -> GetLocalExpr(handle);
        if ((ee != NULL) && (new_string != NULL)) {
            ee -> Change(new_string);
            return true;
        }
    }
    return false;
}

UTL::Expression UTLPatternNamespaceSupport::
GetLocalExpression(int handle) const
{
    EVP_PatternGroup* pg_ptr = UTLSupportGetPatternGroup(GetID());
    if (pg_ptr != NULL) {
        Expr *ee = pg_ptr -> GetLocalExpr(handle);
        if (ee != NULL)
            return ObtainUTLExpression(ee);
    }
    return UTL::Expression();
}


#endif		// !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLWFTNameSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLWFTNameSupport class - Class for waveform table name model support.
// ---------------------------------------------------------------------------

/// @brief %UTLWFTNameSupport class - Digital Model Support
/// @par
/// The UTLWFTNameSupport class is sub-object of UTLGWidSupport and UTLGCellSupport object
/// which identifies waveform table reference used within the pattern.

// ---------------------------------------------------------------------------
// General object support
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// Default constructor.
/// Useful for creating array of waveform table name support objects.
/// For normal usage, get the UTLWFTNameSupport from UTLWFCGroupSupport object.
UTLWFTNameSupport::
UTLWFTNameSupport() :
    UTLBaseWrapper(WFTNAME) 
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new waveform table name support object given the identifier.
/// Useful for creating UTLWFTNameSupport, if its identifier is known.
/// For normal usage, get the UTLWFTNameSupport from UTLWFCGroupSupport object.
UTLWFTNameSupport::
UTLWFTNameSupport(const unsigned int wftNameId) :
    UTLBaseWrapper(WFTNAME, wftNameId)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Copy constructor
UTLWFTNameSupport::
UTLWFTNameSupport(const UTLWFTNameSupport& ot) :
    UTLBaseWrapper(NAMESPACE, ot.GetID())
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Assignment operator
UTLWFTNameSupport& UTLWFTNameSupport::
operator=(const UTLWFTNameSupport& ot)
{
    SetID(ot.GetID());
    return (*this);
}

// ---------------------------------------------------------------------------

/// @par
/// Destructor
UTLWFTNameSupport::
~UTLWFTNameSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
// WFTName specific services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

/// @par
/// This method is used to return the name of WFTName (time set name).
/// Returns UTL_VOID, for invalid waveform table name support object.
UTL::StringS UTLWFTNameSupport::
GetName() const
{
    EV_WFTNameId nid(GetID());
    if (nid.Valid())
        return (UTL::StringS(nid.GetName()));
    return (UTL::StringS());
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method return pattern workspace for pattern object.
/// Returns invalid UTLPatternNameSpace, for invalid pattern object.
const UTLPatternNamespaceSupport UTLWFTNameSupport::
GetPatternNameSpace() const
{
    EV_WFTNameId nid(GetID());
    if (nid.Valid()) {
        EV_Cpgid cpgid = nid.GetCpgid();
        return (UTLPatternNamespaceSupport((int)cpgid));
    }
    return (UTLPatternNamespaceSupport());
}


/// @par
/// This method is used to return an id which represents the WFTRef Name (time set name).
int UTLWFTNameSupport::
GetWFTRefId()

{

    EV_WFTNameId nid(GetID());
#if defined(STAND_ALONE)
    WFTRefID wftrefid(nid.GetName(), 0);
#else
    WFTRefID wftrefid(nid.GetName());
#endif
    int wftrefidv = (int)wftrefid;
    return wftrefidv;
}

bool UTLWFTNameSupport::
IsPeriodDash() const
{
#if !defined(STAND_ALONE)
    EV_WFTNameId nid(GetID());
    const char *name = nid.GetName();
    if ((name != NULL) && (strcmp(name, EVs_TS_PERIOD_DASH) == 0))
        return true;
#endif
    return false;
}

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

/// @Brief %UTLGCellSupport class - Digital Model Support
/// @par
/// The UTLGCellSupport class is sub-object of UTLPatternSupport, UTLCCellSupport and UTLWFCGroupSupport object
/// which identifies combination of alias and waveform table reference used within the pattern.

// ---------------------------------------------------------------------------
// General object support
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// Default constructor.
/// Useful for creating array of GCell support objects.
/// For normal usage, get the UTLGCellSupport from UTLCCellSupport or UTLWFCGroupSupport object.
UTLGCellSupport::
UTLGCellSupport() :
    UTLBaseWrapper(UTLBaseWrapper::GCELL)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new GCell support object given the identifier.
/// Useful for creating UTLGCellSupport, if its identifier is known.
/// For normal usage, get the UTLGCellSupport from UTLCCellSupport or UTLWFCGroupSupport object.
UTLGCellSupport::
UTLGCellSupport(const unsigned int gCellId) :
    UTLBaseWrapper(UTLBaseWrapper::GCELL, gCellId)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Copy constructor
UTLGCellSupport::
UTLGCellSupport(const UTLGCellSupport& ot) :
    UTLBaseWrapper(UTLBaseWrapper::GCELL, ot.GetID())
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Assignment operator
UTLGCellSupport& UTLGCellSupport::
operator=(const UTLGCellSupport& ot)
{
    SetID(ot.GetID());
    return (*this);
}

// ---------------------------------------------------------------------------

/// @par
/// Destructor
UTLGCellSupport::
~UTLGCellSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
// GCell specific services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------


/// @par
/// This method returns the UTLWFTNameSupport object that GCell is assigned to for specified pin.
/// Returns invalid UTLWFTNameSupport object, if GCellId is invalid.
const UTLWFTNameSupport UTLGCellSupport::
GetWFTName(int pin) const
{

#if !defined(STAND_ALONE)
    EVP_GCellID gcell(GetID(), EVP_ID_GCellID);
    if (gcell.Valid()) {
        EV_WFTNameId nid = gcell.GetWFTNameId(pin);
        if (nid.Valid())
            return (UTLWFTNameSupport((int)nid));
    }
#endif
    return (UTLWFTNameSupport());
}

#if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method returns WFTRef name (timeset name) for specified pin.
/// Returns "" (empty) string, if GCellId is invalid.
UTL::StringS UTLGCellSupport::
GetWFTRef(int pin) const
{
    UTLWFTNameSupport nameid = GetWFTName(pin);
    return (nameid.GetName());
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

// This method return pattern workspace that GCell is assigned to.
// Returns invalid UTLPatternNameSpace, for invalid GCell object.
const UTLPatternNamespaceSupport UTLGCellSupport::
GetPatternNameSpace(int pin) const
{
#if !defined(STAND_ALONE)
    EVP_GCellID gcell(GetID(), EVP_ID_GCellID);
    if (gcell.Valid()) {
        EV_WFTNameId nid = gcell.GetWFTNameId(pin);
        if (nid.Valid()) {
            EV_Cpgid cpgid = nid.GetCpgid();
            return UTLPatternNamespaceSupport(cpgid);
        }
    }
#endif
    return UTLPatternNamespaceSupport();
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns Alias assignment for specified pin.
/// Returns ' ' (space) character, if gCellId or pin is invalid.
const char UTLGCellSupport::
GetAlias(int pin) const
{
#if !defined(STAND_ALONE)
    EVP_GCellID gcell(GetID(), EVP_ID_GCellID);
    if (gcell.Valid())
        return (gcell.GetAlias(pin));
#endif // !defined(STAND_ALONE)
    return (' ');
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns pattern cell identifier for current GCellId.
/// Returns -1, if GCellId is invalid.
int UTLGCellSupport::
GetCellId() const
{
#if !defined(STAND_ALONE)
    EVP_GCellID gcell(GetID(), EVP_ID_GCellID);
    if (gcell.Valid()) {
        EV_Cpgid cpgid;
        EVP_GCellType gcell_type;
        int cellid = -1;
        gcell.GetData(cellid, cpgid, gcell_type);
        return (cellid);
    }
#endif // !defined(STAND_ALONE)
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns true, if GCellId is Scan cell.
/// Returns false, if GCellId is invalid or is its not a Scan cell.
bool UTLGCellSupport::
IsScanCell() const
{
#if !defined(STAND_ALONE)
    EVP_GCellID gcell(GetID(), EVP_ID_GCellID);
    if (gcell.Valid()) {
        EV_Cpgid cpgid;
        EVP_GCellType gcell_type;
        int cellid = -1;
        gcell.GetData(cellid, cpgid, gcell_type);
        return (gcell_type.GetTypeContent() == EVP_ScanId);
    }
#endif // !defined(STAND_ALONE)
    return (false);
}

// ---------------------------------------------------------------------------
// This method returns a UTLGCellSupport for another pin that matches
// this GCell. This should be executed on the from GCell and it will
// return the to GCell. This will return an invalid GCell if this GCell
// is invalid.
const UTLGCellSupport UTLGCellSupport::
ConvertGCell(int from_pin, int to_pin)
{
#if !defined(STAND_ALONE)
    EVP_GCellID gcell(GetID(), EVP_ID_GCellID);
    if (gcell.Valid()) {
        EV_WFTNameId nid = gcell.GetWFTNameId(from_pin);
        if (nid.Valid()) {
            EV_Cpgid cpgid = nid.GetCpgid();
            EVP_PatternGroup *pg = EV_Cpgid::GetPatternGroup(cpgid);
            if (pg != NULL) {
                int alias_id = pg -> GetAliasIdDef(to_pin, gcell.GetAlias(from_pin));
                EVP_GCellID tgcell(to_pin, alias_id, nid);
                return UTLGCellSupport((int)tgcell);
            }
        }
    }
#endif
    return UTLGCellSupport();
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns true, if GCellId is KeepAlive cell.
/// Returns false, if GCellId is invalid or is its not a KeepAlive cell.
bool UTLGCellSupport::
IsKeepAliveCell() const
{
#if !defined(STAND_ALONE)
    EVP_GCellID gcell(GetID(), EVP_ID_GCellID);
    if (gcell.Valid()) {
        EV_Cpgid cpgid;
        EVP_GCellType gcell_type;
        int cellid = -1;
        gcell.GetData(cellid, cpgid, gcell_type);
        return (gcell_type.IsKeepAlive());
    }
#endif // !defined(STAND_ALONE)
    return (false);
}



// ---------------------------------------------------------------------------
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
/// @par
/// The UTLGWidSupport class is sub-object of UTLPatternSupport and UTLWFCGroupSupport object
/// which identifies unique combination of alias and waveform table reference
/// on per vector bases used within the pattern.

// ---------------------------------------------------------------------------
// General object support
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// Default constructor.
/// Useful for creating array of GWid support objects.
/// For normal usage, get the UTLGWidSupport from UTLWFCGroupSupport object.
UTLGWidSupport::
UTLGWidSupport() :
    UTLBaseWrapper(UTLBaseWrapper::GWID)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new GWid support object given the identifier.
/// Useful for creating UTLGWidSupport, if its identifier is known.
/// For normal usage, get the UTLGWidSupport from UTLWFCGroupSupport object.
UTLGWidSupport::
UTLGWidSupport(const unsigned int gwidId) :
    UTLBaseWrapper(UTLBaseWrapper::GWID, gwidId)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Copy constructor
UTLGWidSupport::
UTLGWidSupport(const UTLGWidSupport& ot) :
    UTLBaseWrapper(UTLBaseWrapper::GWID, ot.GetID())
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Assignment operator
UTLGWidSupport& UTLGWidSupport::
operator=(const UTLGWidSupport& ot)
{
    SetID(ot.GetID());
    return (*this);
}

// ---------------------------------------------------------------------------

/// @par
/// Destructor
UTLGWidSupport::
~UTLGWidSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
// GWid specific services 
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// This method returns the UTLWFTNameSupport object that GWid is assigned to.
/// Returns invalid UTLWFTNameSupport object, if GWid is invalid.
UTLWFTNameSupport UTLGWidSupport::
GetWFTName() const
{
    EVP_IdGWID gwid(GetID());
    if (gwid.Valid()) {
        int wft_id = 0;
        gwid.GetData(wft_id);
        EV_WFTNameId nid(wft_id);
        if (nid.Valid())
            return (UTLWFTNameSupport((int)nid));
    }
    return (UTLWFTNameSupport());
}

bool UTLGWidSupport::
IsPeriodDash() const
{
#if !defined(STAND_ALONE)
    EVP_IdGWID gwid(GetID());
    if (gwid.Valid()) {
        int wft_id = 0;
        gwid.GetData(wft_id);
        EV_WFTNameId nid(wft_id);
        if (nid.Valid()) {
            const char *name = nid.GetName();
            if ((name != NULL) && (strcmp(name, EVs_TS_PERIOD_DASH) == 0))
                return true;
        }
    }
#endif
    return false;
}

// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

/// @par
/// This method returns WFTRef name (timeset name) for specified pin.
/// Returns "" (empty) string, if GWid is invalid.
UTL::StringS UTLGWidSupport::
GetWFTRef() const
{
    EVP_IdGWID gwid(GetID());
    if (gwid.Valid()) {
        int wft_id = 0;
        gwid.GetData(wft_id);
        EV_WFTNameId nid = wft_id;
        if (nid.Valid())
            return (UTL::StringS(nid.GetName()));
    }
    return (UTL::StringS());
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method returns the AliasGroupId for the specified pin index.
/// Returns -1, if GWid or pin is invalid.
int UTLGWidSupport::
GetAliasGroupId(int pin) const
{
    EVP_IdGWID gwid(GetID());
    if (gwid.Valid() && (pin >= 0)) {
        int aliasgid = 0;
        gwid.GetData(pin, aliasgid);
        return (aliasgid);
    }
    return (-1);
}

/// @par
/// This method returns index identifier for current GWid. This value will be unique for each 
/// unique GWid and will be close to zero. Returns -1, if GWid is invalid.
int UTLGWidSupport::
GetCellId() const
{
    EVP_IdGWID gwid(GetID());
    if (gwid.Valid())
        return gwid.GetIdIndex();
    return -1;
}


#if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method returns a concatenated set of aliases (part of AliasGroupId) as string for the specified pin.
/// Returns "" (empty) string, if GWid or pin is invalid.
const UTL::StringS UTLGWidSupport::
GetAliases(int pin) const
{
    EVP_IdGWID gwid(GetID());
    if (gwid.Valid() && (pin >= 0)) {
        int aliasgid = 0;
        gwid.GetData(pin, aliasgid);
        if (aliasgid >= 0) {
            int wfnameidv = 0;
            gwid.GetData(wfnameidv);
            EV_WFTNameId wfnameid(wfnameidv);
            EV_Cpgid cpgid = wfnameid.GetCpgid();
            EVP_PatternGroup* pg_ptr = cpgid.GetPatternGroup();
            if (pg_ptr != NULL) {
                const UNO_AliasMap* alias_map = pg_ptr->GetAliasMap(pin);
                if (alias_map != NULL) {
                    const char *aliases = alias_map->GetAliasesByGroupId(aliasgid);
                    if (aliases != NULL)
                        return (StringS(aliases));
                }
            }
        }
    }
    return StringS();
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------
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
/// @par
/// The UTLPatLabelSupport class is sub-object of UTLPatternSupport object
/// which identifies pattern label information within the pattern.
/// Note: The value returned from GetID() is unique and zero based.

// ---------------------------------------------------------------------------
// General object support
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// Default constructor.
/// Useful for creating array of pattern label support objects.
/// For normal usage, get the UTLPatLabelSupport from UTLBurstExecSupport or UTLPatternSupport object.
UTLPatLabelSupport::
UTLPatLabelSupport() :
    UTLBaseWrapper(UTLBaseWrapper::PAT_LABEL)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new pattern label support object given the identifier.
/// Useful for creating UTLPatLabelSupport, if its identifier is known.
/// For normal usage, get the UTLPatLabelSupport from UTLBurstExecSupport or UTLPatternSupport object.
UTLPatLabelSupport::
UTLPatLabelSupport(const unsigned int plId) :
    UTLBaseWrapper(UTLBaseWrapper::PAT_LABEL, plId)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Copy constructor
UTLPatLabelSupport::
UTLPatLabelSupport(const UTLPatLabelSupport& ot) :
    UTLBaseWrapper(UTLBaseWrapper::PAT_LABEL, ot.GetID())
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Assignment operator
UTLPatLabelSupport& UTLPatLabelSupport::
operator=(const UTLPatLabelSupport& ot)
{
    SetID (ot.GetID());
    return (*this);
}

// ---------------------------------------------------------------------------

/// @par
/// Destructor
UTLPatLabelSupport::
~UTLPatLabelSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
// PatLabel specific services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// This method is used to return the pattern support object for current pattern label.
/// Returns invalid pattern support object, if pattern label is invalid.
UTLPatternSupport UTLPatLabelSupport::
GetPattern() const
{
#if !defined(STAND_ALONE)
    EV_Plid lid = GetID();
    if (lid.Valid())
        return UTLPatternSupport(lid.TIPid());
#endif
    return (UTLPatternSupport());
}

#if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method returns the pattern label string.
/// Returns UTL_VOID, for invalid pattern label support object.
UTL::StringS UTLPatLabelSupport::
GetName() const
{
    EV_Plid lid = GetID();
    if (lid.Valid())
        return (UTL::StringS(lid.LabelName()));
    return (UTL::StringS());
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------


/// @par
/// This method return the number of source pattern vectors between start of
/// pattern and start of this label in the given digital slice.
/// Returns -1, if pattern label is invalid.
int UTLPatLabelSupport::
GetStartVector(const UTLDigitalSlice& slice) const
{
#if !defined(STAND_ALONE)
    EV_Plid lid = GetID();
    if (lid.Valid()) {
	lid.SetDomainId(slice.GetDomainId());
	return (lid.SrcVector(EVL_UseAsStart));
    }
#endif
    return (-1);
}

// ---------------------------------------------------------------------------



/// @par
/// This method return the number of source pattern vectors between start of
/// pattern and through this label in the given digital slice.
/// Returns -1, if pattern label is invalid.
/// Note: StartVector and EndVector will be different for hardware multipliers of > 1.
int UTLPatLabelSupport::
GetEndVector(const UTLDigitalSlice& slice) const
{
#if !defined(STAND_ALONE)
    EV_Plid lid = GetID();
    if (lid.Valid()) {
	lid.SetDomainId(slice.GetDomainId());
        return (lid.SrcVector(EVL_UseAsStop));
    }
#endif
    return (-1);
}

/// @par
/// This method returns the source pattern vector count between start of
/// pattern and start of this label in the given digital slice.
/// Returns -1, if pattern label is invalid or the pattern is non-deterministic.
int UTLPatLabelSupport::
GetStartCount(const UTLDigitalSlice& slice) const
{
#if !defined(STAND_ALONE)
    EV_Plid lid = GetID();
    if (lid.Valid()) {
	lid.SetDomainId(slice.GetDomainId());
	return (lid.Cycles(EVL_UseAsStart));
    }
#endif
    return (-1);
}

// ---------------------------------------------------------------------------



/// @par
/// This method return the source pattern vector count between start of
/// pattern and through this label in the given digital slice.
/// Returns -1, if pattern label is invalid or the pattern is non-deterministic.
int UTLPatLabelSupport::
GetEndCount(const UTLDigitalSlice& slice) const
{
#if !defined(STAND_ALONE)
    EV_Plid lid = GetID();
    if (lid.Valid()) {
	lid.SetDomainId(slice.GetDomainId());
        return (lid.Cycles(EVL_UseAsStop));
    }
#endif
    return (-1);
}




/// @par
/// This method returns true if the label is a global label. This means the label
/// is defined in all domains at the same frame.
bool UTLPatLabelSupport::
IsGlobalLabel() const
{
#if !defined(STAND_ALONE)
    EV_Plid lid = GetID();
    if (lid.Valid()) {
        return lid.IsGlobalLabel(0);
    }
#endif
    return false;
}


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

/// @par
/// Default constructor.
/// Useful for creating array of vector identifier support objects.
/// For normal usage, get the UTLPinListIdSupport from UTLVectorIdSupport object.
UTLPinListIdSupport::
UTLPinListIdSupport():
UTLBaseWrapper(UTLBaseWrapper::PINLIST_ID)
{
    // Intentionally left blank
}

/// @par
/// Creates new UTLPinListIdSupport support object given the identifier.
/// Useful for creating UTLPinListIdSupport, if its identifier is known.
/// For normal usage, get the UTLPinListIdSupport from the UTLVectorIdSupport object.
UTLPinListIdSupport::
UTLPinListIdSupport(int pinListId):
    UTLBaseWrapper(UTLBaseWrapper::PINLIST_ID, pinListId)
{
    // Intentionally left blank
}

/// @par
/// Copy constructor
UTLPinListIdSupport::
UTLPinListIdSupport(const UTLPinListIdSupport& other):
    UTLBaseWrapper(UTLBaseWrapper::PINLIST_ID, other.GetID())
{
    // Intentionally left blank
}

/// @par
/// Assignment operator
UTLPinListIdSupport& UTLPinListIdSupport::
operator=(const UTLPinListIdSupport& other)
{
    SetID(other.GetID());
    return (*this);
}

/// @par
/// Destructor
UTLPinListIdSupport::
~UTLPinListIdSupport()
{
    // Intentionally left blank
}

#if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------
// PinListId specific services
// ---------------------------------------------------------------------------

/// @par
/// This method returns the PinList name string.
/// Will return UTL_VOID for vectors not using USeqPins or SubsetPins.
UTL::StringS UTLPinListIdSupport::
GetName() const
{
    UTL::StringS pinListName = UTL_VOID;
    EV_HeaderId headerid(GetID());
    if (headerid.Valid()) {
	EVO_SignalHeader* sh = headerid.GetHeader();
	if (sh != NULL) {
	    const char* shname = sh->GetDisplayName();
	    if ((shname != NULL) && (strcmp(shname, "Default") != 0))
		pinListName = sh->GetDisplayName();
	}
    }
    return pinListName;
}

/// This method return all the Pins of the source pattern (includes all their data ratios).
/// Return value is valid pins, for valid PinListId.
/// Return value is invalid/empty pins, for invalid PinListId.
/// Note: Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
const UTL::PinML UTLPinListIdSupport::
GetPins() const
{
    UTL::PinML pinListPins = UTL_VOID;
    EV_HeaderId headerid(GetID());
    if (headerid.Valid()) {
	EVO_SignalHeader* sh = headerid.GetHeader();
	if (sh != NULL) {
	    EV_Pgid pins = sh->GetSignalPins();
	    pinListPins = (UTL_GetPinMLFromPgid(pins));
	}
    }
    return pinListPins;
}
#endif

/// @par
/// This method returns the PinList name string.
/// Will return UTL_VOID for vectors not using USeqPins or SubsetPins.
std::string UTLPinListIdSupport::
GetNameString() const
{
    std::string pinListName;
    EV_HeaderId headerid(GetID());
    if (headerid.Valid()) {
	EVO_SignalHeader* sh = headerid.GetHeader();
	if (sh != NULL) {
	    const char* shname = sh->GetDisplayName();
	    if ((shname != NULL) && (strcmp(shname, "Default") != 0))
		pinListName = sh->GetDisplayName();
	}
    }
    return pinListName;
}

/// This method return all the Pins of the source pattern (includes all their data ratios).
/// Return value is valid pins, for valid PinListId.
/// Return value is invalid/empty pins, for invalid PinListId.
/// Note: Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
std::vector<int> UTLPinListIdSupport::
GetPinList() const
{
    std::vector<int> pinList;
    EV_HeaderId headerid(GetID());
    if (headerid.Valid()) {
	EVO_SignalHeader* sh = headerid.GetHeader();
	if (sh != NULL) {
	    EV_Pgid pins = sh->GetSignalPins();
	    int num_pins = 0;
	    int* pin_list = pins.GetPinList(num_pins);
	    pinList.assign(pin_list, pin_list+num_pins);
	}
    }
    return pinList;
}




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
/// @par
/// The UTLVectorIdSupport class is sub-object of UTLPatternSupport object
/// which uniqly identifies the pattern vector (using WFTRef, Pins and Gwid usage)
/// within the pattern using global vector identifier.
/// Note: The value returned from GetID() is unique and zero based.
///       This id is global vector id, converted from local vector is using GetLVectorIdToVectorIdLookup().

// ---------------------------------------------------------------------------
// General object support
// ---------------------------------------------------------------------------

/// @par
/// Default constructor.
/// Useful for creating array of vector identifier support objects.
/// For normal usage, get the UTLVectorIdSupport from UTLSrcPatVarSupport object.
UTLVectorIdSupport::
UTLVectorIdSupport() :
    UTLBaseWrapper(UTLBaseWrapper::PATTERN_VECTOR_ID)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new pattern vector identifier support object given the identifier.
/// Useful for creating UTLVectorIdSupport, if its identifier is known.
/// For normal usage, get the UTLVectorIdSupport from UTLSrcPatVarSupport object.
UTLVectorIdSupport::
UTLVectorIdSupport(const unsigned int gVecId) :
    UTLBaseWrapper(UTLBaseWrapper::PATTERN_VECTOR_ID, gVecId)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Copy constructor
UTLVectorIdSupport::
UTLVectorIdSupport(const UTLVectorIdSupport& ot) :
    UTLBaseWrapper(UTLBaseWrapper::PATTERN, ot.GetID())
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Assignment operator
UTLVectorIdSupport& UTLVectorIdSupport::
operator=(const UTLVectorIdSupport& ot)
{
    SetID(ot.GetID());
    return (*this);
}

// ---------------------------------------------------------------------------

/// @par
/// Destructor
UTLVectorIdSupport::
~UTLVectorIdSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// VectorId specific services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// This method returns the UTLWFTNameSupport object that VectorId is created with.
/// Returns invalid UTLWFTNameSupport object, if VectorId is invalid.
const UTLWFTNameSupport UTLVectorIdSupport::
GetWFTName() const
{
    EVP_VectorID gVectorId(GetID());
    if (gVectorId.Valid()) {
        EV_WFTNameId gVecWFTNameId = gVectorId.GetWFTNameId();
        return (UTLWFTNameSupport((int)gVecWFTNameId));
    }
    return (UTLWFTNameSupport());
}
   
// ---------------------------------------------------------------------------

/// @par
/// This method returns the UTLGWidSupport object that VectorId is created with.
/// Returns invalid UTLGWidSupport object, if VectorId is invalid.
const UTLGWidSupport UTLVectorIdSupport::
GetGWid() const
{
    EVP_VectorID gVectorId(GetID());
    if (gVectorId.Valid()) {
        EVP_IdGWID gVecGwidId = gVectorId.GetIdGWID();
        return (UTLGWidSupport(gVecGwidId.GetID()));
    }
    return (UTLGWidSupport());
}


/// @par
/// This method returns the UTLDomainGWidSupport object that VectorId is created with.
/// Returns invalid UTLDomainGWidSupport object, if VectorId is invalid.
const UTLDomainGWidSupport UTLVectorIdSupport::
GetDomainGWid() const
{
   EVP_VectorID gVectorId(GetID());
    if (gVectorId.Valid()) {
        EVP_DomainGWID dVecGwidId = gVectorId.GetDomainGWID();
        return (UTLDomainGWidSupport(dVecGwidId.GetID()));
    }
    return (UTLDomainGWidSupport());
}

/// @par
/// This method returns the Headerid that is used on this vector. This id represents 
/// either the PinList or SubsetPins/USeqpins.
/// Returns -1 if VectorId is invalid.
UTLPinListIdSupport UTLVectorIdSupport::GetPinListId() const
{
    EVP_VectorID gVectorId(GetID());
    if (gVectorId.Valid()) {
        return (UTLPinListIdSupport((int) gVectorId.GetHeaderID()));
    }
    return (UTLPinListIdSupport());
}


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
//  


#if !defined(STAND_ALONE)
namespace UTLPatLabelCache {

    // ---------------------------------------------------------------------------
    // Cache lookup from PatternlableName in the form or Pat.Label and the TIPattern
    // id, and labelId for that is used to speed up label loookup for ModifyRepeatCounter
    // and ModifyLoopCounter DIGITAL APIs. This cache is for a specific PatternSetup
    // object.
    // ---------------------------------------------------------------------------
    class PatSetupPatternLabelCache {
    public:
	PatSetupPatternLabelCache(int psId);
	~PatSetupPatternLabelCache() { Zap(); }
	bool GetPatternLabelInfo(const StringS& name, int &tiPatId, int &labelId) const;
	void AddPatternLabelInfo(const StringS& name, const int tiPatId, const int labelId);
	friend std::ostream &operator<<(std::ostream&, const PatSetupPatternLabelCache&);
    private:
	// Private members
	int patSetupId;
	TransactionTracker transCountTracker;
	std::map<StringS,  pair<int, int>> patternLabelCacheMap; //  pair<tiPatId,  labelId>

	// Private methods
	void Zap();

	// Non supported methods
	PatSetupPatternLabelCache(const PatSetupPatternLabelCache&);		// Not supported
	PatSetupPatternLabelCache& operator=(const PatSetupPatternLabelCache&); // Not supported
    };





    PatSetupPatternLabelCache::
    PatSetupPatternLabelCache(int psId): patSetupId(psId) 
    { 
	const EVO_PatSetup *patsetup =  EV_CURTP->GetPatSetup(psId);
	if (patsetup == NULL)  return;

	const LTXC::TransactionCounterShm* taCount =   patsetup->GetPatternListTC();
	transCountTracker.AddTransactionCounter(taCount);
    }


    bool PatSetupPatternLabelCache::
    GetPatternLabelInfo(const StringS& name, int &tiPatId, int &labelId) const
    {
	if (transCountTracker.IsCurrent() == false) {
	    ((PatSetupPatternLabelCache*)this)->Zap();
	}
	std::map<StringS, pair<int, int>>::const_iterator it = patternLabelCacheMap.find(name);
	if (it != patternLabelCacheMap.end()) {
	    tiPatId = it->second.first;
	    labelId = it->second.second;
	    return true;
	}
	return false;
    }

    void PatSetupPatternLabelCache::
    AddPatternLabelInfo(const StringS& name, const int tiPatId, const int labelId)
    {
	std::map<StringS, pair<int, int>>::iterator it = patternLabelCacheMap.find(name);
	if (it == patternLabelCacheMap.end()) {
	    patternLabelCacheMap[name] = std::make_pair(tiPatId, labelId);
	}
	else {
	    it->second = std::make_pair(tiPatId, labelId);
	}
	transCountTracker.MakeCurrent();
    }

    void PatSetupPatternLabelCache::
    Zap()
    {
	patternLabelCacheMap.clear();
    }

    std::ostream &operator<<(std::ostream& ostr, const PatSetupPatternLabelCache& obj)
    {
	// Needs code here
	ostr << "Start of PatSetupPatternLabelCache:" << std::endl;
	ostr << "    patSetupId = " << obj.patSetupId << std::endl;
	ostr << "    PatSetupPatternLabelCache.size() = " << obj.patternLabelCacheMap.size() << std::endl;
	// Display the map content:
	for (std::map<StringS, pair<int, int>>::const_iterator it = obj.patternLabelCacheMap.begin(); it != obj.patternLabelCacheMap.end(); ++it) {
	    ostr << "    patternLabelCacheMap[" << (const char*)it->first << "] = PatId(" << it->second.first << "), LabelId(" << it->second.second << ")" << std::endl;
	}
	ostr << "End   of PatSetupPatternLabelCache" << std::endl;
	return ostr;
    }




    // ---------------------------------------------------------------------------
    // Cache Lookup between Pattern Label and TIPattern Id, LabelId.
    // ---------------------------------------------------------------------------
    class ProgramPatternLabelCache {
    public:
        ~ProgramPatternLabelCache() {}
	static ProgramPatternLabelCache* getInstance();
	bool GetPatternLabelInfo(const int psId, const StringS& Name, int &tiPatId, int &labelId) const;
	void AddPatternLabelInfo(const int psId, const StringS& Name, const int tiPatId, const int labelId);
	friend std::ostream &operator<<(std::ostream&, const ProgramPatternLabelCache&);

    private:
	// Private members
	std::map<int, PatSetupPatternLabelCache *> patSetupPatternLabelCacheMap;
	static ProgramPatternLabelCache *myInstance;		// Pointer to singleton instance

	// Private methods
	ProgramPatternLabelCache() {}

	// Non supported methods
	ProgramPatternLabelCache(const ProgramPatternLabelCache&);
	ProgramPatternLabelCache& operator=(const ProgramPatternLabelCache&);
    };





    ProgramPatternLabelCache* ProgramPatternLabelCache::getInstance()
    {
	if (myInstance == NULL) {
	    myInstance = new ProgramPatternLabelCache();
	}
	return myInstance;
    }

    bool ProgramPatternLabelCache::GetPatternLabelInfo(const int psId, const StringS& Name, int &tiPatId, int &labelId) const
    {
	tiPatId = labelId = -1;
	std::map<int, PatSetupPatternLabelCache *>::const_iterator it = patSetupPatternLabelCacheMap.find(psId);
	if (it != patSetupPatternLabelCacheMap.end()) {
	    return (it -> second->GetPatternLabelInfo(Name, tiPatId, labelId));
	}
	return false;
    }

    void ProgramPatternLabelCache::AddPatternLabelInfo(const int psId, const StringS& Name, const int tiPatId, const int labelId)
    {
	if ((psId >= 0) && (tiPatId >= 0) && (labelId >= 0)) {
	    std::map<int, PatSetupPatternLabelCache *>::iterator it = patSetupPatternLabelCacheMap.find(psId);
	    if (it == patSetupPatternLabelCacheMap.end()) {
		patSetupPatternLabelCacheMap[psId] = new PatSetupPatternLabelCache(psId);
	    }
	    patSetupPatternLabelCacheMap[psId]->AddPatternLabelInfo(Name, tiPatId, labelId);
	}
    }

    std::ostream &operator<<(std::ostream& ostr, const ProgramPatternLabelCache& obj)
    {
	// Needs code here
	ostr << "Start of ProgramPatternLabelCache:" << std::endl;
	ostr << "    myInstance = " << obj.myInstance << std::endl;
	ostr << "    patSetupPatternLabelCacheMap.size() = " << obj.patSetupPatternLabelCacheMap.size() << std::endl;
	// Display the map content:
	for (std::map<int, PatSetupPatternLabelCache *>::const_iterator it = obj.patSetupPatternLabelCacheMap.begin(); it != obj.patSetupPatternLabelCacheMap.end(); ++it) {
	    ostr << "    PatSetupId[" << it->first << "] = " << it->second << std::endl;
	}
	ostr << "End   of ProgramPatternLabelCache" << std::endl;
	return ostr;
    }
}


UTLPatLabelCache::ProgramPatternLabelCache* UTLPatLabelCache::ProgramPatternLabelCache::myInstance = NULL;

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLPatternSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLPatternSupport class - Class for Pattern model support.
// ---------------------------------------------------------------------------

/// @brief %UTLPatternSupport class - Digital Model Support
/// @par
/// The UTLPatternSupport class is pattern support class.
// UDIG, HELP: Need to add Example code

// ---------------------------------------------------------------------------
// Pattern support: General object support
// ---------------------------------------------------------------------------

/// @par
/// Default constructor.
/// Useful for creating array of pattern support objects.
/// For normal usage, use the UTLPatternSupport with identifier.
UTLPatternSupport::
UTLPatternSupport() :
    UTLBaseWrapper(UTLBaseWrapper::PATTERN)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new pattern support object given the identifier.
/// This is the most common way UTLPatternSupport object is created.
UTLPatternSupport::
UTLPatternSupport(const unsigned int patId) :
    UTLBaseWrapper(UTLBaseWrapper::PATTERN, patId)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Copy constructor
UTLPatternSupport::
UTLPatternSupport(const UTLPatternSupport& ot) :
    UTLBaseWrapper(UTLBaseWrapper::PATTERN, ot.GetID())
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Assignment operator
UTLPatternSupport& UTLPatternSupport::
operator=(const UTLPatternSupport& ot)
{
    SetID(ot.GetID());
    return (*this);
}

// ---------------------------------------------------------------------------

/// @par
/// Destructor
UTLPatternSupport::
~UTLPatternSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
// Pattern support: General services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

/// @par
/// This method return the pattern name.
/// Returns UTL_VOID, for invalid pattern support object.
const UTL::StringS UTLPatternSupport::
GetName() const
{
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL)
        return (UTL::StringS(tipat->GetName()));
    return (UTL::StringS());
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method return pattern workspace for pattern object.
/// Returns invalid UTLPatternNameSpace, for invalid pattern object.
const UTLPatternNamespaceSupport UTLPatternSupport::
GetPatternNameSpace() const
{
#if !defined(STAND_ALONE)
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL)
        return (UTLPatternNamespaceSupport((int)(tipat->GetCpgid())));
    else
        return (UTLPatternNamespaceSupport());
#else
    return UTLPatternNamespaceSupport(0);
#endif // !defined(STAND_ALONE)

}

// ---------------------------------------------------------------------------
// Pattern support: Context support
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// This method return a UTLDigitalSliceIter representing the Pattern object.
UTLDigitalSliceIter UTLPatternSupport::
GetDigitalSliceIter() const
{
    return (UTLDigitalSliceIter(*this));
}

// ---------------------------------------------------------------------------

/// @par
/// This method return information about how many digital slices the Pattern object contains.
/// Return value is valid (>= 1), for valid multi-time-domain Pattern object.
/// Return value is invalid (= 0), for non multi-time-domain or for invalid Pattern object.
int UTLPatternSupport::
GetNumDigitalSlices() const
{
    const UTLPatternNamespaceSupport name_space = GetPatternNameSpace();
    if (name_space.Valid()) {
        return (name_space.GetNumDigitalSlices());
    }
    return 0;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the number of domains within the Pattern object.
/// Return value = 1, for valid non multi-time-domain Pattern object.
/// Return value >= 1, for valid multi-time-domain Pattern object.
/// Return value = 0, for invalid Pattern object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLPatternSupport::
GetNumDomains() const
{
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL)
        return (tipat->GetNumSegments());
    return (0);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the domainIdx domain identifier within the Pattern object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 0, for valid non multi-time-domain Pattern object.
/// Return value > 0, for valid multi-time-domain Pattern object.
/// Return value = -1, for invalid domainIdx or invalid Pattern object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLPatternSupport::
GetDomainId(int domainIdx) const
{
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL)
        return (tipat->GetSegmentId(domainIdx));
    return (-1);
}

// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)
/// @par
/// This method return the domainIdx domain name within the Pattern object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid Pattern object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
UTL::StringS UTLPatternSupport::
GetDomainName(int domainIdx) const
{
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL)
        return (UTL::StringS(tipat->GetSegmentName(domainIdx)));
    return (UTL::StringS());
}

// ---------------------------------------------------------------------------

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method return period ratio for the domainIdx domain within the Pattern object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 1, for valid non multi-time-domain Pattern object.
/// Return value >= 1, for valid multi-time-domain Pattern object.
/// Return value = -1, for invalid domainIdx or invalid Pattern object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLPatternSupport::
GetPeriodRatio(int domainIdx) const
{
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL) {
        bool has_multi_domain = (tipat->GetNumSegments() > 1);
        if (!has_multi_domain) {
            return (1);
        }
        else {
            return (tipat->GetPeriodRatio(domainIdx));
        }
    }
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return domain ratio for the domainIdx domain within the Pattern object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 1, for valid non multi-time-domain Pattern object.
/// Return value >= 1, for valid multi-time-domain Pattern object.
/// Return value = -1, for invalid domainIdx or invalid Pattern object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLPatternSupport::
GetDomainRatio(int domainIdx) const
{
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL) {
        bool has_multi_domain = (tipat->GetNumSegments() > 1);
        if (!has_multi_domain) {
            return (1);
        }
        else {
            return (tipat->GetDomainRatio(domainIdx));
        }
    }
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the number of data ratio variation within the domainIdx domain of the Pattern object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value >= 1, for valid non multi-time-domain Pattern object.
/// Return value >= 1, for valid multi-time-domain Pattern object.
/// Return value = -1, for invalid domainIdx or invalid Pattern object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLPatternSupport::
GetNumDataRatio(int domainIdx) const
{
    const UTLPatternNamespaceSupport name_space =  GetPatternNameSpace();
    if (name_space.Valid()) {
        return (name_space.GetNumDataRatio(domainIdx));
    }
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the data ratio of the dataRatioIdx ratio within the domainIdx domain of the Pattern object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// The valid dataRatioIdx value is: 0 <= dataRatioIdx < GetNumDataRatio(domainIdx)
/// Return value >= 1, for valid non multi-time-domain Pattern object.
/// Return value >= 1, for valid multi-time-domain Pattern object.
/// Return value = -1, for invalid domainIdx or invalid dataRatioIdx or invalid Pattern object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLPatternSupport::
GetDataRatio(int domainIdx, int dataRatioIdx) const
{
    const UTLPatternNamespaceSupport name_space =  GetPatternNameSpace();
    if (name_space.Valid()) {
        return (name_space.GetDataRatio(domainIdx, dataRatioIdx));
    }
    return (-1);
}


// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Pattern support: Pin services
// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)


// ---------------------------------------------------------------------------

/// @par
/// This method return Pins of the given digital slice of the Pattern object.
/// Return value is valid pins, for valid digSlice context.
/// Return value is invalid/empty pins, for invalid digSlice context or for invalid Pattern object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
///       Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
const UTL::PinML UTLPatternSupport::
GetPins(const UTLDigitalSlice& digSlice) const
{
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL) {
        EV_Cpgid cpgid = tipat->GetCpgid();
        EVP_PatternGroup* pattern_group = cpgid.GetPatternGroup();
        if (pattern_group != NULL) {
            int domain_id = digSlice.GetDomainId();
            int data_ratio = digSlice.GetDataRatio();
            int domain_index = pattern_group->GetDomainIndex(domain_id);
            return (pattern_group->GetDataRatioPinML(domain_index, data_ratio));
        }
    }
    return (UTL_VOID);
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------
// Pattern support: Contiguous Pattern services
// ---------------------------------------------------------------------------

/// @par
/// This method return pattern loaded before the current pattern (if loaded contiguously)
/// Returns invalid UTLPatternSupport, if Pattern object is invalid or there is no previous contiguous pattern.
/// Note: Useful for identifying contiguous pattern linkages for evaluating/allocating.
UTLPatternSupport UTLPatternSupport::
GetFromPattern() const
{
#if !defined(STAND_ALONE)
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL) {
        EVO_TIPattern* from_tipat = tipat->GetFromPattern();
        if (from_tipat != NULL)
            return (UTLPatternSupport(from_tipat->GetTIPatternID()));
    }
#endif
    return (UTLPatternSupport());
}

// ---------------------------------------------------------------------------

/// @par
/// This method return pattern loaded after the current pattern (if loaded contiguously)
/// Returns invalid UTLPatternSupport, if Pattern object is invalid or there is no after contiguous pattern.
/// Note: Useful for identifying contiguous pattern linkages for evaluating/allocating.
UTLPatternSupport UTLPatternSupport::
GetToPattern() const
{
#if !defined(STAND_ALONE)
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL) {
        EVO_TIPattern* to_tipat = tipat->GetToPattern();
        if (to_tipat != NULL)
            return (UTLPatternSupport(to_tipat->GetTIPatternID()));
    }
#endif
    return (UTLPatternSupport());
}

// ---------------------------------------------------------------------------

/// @par
/// This method return contiguous pattern identifier for current pattern.
/// Returns 0 (invalid contiguous identifier), if Pattern object is invalid or contigous identifier is not allocated.
int UTLPatternSupport::
GetPMID() const
{
#if !defined(STAND_ALONE)
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL)
        return (tipat->GetPmid());
#endif
    return (0);
}

// ---------------------------------------------------------------------------
// Pattern support: Source Pattern object services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// This method return source pattern variation for the given digital slice.
/// Returns invalid UTLSrcPatVarSupport, if Pattern object or domain identifer is invalid.
UTLSrcPatVarSupport UTLPatternSupport::
GetSourcePatternVar(const UTLDigitalSlice& digSlice) const
{
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL) {
        PatternLV* src_patlv = tipat->GetGenericPatternLV(digSlice.GetDomainId());
        if (src_patlv != NULL)
            return (UTLSrcPatVarSupport(src_patlv->GetPatternLVID()));
    }
    return (UTLSrcPatVarSupport());
}

// ---------------------------------------------------------------------------
// Pattern support: Instrument (Destination/Translation) Pattern object services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------


/// @par
/// This method setups the instrument specific pattern variations based on given UTLPatternTypes.
/// Return value = -1 (invalid translation), if no translations were created.
/// Return value = 0 (translation setup), good status, setup complete, translations required.
/// Return value = 1 (translation required), good status, setup complete, translations required.
/// translateAliases true, if aliases changes require translation of the pattern.


/// @par
/// This method setups the instrument specific pattern variations based on given UTLPatternTypes.
/// Return value = UTL_PatternTranslationError (invalid translation), if no translations were created.
/// Return value = UTL_PatternTranslationOK (translation setup), good status, setup complete, translations required.
/// Return value = UTL_PatternTranslationRequired (translation required), good status, setup complete, translations required.
/// translateAliases true, if aliases changes require translation of the pattern.
UTL_PatternTranslationStatus UTLPatternSupport::
SetupForInstrumentTranslation(const UTLDigitalSlice& digSlice, const std::vector<UTLPatternType>& pat_types, bool translateAliases, bool& initial_translation, int& translation_id)
{
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat == NULL) return UTL_PatternTranslationError;
    return tipat->SetupGenericTranslation(digSlice, pat_types, translateAliases, initial_translation, translation_id);
}


/// @par
/// Sets the TranslationStatus for the 
void  UTLPatternSupport::
SetTranslationStatus(UTL_PatternTranslationStatus status)
{
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat == NULL) return;
    tipat->SetTranslationStatus(status);
}



/// @par
/// This method return instrument specific pattern variation for the given digital slice using.
/// the patType parameter as the target pattern type. If the digitalTypeOnly parameter is true,
/// the search will only use the digitalid componet of the patType and will returnn the first 
/// UTLInstrPatVarSupport found for that digitalId.  Returns invalid UTLInstrPatVarSupport, 
/// if Pattern object or domain identifer is invalid.
UTLInstrPatVarSupport UTLPatternSupport::
GetTranslatedPatternVar(const UTLDigitalSlice& digSlice, const UTLPatternType& patType, bool digitalTypeOnly) const
{
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL) {
	int domain_id = digSlice.GetDomainId();
	int data_ratio = digSlice.GetDataRatio();

	int content_type = patType.GetPatternContent();
	int digital_type = patType.GetDigitalTypeId();
	int data_ratio_pattype  = patType.GetDataRatio();
	EVP_DigitalId digitalid(digital_type);
	if (data_ratio == data_ratio_pattype) {
	    EV_PatternType pattern_type((UTLPatternContent) content_type, digitalid, data_ratio);
	    int instance = -1;
	    PatternLV* inst_patlv = tipat->FindLoadVariation(domain_id, pattern_type, instance, digitalTypeOnly);
	    if (inst_patlv != NULL)
		return (UTLInstrPatVarSupport(inst_patlv->GetPatternLVID()));
	}
    }
    return (UTLInstrPatVarSupport());
}


// ---------------------------------------------------------------------------
// This removes the cached data used by GetMicroInstrData method.  This should be done at the end
// of pattern translation to make sure the cachse stays update to date.
// ---------------------------------------------------------------------------
void UTLSrcPatVarSupport::
RemoveMicroDataCache()
{
#if !defined(STAND_ALONE)
    EVP_MicroInstDataManager::Instance()->RemoveMicroInstTable(GetID());
#endif // !defined(STAND_ALONE)

}


// ---------------------------------------------------------------------------
// Pattern support: Other services
// ---------------------------------------------------------------------------

/// @par
/// This method is used to return the status flags for the Pattern object.
/// Example of flags: UTL_PAT_GWID_OUT_OF_SYNC
UTL_PatternStatusFlags UTLPatternSupport::
GetPatternStatus() const
{
    UTL_PatternStatusFlags status_flags = UTL_PAT_SYNC;

#if !defined(STAND_ALONE)
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat ) {
	if (tipat -> GetLoaderStatus ()  & EVP_PatternStale)
        status_flags = (UTL_PatternStatusFlags)(status_flags | UTL_PAT_FORCE_RELOAD);
	if (tipat -> GetPerSiteExecutionFlag())
	    status_flags = (UTL_PatternStatusFlags)(status_flags | UTL_PAT_PER_SITE_EXECUTE);
    }
    
#endif
    // UDIG, PENDING, HELP: Need implementation for UTL_PAT_GWID_OUT_OF_SYNC
    return status_flags;
}

// ---------------------------------------------------------------------------

/// @par
/// Check the count values passed in the value parameter to see if they are valid
/// for the ActiveSites and set the siteValues parameter.  The staus will be true 
/// if all the values for the  current ActiveSites are valid. If the values are not 
/// valid an error message will be displayed and the return status will be false.
bool  UTLPatternSupport::
GetAndCheckCountValues(const UTL::UnsignedM &value, 
		      unsigned int  minCount,
		      unsigned int maxCount,
		      const char* apiName,
		      std::vector<unsigned int>& siteValues)
{
    bool status = true;
#if !defined (STAND_ALONE)

    int countMode = 1;
    siteValues.clear();
    siteValues.resize(1);
    if (value != UTL_VOID) {
        if (value.GetDataConfig() == SV_SCALAR_S) {
	    unsigned int sitelessValue = value.GetScalarValue();
	    if ((sitelessValue > maxCount) || (minCount > sitelessValue)) {
		status = false;
		char errMsgOut[256];
		sprintf(errMsgOut, "Error in %s, the count %u is out of range. The  value should be between %u and %u.", apiName, sitelessValue, minCount, maxCount);
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsgOut);
	    }
	    else
		siteValues[0] = sitelessValue;
	}

	else {
	    // not a single value, check to see if all sites have the same value and fill siteValues
	    int largestSite = ActiveSites.GetLargestSite();
	    siteValues.resize(largestSite+1);
	    unsigned int siteValue = 0xFFFFFFFF;
	    for (SiteIter si = ActiveSites.Begin(); !si.End() && status == true; ++si) {
		int site = *si;
		unsigned int currentSiteValue = value[*si];
		if (siteValue == 0xFFFFFFFF)
		    siteValue = currentSiteValue;
		else if (currentSiteValue != siteValue) 
		    countMode = 2;
		if ((currentSiteValue > maxCount) || (minCount > currentSiteValue)) {
		    char errMsgOut[256];
		    sprintf(errMsgOut, "Error in %s, the count %u for site %i is out of range. The value should be between %u and %u.", apiName, currentSiteValue, *si, minCount, maxCount);
		    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsgOut);
		    status = false;
		    
		}
		else
		    siteValues[site] = currentSiteValue;
	    }
	    if (countMode == 1) {
		siteValues.clear();
		siteValues.push_back(siteValue);
	    }
		
	}
    }
    else {
	status = false;
	char errMsgOut[256];
	sprintf(errMsgOut, "Error In %s,  the count is UTL_VOID", apiName);
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsgOut);
    }

#endif // !defined (STAND_ALONE)

    return status;
}

/// @par
/// Update the loop count value at the specified vector location
/// The vector offset is the offset in terms of the source pattern object.
/// This method only updates the value in the SegmentLookup object, the work-space
/// is left unchanged.  Note the siteValues are returned from
/// the UTLPatternSupport::GetAndCheckCountValues method.
//------------------------------------------------------------------------------------------
void UTLPatternSupport::
ChangeSegLookupLoopValue(const UTLDigitalSlice& digSlice, 
			 int src_offset, 
			 const char* siteValuesStr,
			 const std::vector<unsigned int>& siteValues)
{
#if !defined(STAND_ALONE)
    std::string sValueStr;
    if (siteValues.size() > 1) 
	sValueStr = siteValuesStr;
    UTLSrcPatVarSupport srclv = GetSourcePatternVar(digSlice);
    PatternLV* srcLV = UTLSupportGetPatternLV(srclv.GetID());
    if (srcLV != NULL) {
	EV_SegmentLookup* seglookup = srcLV->GetSegmentLookup(0);
	if (siteValues.size() == 1)
	    seglookup->AddPendingChange(EVP_LoopCountChange, src_offset, siteValues[0]);
	else {

	    // check to see if the active burst is in multisite mode.
	    bool perSiteExecution = (GetPatternStatus() & UTL_PAT_PER_SITE_EXECUTE);
	    if (perSiteExecution == true) 
		seglookup->AddPendingChange(EVP_LoopCountChange, src_offset, siteValues);
	    else {
		EV_String errorStr;
		EVO_PatSetup *patsetup =  EV_CURTP->GetActivePatSetup();
		const char* setupName = "";
		if (patsetup != NULL)
		    setupName = patsetup->GetName();

 		errorStr.sprintf ("Call to DIGITAL.ModifyLoopCounter on location '%d' of Pattern '%s' with multisite value '%s', which is not supported in this context, This PerSite attribute of this row is false (PatternSetup %s)", 
				  src_offset, (const char *)GetName(), sValueStr.c_str(), setupName);
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER,  errorStr.getString ()); 
	    }
	    
	}
    }
#endif // !defined(STAND_ALONE)
}



/// @par
/// Update the rpt count value at the specified vector location
/// The vector offset is the offset in terms of the source pattern object.
/// This method only updates the value in the SegmentLookup object, the work-space
/// is left unchanged. Note the siteValues are returned from
/// the UTLPatternSupport::GetAndCheckCountValues method.
void UTLPatternSupport::
ChangeSegLookupRptCountValue(const UTLDigitalSlice& digSlice, 
			     int src_offset, 
			     const char* siteValuesStr,
			     const std::vector<unsigned int>& siteValues)
{
#if !defined(STAND_ALONE)
    UTLSrcPatVarSupport srclv = GetSourcePatternVar(digSlice);
    PatternLV* srcLV = UTLSupportGetPatternLV(srclv.GetID());
    if (srcLV != NULL) {
	EV_SegmentLookup* seglookup = srcLV->GetSegmentLookup(0);
	if (siteValues.size() == 1)
	    seglookup->AddPendingChange(EVP_RptCountChange, src_offset, siteValues[0]);
	else {

	    // check to see if the active burst is in multisite mode.
	    bool perSiteExecution = (GetPatternStatus() & UTL_PAT_PER_SITE_EXECUTE);
	    if (perSiteExecution == true) 
		seglookup->AddPendingChange(EVP_RptCountChange, src_offset, siteValues);
	    else {
		EV_String errorStr;
		EVO_PatSetup *patsetup =  EV_CURTP->GetActivePatSetup();
		const char* setupName = "";
		if (patsetup != NULL)
		    setupName = patsetup->GetName();


 		errorStr.sprintf ("Call to DIGITAL.ModifyRepeatCounter on location '%d' of Pattern '%s' with multisite value '%s', which is not supported in this context, This PerSite attribute of this row is false (PatternSetup %s)", 
				  src_offset, (const char *)GetName(), siteValuesStr, setupName);
		UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ()); 
	    }
	    
	}
    }
#endif // !defined(STAND_ALONE)
}

/// @par
/// Returns true if the sepcified vector location (in terms of the desitination pattern object)
/// contains a rpt micro-instruction
bool UTLPatternSupport::
ValidRptLocation(const UTLDigitalSlice& digSlice, int generic_vec_offset)
{
    bool valid = false;
#if !defined(STAND_ALONE)
    UTLSrcPatVarSupport srclv = GetSourcePatternVar(digSlice);
    PatternLV* srcLV = UTLSupportGetPatternLV(srclv.GetID());
    if (srcLV != NULL) {
	EV_SegmentLookup* seglookup = srcLV->GetSegmentLookup(0);
        bool isLoopInstr = false;
	valid = seglookup->ValidChangeLocation(EVP_RptCountChange, generic_vec_offset, isLoopInstr);
    }
#endif // !defined(STAND_ALONE)
    return valid;
}

/// @par
/// Returns true if the sepcified vector location (in terms of the desitination pattern object)
/// contains a loop micro-instruction.
bool UTLPatternSupport::
ValidLoopCountLocation(const UTLDigitalSlice& digSlice, int generic_vec_offset)
{
  bool valid = false;
#if !defined(STAND_ALONE)
  UTLSrcPatVarSupport srclv = GetSourcePatternVar(digSlice);
  PatternLV* srcLV = UTLSupportGetPatternLV(srclv.GetID());
   if (srcLV != NULL) {
     EV_SegmentLookup* seglookup = srcLV->GetSegmentLookup(0);
     bool isLoopInstr = false;
     valid = seglookup->ValidChangeLocation(EVP_LoopCountChange, generic_vec_offset, isLoopInstr);
   }
#endif // !defined(STAND_ALONE)
  return valid;
}

/// @par
/// Returns true if the sepcified vector location (in terms of the source pattern object)
/// contains a loop or LCn micro-instruction (ie., LoopA, LoopB, LCA, LCC etc.).  The 
/// containsLoopInstr parameter will be true if the instruction was a Loop (ie., LoopA, LoopB, etc.)
bool UTLPatternSupport::
ValidLoopCountLocation(const UTLDigitalSlice& digSlice, int generic_vec_offset, bool& containsLoopInstr)
{
  bool valid = false;
  containsLoopInstr = true;
#if !defined(STAND_ALONE)
  UTLSrcPatVarSupport srclv = GetSourcePatternVar(digSlice);
  PatternLV* srcLV = UTLSupportGetPatternLV(srclv.GetID());
   if (srcLV != NULL) {
     EV_SegmentLookup* seglookup = srcLV->GetSegmentLookup(0);
     valid = seglookup->ValidChangeLocation(EVP_LoopCountChange, generic_vec_offset, containsLoopInstr);
   }
#endif // !defined(STAND_ALONE)
  return valid;
}

/// @par
/// This method returns 1 if there are at least req_cycles between the start_vec and the
/// end_vec. It returns 0 if there are not at least req_cycles between the vectors and it
/// returns -1 if it cannot be determined how many cycles are between the start and stop
/// vectors (this will occur if there are jmps/jsr/jsri or cjmps which use any COND other
/// than counters).
int UTLPatternSupport::
CheckCyclesBetweenVecs(const UTLDigitalSlice& digSlice, int start_vec, int end_vec, int req_cycles, bool includeLastVec)
{
    int retVal = -1;
    UTLSrcPatVarSupport srclv = GetSourcePatternVar(digSlice);
    PatternLV* srcLV = UTLSupportGetPatternLV(srclv.GetID());
    if (srcLV != NULL) {
        EV_SegmentLookup* seglookup = srcLV->GetSegmentLookup(0);
        retVal = seglookup->CheckCyclesBetweenVecs(start_vec, end_vec, req_cycles, includeLastVec);
    }
    return retVal;
}



// ---------------------------------------------------------------------------
// Pattern support: Static services
// ---------------------------------------------------------------------------

/// @par
/// Static method to convert the digital type name to digital type identifier.
unsigned int UTLPatternSupport::
GetDigitalTypeId(const char *digitalTypeName)
{
    EVP_DigitalId digital_type(digitalTypeName);
    return ((int)digital_type);
}

// ---------------------------------------------------------------------------

/// @par
/// Static method to convert the digital type identifier to digital type name.
const char* UTLPatternSupport::
GetDigitalTypeIdName(const unsigned int digital_type_id)
{
    EVP_DigitalId digital_type(digital_type_id);
    return (digital_type.GetName());
}

/// @par
/// Static method to register a DigitalType name with the test program ojbect.
/// Used by digital type drivers to report their DigitalType names to the system.
void UTLPatternSupport::
RegisterDigitalTypeName(const char* digtype_name, bool installed)
{
    if (digtype_name == NULL) return;

    if (installed) {
	EVP_DigitalId digid(digtype_name, true);
    }
    else {
	EVP_DigitalId digid(digtype_name, false);
    }
}



#if !defined(STAND_ALONE)

/// @par
/// method to get the DomainID for the specified SyncRefId.
int UTLPatternSupport::
GetSyncRefDomainId(const unsigned int syncrefid)
{
    GlobalTriggerRefId refid(syncrefid);
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL) {
        EV_Cpgid cpgid = tipat->GetCpgid();
	int cpgidv = (int)cpgid;
	return refid.GetDomainId(cpgidv);
    }
    return -1;
}

#endif // !defined(STAND_ALONE)


/// @par
/// Static method to convert the SyncRefId identifier to SyncRefName name.
const char* UTLPatternSupport::
GetSyncRefName(const unsigned int syncrefidv)
{
    TriggerRefId syncrefid(syncrefidv - GlobalTriggerRefStartValue);
    return syncrefid.GetName();
}

/// @par
/// Static method to convert the SyncRef name to SyncRefId identifier.
unsigned int UTLPatternSupport::
GetSyncRefId(const char *syncRefName)
{
    TriggerRefId syncrefid(syncRefName);
    return ((int)syncrefid + GlobalTriggerRefStartValue);
}


#if !defined(STAND_ALONE)
static void splitPatternLabel(const StringS& pat_label, StringS& pat_name, StringS& label)
{
    IntS name_length = pat_label.Length ();
    if (name_length > 0) {
	// Check whether its in Pattern.Label format
	IntS delimiter_position = pat_label.Find (".");
	if (delimiter_position > 0) {
	    // Separate the Pattern and Label
	    pat_name = pat_label.Substring (0, delimiter_position);
	    label = pat_label.Substring (delimiter_position + 1, name_length);
	}
	else {
	    pat_name = pat_label;
	    label = "";
	}
    }
}
#endif // STAND_ALONE



/// @par
// Staic method that validates the specified Pattern for the active context, Returns the PatternID for the pattern
// and the Pattern Labelid if the name contained a label. The PatternID will be >= 0 if the 
// Pattern exists and is in the current active context and the label (if supplied) is valid. 
// Also the LabelId will be >= 0, if the label is in the pattern.  
int UTLPatternSupport::
ValidatePattern (const UTL::StringS &PatName, const UTL::StringS &MethodName, int& LabelId)
{
    int patid = -1;
#if !defined(STAND_ALONE)

    EVO_PatSetup *patsetup =  EV_CURTP->GetActivePatSetup();
    int patSetupId = -1;
    UTLPatLabelCache::ProgramPatternLabelCache* labelCache = NULL;
    const char* psetup_name = NULL;
    if (patsetup != NULL) {
	psetup_name = patsetup->GetName();

	patSetupId = patsetup->GetPatSetupId();
	bool cacheValid = false;
	labelCache = UTLPatLabelCache::ProgramPatternLabelCache::getInstance();
	if (labelCache) {
	    cacheValid = labelCache->GetPatternLabelInfo(patSetupId, PatName, patid, LabelId);
	}
	if (cacheValid) 
	    return patid;
    }


    StringS patternName;
    StringS patternLabel;
    splitPatternLabel(PatName, patternName, patternLabel);

    const char *pattern_name = (const char *)patternName;
    EVO_TIPattern* tipat = (EVO_TIPattern*)TR_FindSymbol(pattern_name, EV_TI_PATTERN);
    if (tipat != NULL)
      patid = tipat->GetTIPatternID();

    const char *method_name = (const char *)MethodName;
    if (UTL_PROPERTY_MANAGER::GetPropertyValidation () == true) {
        if (patsetup == NULL) {
            // Check 1: Ensure we are under VLSI context
            EV_String errorStr;
            errorStr.sprintf ("Attempting to perform '%s' for Pattern '%s', without proper pattern setup object in scope.", method_name, pattern_name);
            UTL_ReportError (UTL_ERR_INVALID_CONTEXT, errorStr.getString ());
	    patid = -1;
        } // if (patsetup == NULL)
        else {
            const char* psetup_name = patsetup->GetName();
            if (tipat == NULL) {
	        EV_String errorStr;
                errorStr.sprintf ("Attempting to perform '%s' for Pattern '%s'. Unable to find the Pattern in currently active digital setup '%s'.", method_name, pattern_name, psetup_name);
	        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
		patid = -1;
	    }
	    else {
		// check to see that this pattern object is in the context of the active pattern sequence
		bool in_context = false;

		int numAncestors = tipat->NumAncestors();
                if (numAncestors > 0) {
		    std::vector<BaseStatusObj *> uniqueAncestors(numAncestors);
                    int numUnique = tipat->GetUniqueAncestorObjects( tipat, numAncestors, &uniqueAncestors.at(0), EV_PAT_SETUP);
			EVO_PatSetup *objPtr;
                    for (int i = 0; i < numUnique && in_context == false; i++) {
			    objPtr = (EVO_PatSetup *)uniqueAncestors[i];
                        if (objPtr == patsetup) {
					in_context = true;
				}
			}
		} 
		if (in_context == false) {
		    EV_String errorStr;
                    errorStr.sprintf ("Attempting to perform '%s' for Pattern '%s'. Unable to find the Pattern in currently active digital setup '%s'.", method_name, pattern_name, psetup_name);
		    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
		    patid = -1;
		}
		
	    } // if ( myPattern == 0 )
        } // else part of if (pseqPtr == NULL)
    } // if (UTL_PROPERTY_MANAGER::GetPropertyValidation () == true)


	// check to see if the pattern label is valid
    if (tipat != NULL && patternLabel != NULL && patternLabel != "") {
	    
	//bool valid_label = false;
	const char* label_name = (const char*)PatName;
	Expr* ee = BaseSymbol::ExprLookup(label_name);
	if (ee != NULL) {
	    const EV_Plid plid  = ee->GetPlid(/*site*/);
	    if (plid.Valid()) {
		//valid_label = true;
		LabelId = (int)plid;
	    }
	}
	else {
	    EV_String errorStr;
	    errorStr.sprintf ("Attempting to perform '%s' for Pattern '%s' in active digital setup '%s'. Unable to find the Pattern label '%s'.", method_name, pattern_name, psetup_name, label_name);
	    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
	    LabelId = -1;
		patid = -1;
	}
    }
    
    // update the label cache data.
    labelCache->AddPatternLabelInfo(patSetupId, PatName, patid, LabelId);

#endif // !defined(STAND_ALONE)

    return patid;
}

/// @par
// Staic method that validates the specified Pattern for the active context, Returns the PatternID for the pattern
// and the Pattern Labelid if the name contained a label. The PatternID will be >= 0 if the 
// Pattern exists and is in the current active context and the label (if supplied) is valid. 
// Also the LabelId will be >= 0, if the label is in the pattern.  
int UTLPatternSupport::
ValidatePattern (const UTL::StringM &PatName, const UTL::StringS &MethodName, UTL::IntM& LabelIdM)
{
    int tipatid = -1;

 #if !defined(STAND_ALONE)
    SiteIter si = ActiveSites.Begin();
    StringS LabelNameFirstSite = PatName[*si];
    if (PatName == LabelNameFirstSite) {
	int labelId = -1;
        tipatid = ValidatePattern (LabelNameFirstSite, MethodName, labelId);
        if ( tipatid < 0 || labelId < 0 ) 
            // invalid label.
            return -1;
        LabelIdM = labelId;
    }
    else {
	
 	int labelId = -1;
	boost::container::flat_map<UTL::StringS, int> labelValidate;
	boost::container::flat_map<UTL::StringS, int>::iterator iterLabel;

	labelValidate.reserve(ActiveSites.GetNumSites());
	for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
	    if ( (iterLabel = labelValidate.find(PatName[*iter]))!= labelValidate.end()) { 
		LabelIdM[*iter] = iterLabel->second;
		continue;
	    }
	    tipatid = ValidatePattern (PatName[*iter], MethodName, labelId);
	    if ( tipatid < 0 || labelId < 0 ) 
		// invalid label.
		return -1;
	    
	    LabelIdM[*iter] = labelId;
	    labelValidate.insert(std::make_pair(PatName[*iter],labelId));
	}
	if ( labelValidate.size() == 1) 
	    // single value for all sites, set to scalar value.
	    LabelIdM = labelId;
    }
#endif
    return tipatid;
}


/// @par
/// Update the global PinReferenceInfo if the global object is dirty. This should be called
/// before calling GetPinReferenceInfo to make sure the data is current.
void UTLPatternSupport::
UpdatePinReferenceInfo(const char* refname)
{
#if !defined(STAND_ALONE)
  PinReferenceId dsprefid(refname);
  if (dsprefid.Valid() == FALSE)
      return;

  int refid = (int)dsprefid;
  EVO_PatSetup *patsetup =  EV_CURTP->GetActivePatSetup();
  int namespace_id = patsetup->GetCpgid();
  if (namespace_id < 0) return; 
  
  int refType = EV_CURTP->Stage2()->GetGlobalPinReferenceType(refid, namespace_id);
  if (refType == -1) {
      // GlobalReferenceData was cleared, loading patterns will restore it.
      patsetup->LoadDspReferences();
  }
#endif
}

/// @par
/// Returns ReferenceType and pins that are associated with the specified refname. This
/// method is called within context, the PinReference info is scoped per PatSetup.
UTL_ReferenceType UTLPatternSupport::
GetPinReferenceInfo(const char* refname, UTL::PinML& pins)
{

  UTL_ReferenceType reftype = UTL_PAT_REF_Invalid;
#if !defined(STAND_ALONE)
  PinReferenceId dsprefid(refname);
  if (dsprefid.Valid() == FALSE) return reftype;

  int refid = (int)dsprefid;
  EVO_PatSetup *patsetup =  EV_CURTP->GetActivePatSetup();
  int namespace_id = patsetup->GetCpgid();
  if (namespace_id < 0) return reftype; // Error 
 
  UTL_ReferenceType preftype = (UTL_ReferenceType)EV_CURTP->Stage2()->GetGlobalPinReferenceType(refid, namespace_id);
  switch (preftype) {
    case UTL_PAT_REF_DSPSend: reftype = UTL_PAT_REF_DSPSend; break;
    case UTL_PAT_REF_RegSend: reftype = UTL_PAT_REF_RegSend; break;
    case UTL_PAT_REF_Capture: reftype = UTL_PAT_REF_Capture; break;
    case UTL_PAT_REF_Align:   reftype = UTL_PAT_REF_Align; break;
    default: break;
  }

  EV_Pgid pgid_pins = EV_CURTP->Stage2()->GetGlobalPinReferencePins(refid, namespace_id);
  // convert the pins into a pinml

  pins = UTL_GetPinMLFromPgid(pgid_pins);
#endif // !defined(STAND_ALONE)
  return reftype;
}
// Currently only used by xs_digital in XS_DSPSend.cpp
// To replace method GetPinReferenceInfo()
UTL_ReferenceType UTLPatternSupport::
ValidatePinReferenceInfo(const char* refname, UTL::PinML& user_pins,
			 bool &invalid_pins, UTL_MuxModeType& mux_mode)
{
   invalid_pins = TRUE;
   mux_mode = UTL_MuxInvalid;
   UTL_ReferenceType reftype = UTL_PAT_REF_Invalid;
#if !defined(STAND_ALONE)

   PinReferenceId dsprefid(refname);
   if (dsprefid.Valid() == FALSE) return reftype;

   int refid = (int)dsprefid;

   EVO_PatSetup *patsetup =  EV_CURTP->GetActivePatSetup();
   int namespace_id = (int)patsetup->GetCpgid();
   if (namespace_id < 0) {
      EV_String errorStr;
      errorStr.sprintf("No active Pattern Setup was found while attempting to validate DSP control information.");
      UTL_ReportError (UTL_ERR_INVALID_CONTEXT, errorStr.getString());
   }

   reftype = (UTL_ReferenceType)EV_CURTP->Stage2()->GetGlobalPinReferenceType(refid, namespace_id);
   const EV_Pgid pgid_dsp_pins = EV_CURTP->Stage2()->GetGlobalPinReferencePins(refid, namespace_id);

   // convert the pins into a PinML
   // resides in /vobs/vars/pin/utl_PinML.cpp
   // Needs /vobs/vars/include/dev/PinSupport.h
   UTL::PinML dsprefpins = UTL_GetPinMLFromPgid(pgid_dsp_pins);
   if (dsprefpins != UTL::UTL_VOID) { 
      EV_Pgid user_mux_pgid = 0;
      patsetup->GetMuxPins(pgid_dsp_pins, mux_mode, user_mux_pgid);
      UTL::PinML expanded_user_pins = UTL_GetPinMLFromPgid(user_mux_pgid);
      if (mux_mode != UTL_MuxInvalid)  {
         // Check the expanded pins against the dsp reference pins stored
         // in the TestProg object for this digital id + dsp reference
         // name of interest.  The expanded pins must be a subset or equal 
         // the equivalent pins contained within dsprefpins.
         if (expanded_user_pins <= dsprefpins) {
            invalid_pins = FALSE;
         }
         user_pins = expanded_user_pins;
      }
   }
#endif // !defined(STAND_ALONE)
   return reftype;
}

bool
UTLPatternSupport::tr_sp_using_hw ()
{
#if !defined(STAND_ALONE)
    return (tr_sp -> execute_mode == EVx_USING_HW) ? true : false;
#else
    return false;
#endif
} 



// ---------------------------------------------------------------------------

/// @cond DoNotProcess
// Get the system pipeline numbers based on the installed digital
int UTLPatternSupport::
GetPatternSendPipeline()
{
    int sendPipeline =0;
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL)
	sendPipeline = tipat->GetSystemSendPipeline();
    return sendPipeline;
}

// ---------------------------------------------------------------------------

int UTLPatternSupport::
GetPatternMatchPipeline()
{
    int matchPipeline = 0;
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL)
	matchPipeline = tipat->GetSystemMatchPipeline();
    return matchPipeline;
}

// ---------------------------------------------------------------------------

void UTLPatternSupport::
SetPatternSendPipeline(int sendPipeline)
{ 
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL)
	tipat->UpdateSendPipeline(sendPipeline);
}

// ---------------------------------------------------------------------------

void UTLPatternSupport::
SetPatternMatchPipeline(int matchPipeline)
{
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL)
	tipat->UpdateMatchPipeline(matchPipeline);
}

// ---------------------------------------------------------------------------

int UTLPatternSupport::
GetVectorBlockSize()
{
    return (EV_VECTOR_BLOCK_SIZE * EPF_BLOCK_MULT);
}

// returns rev check value used by TS revision check unit tests
int UTLPatternSupport::
GetUnitTestRevCheckValue() 
{
    int revCheckValue = -1;
    EVO_TIPattern* tipat = UTLSupportGetTIPattern(GetID());
    if (tipat != NULL)
        revCheckValue = tipat->GetUnitTestRevCheckValue();
    return revCheckValue;
}

/// @endcond

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLSrcPatVarSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLSrcPatVarSupport class - Class for source pattern variation model support.
// ---------------------------------------------------------------------------

/// @brief %UTLSrcPatVarSupport class - Digital Model Support
/// @par
/// The UTLSrcPatVarSupport class is the source pattern variation support class.
/// The source pattern variation is created for each source pattern domain.
/// For non multi-time-domain there is single source pattern variation.
/// For multi-time-domain there is single source pattern variation per domain.
/// 
/// For normal usage, the UTLSrcPatVarSupport is obtained from UTLPatternSupport.
/// Use GetDigitalSliceIter() to iterate over data ratios within the source pattern.
///
/// Note: A pin of source pattern might need translation to multiple digital types.
///       Use GetValidDigitalTypePins() to get list of all valid pins for a digital type.
/// 
/// @par Example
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

// ---------------------------------------------------------------------------
// Source Pattern Variation support: General object support
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// Default constructor.
/// Useful for creating array of pattern support objects.
/// For normal usage, the UTLSrcPatVarSupport is obtained from UTLPatternSupport.
UTLSrcPatVarSupport::
UTLSrcPatVarSupport() :
    UTLBaseWrapper(UTLBaseWrapper::SRC_PATLV),
    cache_enabled(false),
    m_ws_ptr(NULL),
    m_scan_ws_ptr(NULL)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new pattern support object given the identifier.
/// For normal usage, the UTLSrcPatVarSupport is obtained from UTLPatternSupport.
UTLSrcPatVarSupport::
UTLSrcPatVarSupport(const unsigned int srcPatVarId) :
    UTLBaseWrapper(UTLBaseWrapper::SRC_PATLV, srcPatVarId),
    cache_enabled(false),
    m_ws_ptr(NULL),
    m_scan_ws_ptr(NULL)

{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Copy constructor
UTLSrcPatVarSupport::
UTLSrcPatVarSupport(const UTLSrcPatVarSupport& ot) :
    UTLBaseWrapper(UTLBaseWrapper::SRC_PATLV, ot.GetID()),
    cache_enabled(false),
    m_ws_ptr(NULL),
    m_scan_ws_ptr(NULL)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Assignment operator
UTLSrcPatVarSupport& UTLSrcPatVarSupport::
operator=(const UTLSrcPatVarSupport& ot)
{
    SetID(ot.GetID());
    cache_enabled = false;
    m_ws_ptr = NULL;
    m_scan_ws_ptr = NULL;
    return (*this);
}

// ---------------------------------------------------------------------------

/// @par
/// Destructor
UTLSrcPatVarSupport::
~UTLSrcPatVarSupport()
{
    cache_enabled = false;
    m_ws_ptr = NULL;
    m_scan_ws_ptr = NULL;
}

// ---------------------------------------------------------------------------
// Source Pattern Variation support: General services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------


const std::string UTLSrcPatVarSupport::
GetName() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL)
        return (std::string(patlv->GetName()));
    return (std::string());
}

#if !defined(STAND_ALONE)

/// @par
/// This method return the pattern name.
/// Returns UTL_VOID, for invalid source pattern support object.

/*
const UTL::StringS UTLSrcPatVarSupport::
GetName() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL)
        return (UTL::StringS(patlv->GetName()));
    return (UTL::StringS());
}
*/

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method return pattern workspace for pattern object.
/// Returns invalid UTLPatternNameSpace, for invalid source pattern.
const UTLPatternNamespaceSupport UTLSrcPatVarSupport::
GetPatternNameSpace() const
{
#if !defined(STAND_ALONE)
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EV_Cpgid cpgid = patlv->GetCpgid();
        return (UTLPatternNamespaceSupport((int)cpgid));
    }
#else
    return UTLPatternNamespaceSupport(0);
#endif
    return (UTLPatternNamespaceSupport());
}


// ---------------------------------------------------------------------------

/// @par
/// This method return the parent pattern support object.
/// Returns invalid UTLPatternSupport, for invalid source pattern.
UTLPatternSupport UTLSrcPatVarSupport::
GetParent() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EVO_TIPattern* tipat = patlv->GetParentObj();
        if (tipat != NULL)
            return (UTLPatternSupport(tipat->GetTIPatternID()));
    }
    return (UTLPatternSupport());
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the source pattern type.
/// Returns invalid UTLPatternType, for invalid source pattern.
/// Note: Use GetPatternContent() identifies the pattern type (e.g., Logic, Scan, ...).
UTLPatternType UTLSrcPatVarSupport::
GetPatternType() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
	EV_PatternType pattype = patlv->GetPatternType();
	UTLPatternContent patcontent = pattype.GetPatternContent();
	int pdata_ratio = pattype.GetDataRatio();
	EVP_DigitalId digid = pattype.GetDigitalType();

	return (UTLPatternType(patcontent, (unsigned int)digid, pdata_ratio));
    }
    return (UTLPatternType(UTL_END_PATTERN_CONTENT_TYPES, 0, 0));
}

// ---------------------------------------------------------------------------

/// @par
/// Returns the translation type for current pattern variation.
UTL_TranslationType UTLSrcPatVarSupport::
GetTranslationType() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
	return patlv->GetTranslationType();
    }
    return LV_NoTranslation;
}

/// @par
/// This method return the translation vector for partial translation.
/// Returns -1, if partial translation is not valid for the instrument pattern.
int UTLSrcPatVarSupport::
GetTranslationVec() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
	return patlv->GetTranslationVec();
    }
    return -1;
}


// ---------------------------------------------------------------------------

/// @par
/// This method is used to return set of DomainGWid for the source pattern.
/// Use UTLDomainGWidSupport to get per slice GWids for given DomainGWid.
/// Returns empty set, for invalid source pattern or if pattern does not contain DomainGWid.
void UTLSrcPatVarSupport::
GetGWidsByDomain(std::set<unsigned int>& domainGWidSupport) const
{
    domainGWidSupport.clear();
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        patlv->GetGWidsByDomain(domainGWidSupport);
    }
}

class OpenFileToBlocks
{
public:
    OpenFileToBlocks(PatternLV* patlv, 
                      EVf_FlexVToc *& VToc, 
                      EVf_FlexToc *& WSToc, 
                      const EV_PatternType& pat_type,
                      UTL_SrcBlkType block_type = UTL_NormalBlk,
		     int data_ratio = 1): flex_file(NULL), tipat(NULL)
    {
	
        tipat = patlv->GetParentObj();
        flex_file = patlv->EVp_OpenFileToBlocks (VToc, WSToc, pat_type, block_type, data_ratio);
    };

    ~OpenFileToBlocks()
    {
        if ( !tipat->FlexFileShared()) 
        {
            flex_file->CloseFile();
            delete flex_file;
	    flex_file = NULL;
	    tipat = NULL;
        }
    };

    EVf_FlexFile * getFlexFile()
    {
        return flex_file;
    };

private:
    EVf_FlexFile *flex_file;
    EVO_TIPattern* tipat;
};

/// @par
/// This method is used to return the per vector DomainGWid for given blockNum.
/// Use UTLDomainGWidSupport to get per slice GWids for given DomainGWid.
/// The valid blockNum value is: 0 <= blockNum < GetNumBlocks()
/// Returns empty vector, for invalid source pattern, blockNum or if pattern does not contain DomainGWid.
void UTLSrcPatVarSupport::
GetVectorGWidsByDomain(int blockNum, std::vector<unsigned int>& domainGWidSupport) const
{
#if !defined(STAND_ALONE)
    bool completeLoad = true;

    domainGWidSupport.clear();
    EVf_Section* header = NULL;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if ((patlv != NULL) && (blockNum >= 0)) {
        bool block_dirty = IsBlockDirty(blockNum);
        if ((block_dirty == true) || (completeLoad == true)) {
            // Then we need to load
            if (block_dirty == true) {
                // load from work space
                WSVectorDataStorage* ws_ptr = GetWSPtr();
                if (ws_ptr == NULL) {
                    // Error: Error in pattern workspace. Pin is dirty but there is no workspace?
                    return;
                }
                ws_ptr->GetDomainGWIDArray(blockNum, domainGWidSupport);
            } // if (block_dirty == true)
            else {
                // load from file
                EVf_FlexVToc* VToc = NULL;
                EVf_FlexToc* WSToc = NULL;
                const EV_PatternType pattype;
                OpenFileToBlocks openFileToBlocks(patlv, VToc, WSToc, pattype, UTL_NormalBlk, 1);
                EVf_FlexFile *flex_file = openFileToBlocks.getFlexFile();
                if (VToc == NULL) {
                    goto corrupt_file_error;
                }

                int SectIndexes[EV_END_VECTOR_COMPONENTS];
                PatternLV::EVp_SetSectionIndexes (VToc, SectIndexes);
                int section_index = SectIndexes[EV_VECTOR_DOMAIN_GWID];
                if (section_index == -1) return;

                header = VToc->ReadSectionHeader(section_index, blockNum);
                if (header == NULL)
                    goto corrupt_file_error;

                int NumVecs = 0;
                int bytes_read = header->FLreadInt32(NumVecs);
                if (bytes_read != sizeof(int)) {
                    goto corrupt_file_error;
                }

                // make the buffer big enough for storing NumVecs records.
                domainGWidSupport.resize(NumVecs);
                unsigned int* domain_gwid_array = domainGWidSupport.data();

                /* Read domain gwid record from file */
                bytes_read = header->FLreadInt32Array((int*)domain_gwid_array, NumVecs);
                if (bytes_read != NumVecs*sizeof(int)) {
                    goto corrupt_file_error;
                }
                header->FLFinshSectionRead();
                delete header;
            } // else part of if (block_dirty == true)
        } // f ((block_dirty == true) ...)
    } // if ((patlv != NULL)
    return;

corrupt_file_error:
    if (header != NULL) delete header;
    if (patlv != NULL) patlv->DisplayCorruptFileError();
    return;
#endif
}

/// @par
/// This method is used to return set of GWid for the given digital slice of the pattern.
/// Use UTLGWidSupport object to get additional information for given GWid.
/// Returns empty set, for invalid source pattern, digital slice or if pattern does not contain GWid.
void UTLSrcPatVarSupport::
GetGWidsBySlice(const UTLDigitalSlice& digSlice, std::set<unsigned int>& gwidSupport) const
{
    gwidSupport.clear();
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        patlv->GetGWidsBySlice(digSlice, gwidSupport);
    }
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns vector of GWid identifier (one per vector) for given digital slice block of source pattern.
/// The valid blockNum value is: 0 <= blockNum < GetNumDigitalSliceBlocks()
/// Returns empty vector, if either the blockNum or source pattern is invalid or pattern does not contain GWid identifiers.
/// Note: The returned vector identifier is local to the pattern. To use it for UTLGWidSupport,
///       first convert it from local to global GWid identifier using GetLGWidToGWidLookup() lookup.
/// Note: Use UTLGWidSupport for getting more information given the global vector identifier.
void UTLSrcPatVarSupport::
GetVectorGWidsBySlice(const UTLDigitalSlice& digSlice, int blockNum, std::vector<unsigned int>& gwidSupport) const
{
    gwidSupport.clear();
    bool completeLoad = true;
    UTLSrcPatVarSupport* ptr = ((UTLSrcPatVarSupport*)this);
    int numVectorData = 0;
    EVf_Section* header = NULL;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if ( patlv == NULL )
        return;

    if ( (patlv != NULL) && (blockNum >= 0) ) {
        bool block_dirty = IsDigitalSliceBlockDirty(digSlice, blockNum);
        if ( (block_dirty == true) || (completeLoad == true) ) {
            // Then we need to load
            if ( block_dirty == true ) {
                // load from work space
                WSVectorDataStorage* ws_ptr = GetWSPtr(digSlice.GetDataRatio());
                if ( ws_ptr == NULL ) {
                    // Error: Error in pattern workspace. Pin is dirty but there is no workspace?
                    return;
                }
                ws_ptr->GetGWIDArray(blockNum, gwidSupport);
            }
            else {
                // load from file

                EVf_FlexVToc* VToc = NULL;
                EVf_FlexToc* WSToc = NULL;
                const EV_PatternType pattype;
                OpenFileToBlocks openFileToBlocks(patlv, VToc, WSToc, pattype, UTL_NormalBlk, digSlice.GetDataRatio());
                EVf_FlexFile *flex_file = openFileToBlocks.getFlexFile();
                if ( VToc == NULL ) {
                    goto corrupt_file_error;
                }

                int SectIndexes[EV_END_VECTOR_COMPONENTS];
                PatternLV::EVp_SetSectionIndexes (VToc, SectIndexes);
                int section_index = SectIndexes[EV_VECTOR_GWID];
                if (section_index == -1) return;

                header = VToc->ReadSectionHeader(section_index, blockNum);
                if ( header == NULL )
                    goto corrupt_file_error;

                int NumVecs = 0;
                int bytes_read = header->FLreadInt32(NumVecs);
                if ( bytes_read != sizeof(int) ) {
                    goto corrupt_file_error;
                }

                // make the buffer big enough for the worst case pattern, which is an X2
                // pattern where each vector expands to 4 vectors.
                gwidSupport.resize(NumVecs);
                int* gwid_buffer = (int*)gwidSupport.data();

                /* Read pattern select record from file */
                bytes_read = header->FLreadInt32Array(gwid_buffer, NumVecs);
                if ( bytes_read != NumVecs*sizeof(int) ) {
                    goto corrupt_file_error;
                }
                header->FLFinshSectionRead();
                delete header;

            }
        }
    }

    return;

corrupt_file_error:
    if (header != NULL) delete header;
    if (patlv != NULL) patlv->DisplayCorruptFileError();
    return;
}

// ---------------------------------------------------------------------------

std::vector<unsigned int> UTLSrcPatVarSupport::
GetLGWidToGWidLookup() const
{
    const PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        const IntArray& ltogids = patlv->m_GWIdSupport.GetLocalToGlobalIdLookup();
        int num_ids = ltogids.LargestDefined() + 1;
        unsigned int* ltogids_array = (unsigned int*)ltogids.GetArray();
        return (std::vector<unsigned int>(ltogids_array, ltogids_array + num_ids));
    }
    return (std::vector<unsigned int>());
}

// ---------------------------------------------------------------------------

/// @par
/// This method return local domain GWID identifier to global domain GWID identifier lookup.
/// Note: local domain GWID identifier is local to current pattern.
///       global domain GWID identifier is its equivalent identifier in the test program scope.
/// Normally used to convert local identifier returned by GetVectorGWidsByDomain() to equivalent global identifier.
/// Returns empty vector, for invalid source pattern or if pattern does not contain domain GWID identifiers.
std::vector<unsigned int> UTLSrcPatVarSupport::
GetLDomainGWidToDomainGWidLookup() const
{
    const PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        const IntArray& ltogids = patlv->m_DomainGWIdSupport.GetLocalToGlobalIdLookup();
        int num_ids = ltogids.LargestDefined() + 1;
        unsigned int* ltogids_array = (unsigned int*)ltogids.GetArray();
        return (std::vector<unsigned int>(ltogids_array, ltogids_array + num_ids));
    }
    return (std::vector<unsigned int>());
}

// ---------------------------------------------------------------------------

/// @par
/// This method is used to return set of DomainPatSelId for the source pattern.
/// Use UTLDomainPatSelIdSupport to get per slice PatSelIds for given DomainPatSelId.
/// Returns empty set, for invalid source pattern or if pattern does not contain DomainPatSelId.
void UTLSrcPatVarSupport::
GetPatSelIdsByDomain(std::set<unsigned int>& domainPatSelIdSupport) const
{
#if !defined(STAND_ALONE)
    domainPatSelIdSupport.clear();
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        patlv->GetPatSelIdsByDomain(domainPatSelIdSupport);
    }
#endif
}

/// @par
/// This method is used to return the per vector DomainPatSelId for given blockNum.
/// Use UTLDomainPatSelIdSupport to get per slice PatSelIds for given DomainPatSelId.
/// The valid blockNum value is: 0 <= blockNum < GetNumBlocks()
/// Returns empty vector, for invalid source pattern, blockNum or if pattern does not contain DomainPatSelId.
void UTLSrcPatVarSupport::
GetVectorPatSelIdsByDomain(int blockNum, std::vector<unsigned int>& domainPatSelIdSupport) const
{
#if !defined(STAND_ALONE)
    bool completeLoad = true;

    domainPatSelIdSupport.clear();
    EVf_Section* header = NULL;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if ((patlv != NULL) && (blockNum >= 0)) {
        bool block_dirty = IsBlockDirty(blockNum);
        if ((block_dirty == true) || (completeLoad == true)) {
            // Then we need to load
            if (block_dirty == true) {
                // load from work space
                WSVectorDataStorage* ws_ptr = GetWSPtr();
                if (ws_ptr == NULL) {
                    // Error: Error in pattern workspace. Pin is dirty but there is no workspace?
                    return;
                }
                ws_ptr->GetDomainPSelArray(blockNum, domainPatSelIdSupport);
            } // if (block_dirty == true)
            else {
                // load from file
                EVf_FlexVToc* VToc = NULL;
                EVf_FlexToc* WSToc = NULL;
                const EV_PatternType pattype;
                OpenFileToBlocks openFileToBlocks(patlv, VToc, WSToc, pattype, UTL_NormalBlk, 1);
                EVf_FlexFile *flex_file = openFileToBlocks.getFlexFile();
                if (VToc == NULL) {
                    goto corrupt_file_error;
                }

                int SectIndexes[EV_END_VECTOR_COMPONENTS];
                PatternLV::EVp_SetSectionIndexes (VToc, SectIndexes);
                int section_index = SectIndexes[EV_VECTOR_DOMAIN_PSEL_ID];
                if (section_index == -1) return;

                header = VToc->ReadSectionHeader(section_index, blockNum);
                if (header == NULL)
                    goto corrupt_file_error;

                int NumVecs = 0;
                int bytes_read = header->FLreadInt32(NumVecs);
                if (bytes_read != sizeof(int)) {
                    goto corrupt_file_error;
                }

                // make the buffer big enough for storing NumVecs records.
                domainPatSelIdSupport.resize(NumVecs);
                unsigned int* domain_pat_select_id_array = domainPatSelIdSupport.data();

                /* Read domain pattern select record from file */
                bytes_read = header->FLreadInt32Array((int*)domain_pat_select_id_array, NumVecs);
                if (bytes_read != NumVecs*sizeof(int)) {
                    goto corrupt_file_error;
                }
                header->FLFinshSectionRead();
                delete header;
            } // else part of if (block_dirty == true)
        } // f ((block_dirty == true) ...)
    } // if ((patlv != NULL)
    return;

corrupt_file_error:
    if (header != NULL) delete header;
    if (patlv != NULL) patlv->DisplayCorruptFileError();
    return;
#endif
}

/// @par
/// This method is used to return set of PatSelId for the given digital slice of the pattern.
/// Use UTLPatSelectSupport to get additional information for given PatSelId.
/// Returns empty set, for invalid source pattern, digital slice or if pattern does not contain PatSelId.
void UTLSrcPatVarSupport::
GetPatSelIdsBySlice(const UTLDigitalSlice& digSlice, std::set<unsigned int>& patSelIdSupport) const
{
#if !defined(STAND_ALONE)
    patSelIdSupport.clear();
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        patlv->GetPatSelIdsBySlice(digSlice, patSelIdSupport);
    }
#endif
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns vector of pattern select identifier (one per vector) for given digital slice block of source pattern.
/// The valid blockNum value is: 0 <= blockNum < GetNumBlocks()
/// Returns empty vector, if either the blockNum or source pattern is invalid or pattern does not contain pattern select identifiers.
/// Note: The returned vector identifier is local to the pattern. To use it for UTLPatSelectSupport,
///       first convert it from local to global pattern select identifier using GetLPSelIdToPSelIdLookup() lookup.
/// Note: Use UTLPatSelectSupport for getting more information given the global pattern select identifier.
void UTLSrcPatVarSupport::
GetVectorPatSelIdsBySlice (const UTLDigitalSlice& digSlice, int blockNum, std::vector<unsigned int>& patSelIdSupport) const
{
    patSelIdSupport.clear();
    bool completeLoad = true;
    UTLSrcPatVarSupport* ptr = ((UTLSrcPatVarSupport*)this);
    int numVectorData = 0;
    EVf_Section* header = NULL;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if ( patlv == NULL )
        return;

    if ( (patlv != NULL) && (blockNum >= 0) ) {
        bool block_dirty = IsDigitalSliceBlockDirty(digSlice, blockNum);
        if ( (block_dirty == true) || (completeLoad == true) ) {
            // Then we need to load
            if ( block_dirty == true ) {
                // load from work space
                WSVectorDataStorage* ws_ptr = GetWSPtr(digSlice.GetDataRatio());
                if ( ws_ptr == NULL ) {
                    // Error: Error in pattern workspace. Pin is dirty but there is no workspace?
                    return;
                }
                ws_ptr->GetPSelIdArray(blockNum, patSelIdSupport);
            }
            else {
                // load from file

                EVf_FlexVToc* VToc = NULL;
                EVf_FlexToc* WSToc = NULL;
                const EV_PatternType pattype;
                OpenFileToBlocks openFileToBlocks(patlv, VToc, WSToc, pattype, UTL_NormalBlk, digSlice.GetDataRatio());
                EVf_FlexFile *flex_file = openFileToBlocks.getFlexFile();
                if ( VToc == NULL ) {
                    goto corrupt_file_error;
                }

                int SectIndexes[EV_END_VECTOR_COMPONENTS];
                PatternLV::EVp_SetSectionIndexes (VToc, SectIndexes);
                int section_index = SectIndexes[EV_VECTOR_PSEL_ID];
                if (section_index == -1) return;

                header = VToc->ReadSectionHeader(section_index, blockNum);
                if ( header == NULL )
                    goto corrupt_file_error;

                int NumVecs = 0;
                int bytes_read = header->FLreadInt32(NumVecs);
                if ( bytes_read != sizeof(int) ) {
                    goto corrupt_file_error;
                }

                // make the buffer big enough for the worst case pattern, which is an X2
                // pattern where each vector expands to 4 vectors.
                patSelIdSupport.resize(NumVecs);
                int* pselid_buffer = (int*)patSelIdSupport.data();

                /* Read pattern select record from file */
                bytes_read = header->FLreadInt32Array(pselid_buffer, NumVecs);
                if ( bytes_read != NumVecs*sizeof(int) ) {
                    goto corrupt_file_error;
                }
                header->FLFinshSectionRead();
                delete header;
            }
        }
    }

    return;

corrupt_file_error:
    if (header != NULL) delete header;
    if (patlv != NULL) patlv->DisplayCorruptFileError();
    return;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return local pattern select identifier to global pattern select identifier lookup.
/// Note: local pattern select identifier is local to current pattern.
///       global pattern select identifier is its equivalent identifier in the test program scope.
/// Normally used to convert local identifier returned by GetVectorPatSelIdsBySlice() to equivalent global identifier.
/// Returns empty vector, for invalid source pattern or invalid pin.
std::vector<unsigned int> UTLSrcPatVarSupport::
GetLPSelIdToPSelIdLookup() const
{
    const PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        const IntArray& ltogids = patlv->m_PSelIdSupport.GetLocalToGlobalIdLookup();
        int num_ids = ltogids.LargestDefined() + 1;
        unsigned int* ltogids_array = (unsigned int*)ltogids.GetArray();
        return (std::vector<unsigned int>(ltogids_array, ltogids_array + num_ids));
    }
    return (std::vector<unsigned int>());
}

// ---------------------------------------------------------------------------

/// @par
/// This method return local domain pattern select identifier to global domain pattern select identifier lookup.
/// Note: local domain pattern select identifier is local to current pattern.
///       global domain pattern select identifier is its equivalent identifier in the test program scope.
/// Normally used to convert local identifier returned by GetVectorPatSelIdsByDomain() to equivalent global identifier.
/// Returns empty vector, for invalid source pattern or if pattern does not contain domain pattern select identifiers.
std::vector<unsigned int> UTLSrcPatVarSupport::
GetLDomainPSelIdToDomainPSelIdLookup() const
{
    const PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        const IntArray& ltogids = patlv->m_DomainPSelIdSupport.GetLocalToGlobalIdLookup();
        int num_ids = ltogids.LargestDefined() + 1;
        unsigned int* ltogids_array = (unsigned int*)ltogids.GetArray();
        return (std::vector<unsigned int>(ltogids_array, ltogids_array + num_ids));
    }
    return (std::vector<unsigned int>());
}

// ---------------------------------------------------------------------------

/// @par
/// This method is used to return set of DomainDirId for the source pattern.
/// Use UTLDomainDirIdSupport to get per slice DirIds for given DomainDirId.
/// Returns empty set, for invalid source pattern or if pattern does not contain DomainDirId.
void UTLSrcPatVarSupport::
GetDirIdsByDomain(std::set<unsigned int>& domainDirIdsSupport) const
{
#if !defined(STAND_ALONE)
    domainDirIdsSupport.clear();
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        patlv->GetDirIdsByDomain(domainDirIdsSupport);
    }
#endif
}

/// @par
/// This method is used to return the per vector local DomainDirId for given blockNum.
/// Use UTLDomainDirIdSupport to get per slice DirId for given DomainDirId.
/// The valid blockNum value is: 0 <= blockNum < GetNumBlocks()
/// Note: The returned vector identifier is local to the pattern. To use it for UTLDomainDirIdSupport,
///       first convert it from local to global domain direction identifier using GetLDomainDirIdToDomainDirIdLookup() lookup.
/// Returns empty vector, for invalid source pattern, blockNum or if pattern does not contain domain DomainDirId.
void UTLSrcPatVarSupport::
GetVectorDirIdsByDomain(int blockNum, std::vector<unsigned int>& domainDirIdsSupport) const
{
#if !defined(STAND_ALONE)
    bool completeLoad = true;

    domainDirIdsSupport.clear();
    EVf_Section* header = NULL;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if ((patlv != NULL) && (blockNum >= 0)) {
        bool block_dirty = IsBlockDirty(blockNum);
        if ((block_dirty == true) || (completeLoad == true)) {
            // Then we need to load
            if (block_dirty == true) {
                // load from work space
                WSVectorDataStorage* ws_ptr = GetWSPtr();
                if (ws_ptr == NULL) {
                    // Error: Error in pattern workspace. Pin is dirty but there is no workspace?
                    return;
                }
                ws_ptr->GetDomainDirIdArray(blockNum, domainDirIdsSupport);
            } // if (block_dirty == true)
            else {
                // load from file
                EVf_FlexVToc* VToc = NULL;
                EVf_FlexToc* WSToc = NULL;
                const EV_PatternType pattype;
                OpenFileToBlocks openFileToBlocks(patlv, VToc, WSToc, pattype, UTL_NormalBlk, 1);
                EVf_FlexFile *flex_file = openFileToBlocks.getFlexFile();
                if (VToc == NULL) {
                    goto corrupt_file_error;
                }

                int SectIndexes[EV_END_VECTOR_COMPONENTS];
                PatternLV::EVp_SetSectionIndexes (VToc, SectIndexes);
                int section_index = SectIndexes[EV_VECTOR_DOMAIN_DIRECTION_ID];
                if (section_index == -1) return;

                header = VToc->ReadSectionHeader(section_index, blockNum);
                if (header == NULL)
                    goto corrupt_file_error;

                int NumVecs = 0;
                int bytes_read = header->FLreadInt32(NumVecs);
                if (bytes_read != sizeof(int)) {
                    goto corrupt_file_error;
                }

                // make the buffer big enough for storing NumVecs records.
                domainDirIdsSupport.resize(NumVecs);
                unsigned int* domain_dir_id_array = domainDirIdsSupport.data();

                /* Read domain direction ids record from file */
                bytes_read = header->FLreadInt32Array((int*)domain_dir_id_array, NumVecs);
                if (bytes_read != NumVecs*sizeof(int)) {
                    goto corrupt_file_error;
                }
                header->FLFinshSectionRead();
                delete header;
            } // else part of if (block_dirty == true)
        } // f ((block_dirty == true) ...)
    } // if ((patlv != NULL)
    return;

corrupt_file_error:
    if (header != NULL) delete header;
    if (patlv) patlv->DisplayCorruptFileError();
    return;
#endif
}

/// @par
/// This method is used to return set of DirId for the given digital slice of the pattern.
/// Use UTLDirIdSupport object to get additional information for given DirId.
/// Returns empty set, for invalid source pattern, digital slice or if pattern does not contain DirId.
void UTLSrcPatVarSupport::
GetDirIdsBySlice(const UTLDigitalSlice& digSlice, std::set<unsigned int>& dirIdSupport) const
{
#if !defined(STAND_ALONE)
    dirIdSupport.clear();
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        patlv->GetDirIdsBySlice(digSlice, dirIdSupport);
    }
#endif
}

// ---------------------------------------------------------------------------

void UTLSrcPatVarSupport::
GetVectorDirIdsBySlice (const UTLDigitalSlice& digSlice, int blockNum, std::vector<unsigned int>& dirIdSupport) const
{
    dirIdSupport.clear();
    bool completeLoad = true;
    UTLSrcPatVarSupport* ptr = ((UTLSrcPatVarSupport*)this);
    int numVectorData = 0;
    EVf_Section* header = NULL;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv == NULL) return;

    if ((patlv != NULL) && (blockNum >= 0)) {
        bool block_dirty = IsDigitalSliceBlockDirty(digSlice, blockNum);
        if ((block_dirty == true) || (completeLoad == true)) {
            // Then we need to load
            if (block_dirty == true) {
                // load from work space
                WSVectorDataStorage* ws_ptr = GetWSPtr(digSlice.GetDataRatio());
                if (ws_ptr == NULL) {
                    // Error: Error in pattern workspace. Pin is dirty but there is no workspace?
                    return;
                }
                ws_ptr->GetDirIdArray(blockNum, dirIdSupport);
            }
            else {
                // load from file

                EVf_FlexVToc* VToc = NULL;
                EVf_FlexToc* WSToc = NULL;
                const EV_PatternType pattype;
                OpenFileToBlocks openFileToBlocks(patlv, VToc, WSToc, pattype, UTL_NormalBlk, digSlice.GetDataRatio());
                EVf_FlexFile *flex_file = openFileToBlocks.getFlexFile();
                if ( VToc == NULL ) {
                    goto corrupt_file_error;
                }

                int SectIndexes[EV_END_VECTOR_COMPONENTS];
                PatternLV::EVp_SetSectionIndexes (VToc, SectIndexes);
                int section_index = SectIndexes[EV_VECTOR_DIRECTION_ID];
                if (section_index == -1) return;

                header = VToc->ReadSectionHeader(section_index, blockNum);
                if ( header == NULL )
                    goto corrupt_file_error;

                int NumVecs = 0;
                int bytes_read = header->FLreadInt32(NumVecs);
                if ( bytes_read != sizeof(int) ) {
                    goto corrupt_file_error;
                }

                // make the buffer big enough for the worst case pattern, which is an X2
                // pattern where each vector expands to 4 vectors.
                dirIdSupport.resize(NumVecs);
                int* dirid_buffer = (int*)dirIdSupport.data();

                /* Read direction id record from file */
                bytes_read = header->FLreadInt32Array(dirid_buffer, NumVecs);
                if ( bytes_read != NumVecs*sizeof(int) ) {
                    goto corrupt_file_error;
                }
                header->FLFinshSectionRead();
                delete header;
            }
        }
    }

    return;

corrupt_file_error:
    if (header != NULL) delete header;
    if (patlv != NULL) patlv->DisplayCorruptFileError();
    return;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return local direction identifier to global direction identifier lookup.
/// Note: local direction idntifier is local to current pattern.
///       global direction identifier is its equivalent identifier in the test program scope.
/// Normally used to convert local identifier returned by GetVectorDirIdsBySlice() to equivalent global identifier.
/// Returns empty vector, for invalid source pattern.
std::vector<unsigned int> UTLSrcPatVarSupport::
GetLDirIdToDirIdLookup() const
{
    const PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        const IntArray& ltogids = patlv->m_DirIdSupport.GetLocalToGlobalIdLookup();
        int num_ids = ltogids.LargestDefined() + 1;
        unsigned int* ltogids_array = (unsigned int*)ltogids.GetArray();
        return (std::vector<unsigned int>(ltogids_array, ltogids_array + num_ids));
    }
    return (std::vector<unsigned int>());
}

/// @par
/// This method return local domain direction identifier to global domain direction identifier lookup.
/// Note: local domain direction idntifier is local to current pattern.
///       global domain direction identifier is its equivalent identifier in the test program scope.
/// Normally used to convert local identifier returned by GetVectorDirIdsByDomain() to equivalent global identifier.
/// Returns empty vector, for invalid source pattern or if pattern does not contain domain direction identifiers.
std::vector<unsigned int> UTLSrcPatVarSupport::
GetLDomainDirIdToDomainDirIdLookup() const
{
    const PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        const IntArray& ltogids = patlv->m_DomainDirIdSupport.GetLocalToGlobalIdLookup();
        int num_ids = ltogids.LargestDefined() + 1;
        unsigned int* ltogids_array = (unsigned int*)ltogids.GetArray();
        return (std::vector<unsigned int>(ltogids_array, ltogids_array + num_ids));
    }
    return (std::vector<unsigned int>());
}

// ---------------------------------------------------------------------------

/// @par
/// This method return local cell id to namespace cell id lookup for given pin.
/// Note: local cell id is local to current pattern.
///       namespace cell id is its equivalent id in the pattern namespace.
/// Returns empty vector, for invalid source pattern or invalid pin.
std::vector<int> UTLSrcPatVarSupport::
GetLCellIdToCellIdLookup(const int pin) const
{
#if !defined(STAND_ALONE)
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        const Int2dArray* ltogcellids = patlv->GetLtoGCellIds();
        if ((ltogcellids != NULL) && (ltogcellids->IsNull(pin) == false)) {
            const IntArray& lcellid_to_cellid = (*ltogcellids)[pin];
            int num_cellids = lcellid_to_cellid.LargestDefined() + 1;
            int *lcellid_to_cellid_array = lcellid_to_cellid.GetArray();
            std::vector<int> ltog(num_cellids, 0);
	    for (int i = 0; i < num_cellids; ++i) {
		ltog[i] = ((lcellid_to_cellid_array[i] & 0x7FFFFFFF));
            }
            return ltog;
        }
    }
#endif
    return (std::vector<int> ());
}


// ---------------------------------------------------------------------------

/// @par
/// This method return local cell id to global cell id lookup for given pin.
/// Note: local cell id is local to current pattern.
///       global cell id is its equivalent id in the test program scope.
/// Returns empty vector, for invalid source pattern or invalid pin.
std::vector<unsigned int> UTLSrcPatVarSupport::
GetLCellIdToGCellIdLookup(const int pgid) const
{
    // Ask Gary, whether input parameter needs to be pin (Pgid) or pin_index?
    // Note: At present coded as pin_index, since the legacy support use was that way
    std::vector<unsigned int> ltog;
#if !defined(STAND_ALONE)
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
	const Int2dArray* ltoc = patlv->GetLtoGCellIds();
	if ((ltoc != NULL) && (ltoc->IsNull(pgid) == false)) {
	    int num_cellids =(*ltoc)[pgid].LargestDefined() + 1;
	    EV_Cpgid cpgid = patlv->GetCpgid();
	    int* arr = (*ltoc)[pgid].GetArray();
	    ltog.resize(num_cellids);     // UDIG, HELP: What should the default value be for resize?
	    for (int i = 0; i < num_cellids; ++i) {
		int gcellid = 0;
		if ((arr[i] & 0x80000000) == 0) {
		    EVP_GCellType gcelltype;
		    EVP_GCellID gcell(arr[i], cpgid, gcelltype);
		    gcellid = gcell.GetID();
		}
		ltog[i] = gcellid;
            }
        }
    }
#endif
    return (ltog);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return local vector id to global vector id lookup.
/// Note: local vector id is local to current pattern.
///       vector id is its equivalent id in the test program scope.
/// Returns empty vector, for invalid source pattern.
std::vector<int> UTLSrcPatVarSupport::
GetLVectorIdToVectorIdLookup() const
{
#if !defined(STAND_ALONE)
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        const IntArray* ltog_vectorids = patlv->GetLtoGVectorIds();
        if (ltog_vectorids != NULL) {
            int num_vectorids = ltog_vectorids->LargestDefined() + 1;
            int *ltog_vectorids_array = ltog_vectorids->GetArray();
            return (std::vector<int> (ltog_vectorids_array, ltog_vectorids_array + num_vectorids));
        }
    }
#else
    std::vector<int> ltogvecid;
    EVP_IDLookupTable* vector_id_table = SAC_TestProg::GetVectorIdTable(0); 
    int size = vector_id_table->GetNumberOfIds();
    for (int lvecid =0; lvecid < size; lvecid++) {
	EVP_VectorID gvecid(lvecid, EVP_ID_VectorID);
	int vecidv = gvecid.GetID();
	ltogvecid.push_back(vecidv);
    }
    return ltogvecid;
#endif
 return (std::vector<int> ());
}


// ---------------------------------------------------------------------------

/// @par
/// This method return number of vectors (size) in the soruce pattern.
/// Returns -1, for invalid source pattern.
int UTLSrcPatVarSupport::
GetPatternSize(UTL_SrcBlkType blk_type) const
{
    if (blk_type == UTL_ScanBlk) {
	int num_blocks = GetNumBlocks(blk_type);
	if (num_blocks == 0) return 0;

	WSVectorDataStorage* ws_ptr = GetScanWSPtr();
	if (ws_ptr != NULL) {
	    const VectorOffsetArray* vector_offsets = ws_ptr->GetOffsetArray(); 
	    if (vector_offsets) {
		const VectorOffsetData *vblock  = (*vector_offsets)[num_blocks-1].dref();
		if (vblock != NULL)
		    return vblock->get_vo_offset() + vblock->get_vo_size();
	    }
	}
    }

    else if (blk_type == UTL_NormalBlk) {
	PatternLV* patlv = UTLSupportGetPatternLV(GetID());
	if (patlv != NULL) {
	    return (patlv->GetPatternSize());
	}
    }
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return number of blocks in the source pattern.
/// Returns 0, for invalid source pattern.
int UTLSrcPatVarSupport::
GetNumBlocks(UTL_SrcBlkType blk_type) const
{
    WSVectorDataStorage *ws_ptr = NULL;
    if (blk_type == UTL_ScanBlk) 
	ws_ptr = GetScanWSPtr();
    else
	ws_ptr = GetWSPtr();
    if (ws_ptr != NULL) {
        int num_blocks = ws_ptr->GetNumBlocks();
        const VectorOffsetArray* vector_offsets = ws_ptr->GetOffsetArray(); 
        // Note: Some of the blocks may be empty (happens when reallocating using step size)
        if (vector_offsets) {
            for (int i = num_blocks-1; i >= 0; --i) {
                const VectorOffsetData *vblock  = (*vector_offsets)[i].dref();
                if ((vblock != NULL) && (vblock->get_vo_size() != 0))
                    break; // out of the for loop, since found last non-zero size block
                else
                    num_blocks--;
            }
        }
        return (num_blocks);
    }
    return (0);
}

/// @par
/// This method returns number of blocks in the source pattern for given digital slice.
/// Returns 0, for invalid source pattern.  If blk_type == UTL_ScanBlk
/// the number of scan blocks will be returned otherwise the
/// number of Normal (parallel) vector blocks will be returned.
/// Note: Use this API for identifying number of blocks to use for the following APIs:
///       void GetVectorPatSelIdsBySlice(const UTLDigitalSlice&, int, std::vector<unsigned int>&);
///       void GetVectorDirIdsBySlice(const UTLDigitalSlice&, int, std::vector<unsigned int>&);
///       int GetVectorData(int, UTL_SrcBlkType, int, short int*, int, bool, bool, bool);
int UTLSrcPatVarSupport::
GetNumDigitalSliceBlocks(const UTLDigitalSlice& digSlice, UTL_SrcBlkType blk_type) const
{
    if (digSlice.GetDataRatio() <= 0) return 0;

    WSVectorDataStorage *ws_ptr = NULL;
    if (blk_type == UTL_ScanBlk) 
	ws_ptr = GetScanWSPtr();
    else
	ws_ptr = GetWSPtr(digSlice.GetDataRatio());
    if (ws_ptr != NULL) {
        int num_blocks = ws_ptr->GetNumBlocks();
        const VectorOffsetArray* vector_offsets = ws_ptr->GetOffsetArray(); 
        // Note: Some of the blocks may be empty (happens when reallocating using step size)
        if (vector_offsets) {
            for (int i = num_blocks-1; i >= 0; --i) {
                const VectorOffsetData *vblock  = (*vector_offsets)[i].dref();
                if ((vblock != NULL) && (vblock->get_vo_size() != 0))
                    break; // out of the for loop, since found last non-zero size block
                else
                    num_blocks--;
            }
        }
        return (num_blocks);
    }
    return (0);
}

// ---------------------------------------------------------------------------
// Source Pattern Variation support: Context support
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// This method return a UTLDigitalSliceIter representing the source pattern.
/// Note: For source pattern, it iterates on different data ratios.
UTLDigitalSliceIter UTLSrcPatVarSupport::
GetDigitalSliceIter() const
{
    return (UTLDigitalSliceIter(*this));
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the domain identifier for the source pattern.
/// Return value = 0, for valid non multi-time-domain source pattern.
/// Return value > 0, for valid multi-time-domain source pattern.
/// Return value = -1, for invalid source pattern.
int UTLSrcPatVarSupport::
GetDomainId() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL)
        return (patlv->GetSegmentId());
    return (-1);
}

#if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method return the domain name for the source pattern.
/// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid source pattern.
UTL::StringS UTLSrcPatVarSupport::
GetDomainName() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        int domain_Id = patlv->GetSegmentId();
        if (domain_Id > 0) {
            EVP_DomainId domainId(domain_Id);
	    return UTL::StringS(domainId.GetDomainName());
        }
    }
    return (UTL::StringS());
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the domain group name for the source pattern.
/// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid source pattern.
UTL::StringS UTLSrcPatVarSupport::
GetDomainGroupName() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    // UDIG, PENDING, HELP: Need implementation
//     if (patlv != NULL)
//         return (UTL::StringS(patlv->GetDomainGroupName());
    return (UTL::StringS());
}

#endif // !defined(STAND_ALONE)
 
// ---------------------------------------------------------------------------

/// @par
/// This method return period ratio for the source pattern.
/// Return value = 1, for valid non multi-time-domain source pattern.
/// Return value >= 1, for valid multi-time-domain source pattern.
/// Return value = -1, for invalid domainIdx or invalid source pattern.
int UTLSrcPatVarSupport::
GetPeriodRatio() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EVO_TIPattern* tipat = patlv->GetParentObj();
        if (tipat != NULL) {
            int domain_id = patlv->GetSegmentId();
            int domainIdx = tipat->GetSegmentIndex(domain_id);
            bool has_multi_domain = (tipat->GetNumSegments() > 1);
            if (!has_multi_domain) {
                return (1);
            }
            else {
                return (tipat->GetPeriodRatio(domainIdx));
            }
        }
    }
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return domain ratio for the source pattern.
/// Return value = 1, for valid non multi-time-domain source pattern.
/// Return value >= 1, for valid multi-time-domain source pattern.
/// Return value = -1, for invalid domainIdx or invalid source pattern.
int UTLSrcPatVarSupport::
GetDomainRatio() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EVO_TIPattern* tipat = patlv->GetParentObj();
        if (tipat != NULL) {
            int domain_id = patlv->GetSegmentId();
            int domainIdx = tipat->GetSegmentIndex(domain_id);
            bool has_multi_domain = (tipat->GetNumSegments() > 1);
            if (!has_multi_domain) {
                return (1);
            }
            else {
                return (tipat->GetDomainRatio(domainIdx));
            }
        }
    }
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the number of data ratio variation within the source pattern.
/// Return value >= 1, for valid non multi-time-domain source pattern.
/// Return value >= 1, for valid multi-time-domain source pattern.
/// Return value = -1, for invalid domainIdx or invalid source pattern.
int UTLSrcPatVarSupport::
GetNumDataRatio() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EVO_TIPattern* tipat = patlv->GetParentObj();
        if (tipat != NULL) {
            int domain_id = patlv->GetSegmentId();
            int domainIdx = tipat->GetSegmentIndex(domain_id);
            const UTLPatternNamespaceSupport name_space =  GetPatternNameSpace();
            if (name_space.Valid()) {
                return (name_space.GetNumDataRatio(domainIdx));
            }
        }
    }
    return (-1);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the data ratio of the dataRatioIdx ratio within the source pattern.
/// The valid dataRatioIdx value is: 0 <= dataRatioIdx < GetNumDataRatio()
/// Return value >= 1, for valid non multi-time-domain source pattern.
/// Return value >= 1, for valid multi-time-domain source pattern. 
/// Return value = -1, for invalid domainIdx or invalid dataRatioIdx or invalid source pattern.
int UTLSrcPatVarSupport::
GetDataRatio(int dataRatioIdx) const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EVO_TIPattern* tipat = patlv->GetParentObj();
        if (tipat != NULL) {
            int domain_id = patlv->GetSegmentId();
            int domainIdx = tipat->GetSegmentIndex(domain_id);
            const UTLPatternNamespaceSupport name_space =  GetPatternNameSpace();
            if (name_space.Valid()) {
                return (name_space.GetDataRatio(domainIdx, dataRatioIdx));
            }
        }
    }
    return (-1);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

/// @par
/// This method return the source file and line number from the source pattern vector number.
/// Return value = true, on success
/// Return value = false, for invalid pattern source object or invalid sourceVec.
bool UTLSrcPatVarSupport::
GetFileAndLine(unsigned int sourceVec, std::string &FileName, int &LineNum) const
{
    bool status = false;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        if (patlv->GetEVOLineNumber(sourceVec, LineNum, 0)) {
            status = true;
            EVO_TIPattern* ti_pat = patlv->GetParentObj();
            if (ti_pat != NULL)
                FileName = ti_pat -> GetFileName();
        }
    }
    return (status);
}



#if !defined(STAND_ALONE)
/// @par
/// This method return the source file and line number from the source pattern vector number.
/// Return value = true, on success
/// Return value = false, for invalid pattern source object or invalid sourceVec.

/*
bool UTLSrcPatVarSupport::
GetFileAndLine(unsigned int sourceVec, UTL::StringS &FileName, int &LineNum) const
{
    bool status = false;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        if (patlv->GetEVOLineNumber(sourceVec, LineNum, 0)) {
            status = true;
            EVO_TIPattern* ti_pat = patlv->GetParentObj();
            if (ti_pat != NULL)
                FileName = ti_pat -> GetFileName();
        }
    }
    return (status);
}
*/

// ---------------------------------------------------------------------------
// Source Pattern Variation support: Pin services
// ---------------------------------------------------------------------------

/// @par
/// This method returns the number of PinLists of the specified PinListType.
/// Return 0, if there are no PinList of given PinListType.
/// Return 0, for invalid source pattern
int UTLSrcPatVarSupport::
GetNumPinLists(const PinListType& type) const
{
    int numSSPins = 0;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
	EV_PatternType patType = patlv->GetPatternType();
	if (type == UTL_PAT_SRC_USEQ_PIN_TYPE && patType.GetPatternContent() == UTL_USEQ_PAT ||
	    type == UTL_PAT_SRC_SUBSET_PIN_TYPE && patType.GetPatternContent() != UTL_USEQ_PAT) {
	    EVP_PinSupportData* PinSupportDataSubObj = patlv->GetPinSupportData();
	    if (PinSupportDataSubObj != NULL) {
		numSSPins = PinSupportDataSubObj->GetNumSubsetPins();
	    }
	}
    }
    return numSSPins;
}

/// @par
/// This method returns the PinList name for the given PinListType and index.
/// The valid index value is: 0 <= index < GetNumPinLists(type)
/// Return UTL_VOID, for invalid type, index or invalid source pattern.
UTL::StringS UTLSrcPatVarSupport::
GetPinListName(const PinListType& type, int index) const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
	EV_PatternType patType = patlv->GetPatternType();
	if (type == UTL_PAT_SRC_USEQ_PIN_TYPE && patType.GetPatternContent() == UTL_USEQ_PAT ||
	    type == UTL_PAT_SRC_SUBSET_PIN_TYPE && patType.GetPatternContent() != UTL_USEQ_PAT) {
	    EVP_PinSupportData* PinSupportDataSubObj = patlv->GetPinSupportData();
	    if (PinSupportDataSubObj != NULL) {
		const char* name = PinSupportDataSubObj->GetSubsetPinName(index);
		if (name != NULL)
		    return name;
	    }
	}
    }
    return (UTL_VOID);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return all the Pins of the source pattern (includes all their data ratios).
/// Return value is valid pins, for valid source pattern.
/// Return value is invalid/empty pins, for invalid source pattern.
/// Note: Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
const UTL::PinML UTLSrcPatVarSupport::
GetPins() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EV_Pgid lv_pins = patlv->GetLVPins();
        return (UTL_GetPinMLFromPgid(lv_pins));
    }
    return (UTL_VOID);
}

/// @par
/// This method return all the Pins of the source pattern for the given PinListType and index (includes all their data ratios).
/// The valid index value is: 0 <= index < GetNumPinLists(type)
/// Return value is invalid/empty pins, for invalid source pattern.
/// Note: Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement. 
const UTL::PinML UTLSrcPatVarSupport::
GetPinListPins(const PinListType& type, int index) const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EV_PatternType patType = patlv->GetPatternType();
        if (type == UTL_PAT_SRC_USEQ_PIN_TYPE && patType.GetPatternContent() == UTL_USEQ_PAT ||
            type == UTL_PAT_SRC_SUBSET_PIN_TYPE && patType.GetPatternContent() != UTL_USEQ_PAT) {

            EVP_PinSupportData* PinSupportDataSubObj = patlv->GetPinSupportData();
            if (PinSupportDataSubObj != NULL) {
                EV_HeaderId subsetSHId = PinSupportDataSubObj->GetSubsetPinSignalHeaderId(index);
                EVO_SignalHeader *subsetPinsSH = subsetSHId.GetHeader();
                if (subsetPinsSH != NULL) {
                    EV_Pgid subsetPins_pgid = subsetPinsSH->GetSignalPins();
                    return (UTL_GetPinMLFromPgid(subsetPins_pgid));
                }
            }
        }
    }
    return (UTL_VOID);
}

#endif // !defined(STAND_ALONE)

std::vector<int> UTLSrcPatVarSupport::
GetPinList() const
{
    vector<int> pin_list;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EV_Pgid lv_pins = patlv->GetLVPins();
	int num_pins = 0;
	int* pin_listi = lv_pins.GetPinList(num_pins);
	pin_list.assign(pin_listi, pin_listi+num_pins);
    }
    return(pin_list);
}


/// @par
/// This method a vector of pgid values for all the pins in source pattern
/// Return value is valid pins, for valid source pattern.
/// Return value is invalid/empty pins, for invalid source pattern.
std::vector<int> UTLSrcPatVarSupport::
GetScanPinList() const
{
    std::vector<int> scanPins;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EV_Pgid scan_pins =  patlv->GetScanPinList();
	int num_pins = 0;
	int* pin_list = scan_pins.GetPinList(num_pins);
	scanPins.assign(pin_list, pin_list+num_pins);
    }
    return scanPins;
}


/// This method returns a vector of pgid values for all the pins that are dirty in source patternlv
std::vector<int> UTLSrcPatVarSupport::GetDirtyPins() const
{
    std::vector<int> dirtyPins;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        std::vector<int> pinList = GetPinList();
        for (std::vector<int>::iterator pinIter = pinList.begin(); pinIter != pinList.end(); pinIter++) {
            int pin = *pinIter;
            if (patlv->PinDirty(pin))
                dirtyPins.push_back(pin);
        }
    }
    return dirtyPins;
}

// Clear the dirty pin list in the source patternlv after the data has been loaded.
void UTLSrcPatVarSupport::ClearDirtyPns()
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        std::vector<int> pinList = GetPinList();
        for (std::vector<int>::iterator pinIter = pinList.begin(); pinIter != pinList.end(); pinIter++) {
            int pin = *pinIter;
            patlv->SetPinDirtyBit(pin, false);
        }
    }
}

// ---------------------------------------------------------------------------

/// @par
/// This method return number of pins for the for the given digital slice which have given digTypeId (determination is based on PinUsage information from the Pattern).
/// The return vector validPins contains pin identifiers of the valid digital type pins of the given digital slice context.
/// Note: Use UTLPatternSupport::GetDigitalTypeId() to convert digital type name to digital type identifier.
/// Returns 0, if there are no pins of digital type for the digital slice.
int UTLSrcPatVarSupport::
GetValidDigitalTypePins(const UTLDigitalSlice& digSlice, int digTypeId, std::vector<int> &validPins) const
{

    int num_slice_pins = 0;
    PatternLV* sourcelv = UTLSupportGetPatternLV(GetID());
    if (sourcelv != NULL) {
        EVO_TIPattern* tipat = sourcelv->GetParentObj();
        if (tipat != NULL) {
	    EVP_PinSupportData* pin_usage_support_obj = sourcelv->GetPinSupportData();
	    if (pin_usage_support_obj != NULL) {
		vector<int> pat_pins;
		int* pin_usage = NULL;
		int max_pin_usage_pin = -1;
		pin_usage =  pin_usage_support_obj->GetPerPinDigitalTypeUsage(max_pin_usage_pin);
		if (max_pin_usage_pin > 0 && pin_usage != NULL) {
		    validPins = tipat->GetPinUsageSlicePins(digSlice, digTypeId, pin_usage, max_pin_usage_pin);
		    num_slice_pins = validPins.size();
		}
	    }
	}
    }

    return num_slice_pins;
}

// ---------------------------------------------------------------------------
// Source Pattern Variation support: User reference definition services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// This method return number of user reference defined in the source pattern for the given refType.
/// Returns 0, if there are no references of refType in source pattern.
int UTLSrcPatVarSupport::
GetNumPinReferences(const UTL_ReferenceType refType) const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        UTL_ReferenceType expectDspRefType = refType;
        int numDsps = patlv->GetNumPinReferences(), numExpectTypeDspIndex = 0;
        for (int dsp_index = 0; dsp_index < numDsps; ++dsp_index) {
            UTL_ReferenceType dspRefType = patlv->GetPinReferenceType(dsp_index);
            if (dspRefType == expectDspRefType || refType == UTL_PAT_REF_ANY) {
                ++numExpectTypeDspIndex;
            }
        }
        return (numExpectTypeDspIndex);
    }
    return (0);
}

/// @par
/// This method return DSPRefId  of the identified reference.
/// The valid refIndex value is: 0 <= refIndex < GetNumReference(refType)
/// Returns -1 if source pattern or refIndex is invalid.
int  UTLSrcPatVarSupport::
GetPinReferenceId(const UTL_ReferenceType refType, int refIndex) const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if ((patlv != NULL) && (refIndex >= 0)) {
        UTL_ReferenceType  expectDspRefType = refType;
        int numDsps = patlv->GetNumPinReferences(), numExpectTypeDspIndex = 0;
        for (int dsp_index = 0; dsp_index < numDsps; ++dsp_index) {
            UTL_ReferenceType dspRefType = patlv->GetPinReferenceType(dsp_index);
            if (dspRefType == expectDspRefType || refType == UTL_PAT_REF_ANY) {
                if (refIndex == numExpectTypeDspIndex)
                    return (patlv->GetPinReferenceId(dsp_index));
                ++numExpectTypeDspIndex;
            }
        }
    }
    return (-1);
}


#if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method return name of the identified reference.
/// The valid refIndex value is: 0 <= refIndex < GetNumReference(refType)
/// Returns UTL_VOID, if source pattern or refIndex is invalid.
const UTL::StringS UTLSrcPatVarSupport::
GetPinReferenceName(const UTL_ReferenceType refType, int refIndex) const
{
    // UDIG, PENDING, HELP: Need implementation
    // Ask Gary, Where to get this information (DspSupportData)?
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if ((patlv != NULL) && (refIndex >= 0)) {
        UTL_ReferenceType expectDspRefType = refType;
        int numDsps = patlv->GetNumPinReferences(), numExpectTypeDspIndex = 0;
        for (int dsp_index = 0; dsp_index < numDsps; ++dsp_index) {
            UTL_ReferenceType dspRefType = patlv->GetPinReferenceType(dsp_index);
            if (dspRefType == expectDspRefType || refType == UTL_PAT_REF_ANY) {
                if (refIndex == numExpectTypeDspIndex)
                    return (UTL::StringS(patlv->GetPinReferenceName(dsp_index)));
                ++numExpectTypeDspIndex;
            }
        }
    }
    return (UTL::StringS());
}

// ---------------------------------------------------------------------------

/// @par
/// This method return pins associated with the identified reference.
/// The valid refIndex value is: 0 <= refIndex < GetNumReference(refType)
/// Returns invalid pins, if source pattern or refIndex is invalid.
const UTL::PinML UTLSrcPatVarSupport::
GetPinReferencePins(const UTL_ReferenceType refType, int refIndex) const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if ((patlv != NULL) && (refIndex >= 0)) {
        UTL_ReferenceType expectDspRefType = refType;
        int numDsps = patlv->GetNumPinReferences(), numExpectTypeDspIndex = 0;
        for (int dsp_index = 0; dsp_index < numDsps; ++dsp_index) {
            UTL_ReferenceType dspRefType = patlv->GetPinReferenceType(dsp_index);
            if (dspRefType == expectDspRefType || refType == UTL_PAT_REF_ANY) {
                if (refIndex == numExpectTypeDspIndex) {
                    int dspRefPgid = patlv->GetPinReferencePgid(dsp_index);
                    return (UTL_GetPinMLFromPgid(dspRefPgid));
                }
                ++numExpectTypeDspIndex;
            }
        }
    }
    return (UTL_VOID);
}

/// @par
/// This method returns a pgid which contains all the DspSend pins for the Source PaternLV ojbect.
int UTLSrcPatVarSupport::
GetDspSendPins() const
{
    EV_Pgid dspPins;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv)
	dspPins = patlv->GetDspSendPins();
    return (int)dspPins;
 }



#endif

std::string UTLSrcPatVarSupport::
GetPinReferenceNameString(const UTL_ReferenceType refType, int refIndex) const
{
    // UDIG, PENDING, HELP: Need implementation
    // Ask Gary, Where to get this information (DspSupportData)?
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if ((patlv != NULL) && (refIndex >= 0)) {
        UTL_ReferenceType expectDspRefType = refType;
        int numDsps = patlv->GetNumPinReferences(), numExpectTypeDspIndex = 0;
        for (int dsp_index = 0; dsp_index < numDsps; ++dsp_index) {
            UTL_ReferenceType dspRefType = patlv->GetPinReferenceType(dsp_index);
            if (dspRefType == expectDspRefType) {
                if (refIndex == numExpectTypeDspIndex)
                    return std::string(patlv->GetPinReferenceName(dsp_index));
                ++numExpectTypeDspIndex;
            }
        }
    }
    return std::string();
}


const std::vector<int> UTLSrcPatVarSupport::
GetPinReferencePinList(const UTL_ReferenceType refType, int refIndex) const
{
    vector<int> pin_list;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if ((patlv != NULL) && (refIndex >= 0)) {
        UTL_ReferenceType expectDspRefType = refType;
        int numDsps = patlv->GetNumPinReferences(), numExpectTypeDspIndex = 0;
        for (int dsp_index = 0; dsp_index < numDsps; ++dsp_index) {
            UTL_ReferenceType dspRefType = patlv->GetPinReferenceType(dsp_index);
            if (dspRefType == expectDspRefType || refType == UTL_PAT_REF_ANY) {
                if (refIndex == numExpectTypeDspIndex) {
                    EV_Pgid dspRefPgid = patlv->GetPinReferencePgid(dsp_index);
		    int num_pins = 0;
		    int* pin_listi = dspRefPgid.GetPinList(num_pins);
		    pin_list.assign(pin_listi, pin_listi+num_pins);
		    return pin_list;
                }
                ++numExpectTypeDspIndex;
            }
        }
    }
    return pin_list;
}

/// @par
/// This method return PinRefenceType for the specified PinReferenceId
UTL_ReferenceType UTLSrcPatVarSupport::
GetPinReferenceType(int RefId)
{
  PatternLV* patlv = UTLSupportGetPatternLV(GetID());
  UTL_ReferenceType refType = UTL_PAT_REF_Invalid;
  if (patlv != NULL) {
      PinReferenceId pinrefid(RefId);
      refType = (UTL_ReferenceType)patlv->GetPinReferenceType(pinrefid);
  }
  return refType;
}

/// @par
/// This method returns the map of SyncRefUsages.
/// The map is indexed by the SyncRefId and contains a vector of pairs.
/// The first pair value is the pattern vector offset with TRIG or RESYNC micro instruction.
/// The second pair value is the the corresponding micro-instruction identifier.
/// Note: Use GetMicroInstrData(microInstId) to get more details given the micro-instruction identifier. 
void UTLSrcPatVarSupport::
GetSyncRefUsages (std::map<int, std::vector<std::pair<int,int> > > &sync_ref_usages) const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL)
        patlv->GetSyncRefUsages(sync_ref_usages);
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the vector data for given blockNum and pin.
/// The valid blockNum value is: 0 <= blockNum < GetNumBlocks()
/// The valid pin (Pin Identifier) is one of the pin obtained by GetPins().
/// Caller is responsible for providing large enought buffer to store the vector data information.
/// The buffer_size identifies the size of buffer passed in.
/// Note: For the uncompressed data the size is in terms of short int and for compressed data the size is in terms of bytes.
/// The compressData flag identifies whether the vector data should be returned in LTXC proprietary zip format or uncompressed.
/// The completeLoad flag identifies whether the vector data should be returned only when block/pin is dirty (completeLoad is false) or should be returned unconditionally (completeLoad is true).
/// Returns the number of vector data (short int) returned in the buffer for the uncompressed data.
/// Returns the number of vector data (bytes)     returned in the buffer for the   compressed data.
/// Returns -1 (as error), if either the blockNum or pin or source pattern is invalid or buffer is not large enought for return data.
int UTLSrcPatVarSupport::
GetVectorData(int blockNum, UTL_SrcBlkType block_type, int pin, short int* buffer, int bufferSize, bool compressData, bool completeLoad, bool force_seek) const
{
    int numVectorData = 0;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if ((patlv != NULL) && (blockNum >= 0) && (pin >= 0)) {
	EV_Pgid lvpins = patlv->GetLVPins();
	if (lvpins.ElementOf(pin) == false) {
	    EV_String errorStr;
	    const char* pattern_name = patlv->GetName();
	    EV_Pgid target_pin(pin);
	    const char* pinname = target_pin.GetName();
	    errorStr.sprintf ("GetVectorData failed, the supppiled pin (pin = %, (%s) is not a valid pin for Pattern '%s'.", pin, EV_NS(pinname), EV_NS(pattern_name));
	    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
	    return -1;
	}

	    EVP_PatternGroup* pg_ptr = patlv->GetPGDomainPinsPtr();
	    if (pg_ptr == NULL) return -1;
	    int pin_data_ratio = pg_ptr->GetPinDataRatio(pin);
	UTLDigitalSlice slice(0, pin_data_ratio);

        bool block_dirty = IsDigitalSliceBlockDirty(slice, blockNum, block_type);
        if ((block_dirty == true) || (completeLoad == true)) {
            // Then we need to load
            if (block_dirty == true) {
                // load from work space

		WSVectorDataStorage *ws_ptr = NULL;
		if (block_type == UTL_ScanBlk) 
		    ws_ptr = GetScanWSPtr();
		else
		    ws_ptr = patlv->GetDataRatioWSPtr(pin_data_ratio);
		if (ws_ptr == NULL) {
		    // Error: Error in pattern workspace. Pin is dirty but there is no workspace?
		    return (-1);
		}
                int offset = -1, size = -1;
                int16* pinData = ws_ptr->GetPinVectorBlock(blockNum, pin, offset, size);
		if (pinData == NULL)
		    return (-1);

                if (compressData == true) {
		    int uncompressed_size = size;
		    if (block_type == UTL_ScanBlk)
			uncompressed_size = (size -1)/4 +1;
                    static ltxzip ltx_zip;
                    int compressed_size = 0;
                    ltx_byte *compressed_data = NULL;
		    int buffer_byte_size = bufferSize*2; // bufferSize is in terms on int6s

                    // compress the data
                    ltx_zip.make_packet (uncompressed_size, (ltx_char *)pinData, compressed_size, compressed_data);
                    if (compressed_size > buffer_byte_size) {
                        // Error: Input buffer not large enougth to return the pin vector data
                        return (-1);
                    }
                    numVectorData = compressed_size;
                    memcpy((void*)buffer, (void*)compressed_data, compressed_size);
                }
                else {
		    numVectorData = size;
		    // scan workspace size is the number of scan elements, the check below is to make
		    // sure the buffer is big enough for the data. The buffer size is scan_elements / 4
		    if (block_type == UTL_ScanBlk) 
			numVectorData = (size-1)/4 + 1;

                    if (numVectorData > bufferSize) {
                        // Error: Input buffer not large enougth to return the pin vector data
                        return (-1);
                    }
                    memcpy((void*)buffer, (int*)pinData, numVectorData*sizeof(short int));
                }
            }
            else {
                // load from file
                EVf_FlexVToc* VToc = NULL;
                EVf_FlexToc* WSToc = NULL;
		const EV_PatternType pattype;
				OpenFileToBlocks openFileToBlocks(patlv, VToc, WSToc, pattype, block_type, pin_data_ratio);
				EVf_FlexFile *flex_file = openFileToBlocks.getFlexFile();
                if (VToc == NULL) {
                    return (-1);
                }
                EVf_FlexToc* pin_toc = VToc->RetrieveSubToc(blockNum, TRUE);
                if (pin_toc == NULL) {
                    // abort the pattern load the epf file is corrupt.
                    patlv->DisplayCorruptFileError();
                    return (-1);
                }
                // epf files have one pin per section
                // Read the pin block data, a pin block contains up to WS_LEVELS_PINS_PER_BLOCK pins of data each
                // of which have NumVecs vectors of data.
                // Convert the pin pgid to pin_index for file access

		EV_Pgid pins;
		if (block_type == UTL_ScanBlk) 
		    pins = patlv->GetScanPinList();
		else
		    pins = patlv->GetLVPins();

                int pinCount = -1, pin_index = -1;
                int *pgidList = pins.GetPinList(pinCount);
                for (int pi = 0; pi < pinCount; ++pi) {
		    int pi_pin = pgidList[pi];
		    int pi_pin_data_ratio = pg_ptr->GetPinDataRatio(pi_pin);
		    if (pin_data_ratio == pi_pin_data_ratio) pin_index++;
                    if (pgidList[pi] == pin) {
                        break; // out of for (int pi = 0; ...) loop
                    }
                }
		if (pin_index == -1) return -1;
                EVf_Section* header = pin_toc->ReadPinDataHeader(pin_index, EVf_ltxzipCompressed, force_seek);
                if (header == NULL) {
                    // abort the pattern load the epf file is corrupt.
                    patlv->DisplayCorruptFileError();
                    return (-1);
                }
                if (compressData == true) {
                    int vector_data_size = 0;  // number of bytes of compressed data
                    header->FLReadNInt32(vector_data_size);

                    if (vector_data_size > (bufferSize * sizeof(int16))) {
                        // Error: Input buffer not large enougth to return the pin vector data
                        return (-1);
                    }
                    // read compressed data from the .epf file into DataBuffer
                    int bytes_read = header->FLReadNInt8Array((int8*)buffer, vector_data_size);
                    if (bytes_read != vector_data_size) {
                        // abort the pattern load the epf file is corrupt.
                        patlv->DisplayCorruptFileError();
			delete header;
                        return (-1);
                    }
                    numVectorData = bytes_read;
                }
                else {
                    int vector_data_size = header->GetValue2();   // size of vector data for a pin (number of 16 bit elements)
                    if (vector_data_size > bufferSize) {
                        // Error: Input buffer not large enougth to return the pin vector data
                        return (-1);
                    }
                    // read pin section vector data (16 bit local cell ID per vector)
                    int bytes_read = header->FLreadInt16Array_Native(buffer, vector_data_size);
                    if (bytes_read != (vector_data_size * sizeof(int16))) {
                        // abort the pattern load the epf file is corrupt.
                        patlv->DisplayCorruptFileError();
			delete header;
                        return (-1);
                    }
                    numVectorData = vector_data_size;
                }
                header->FLFinshSectionRead();
                delete header;
            }
        }
    }
    return (numVectorData);
}


// ---------------------------------------------------------------------------

/// @par
/// This method returns the vector of micro-instruction identifier (one per vector) for given block of source pattern.
/// The valid blockNum value is: 0 <= blockNum < GetNumBlocks()
/// Returns empty vector, if either the blockNum or source pattern is invalid.
/// Note: Use GetMicroInstrData(microInstId) to get more details given the micro-instruction identifier.
std::vector<int> UTLSrcPatVarSupport::
GetMicroInstrIds(int blockNum, bool completeLoad) const
{

    UTLSrcPatVarSupport* ptr = ((UTLSrcPatVarSupport*)this);
    int numVectorData = 0;
    std::vector<int> micro_instids;
    EVf_Section* header = NULL;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv == NULL) return micro_instids;

    if ((patlv != NULL) && (blockNum >= 0)) {
        bool block_dirty = IsBlockDirty(blockNum);
        if ((block_dirty == true) || (completeLoad == true)) {
            // Then we need to load
            if (block_dirty == true) {
                // load from work space
                WSVectorDataStorage* ws_ptr = GetWSPtr();
                if (ws_ptr == NULL) {
                    // Error: Error in pattern workspace. Pin is dirty but there is no workspace?
                    return micro_instids;
                }
                int offset = -1, size = -1;
                int* microids = ws_ptr->GetMicroInstBlockData(blockNum, offset, size);
		micro_instids.assign(microids, microids+size);
            }
            else {
                // load from file
		
                EVf_FlexVToc* VToc = NULL;
                EVf_FlexToc* WSToc = NULL;
		const EV_PatternType pattype;
				OpenFileToBlocks openFileToBlocks(patlv, VToc, WSToc, pattype);
				EVf_FlexFile *flex_file = openFileToBlocks.getFlexFile();
                if (VToc == NULL) {
		    goto corrupt_file_error;
                }

		int SectIndexes[EV_END_VECTOR_COMPONENTS];
		PatternLV::EVp_SetSectionIndexes (VToc, SectIndexes);
                int section_index = SectIndexes[EV_VECTOR_MICROINST];
                if (section_index == -1) return micro_instids;

		header = VToc->ReadSectionHeader(section_index, blockNum);
		if (header == NULL) goto corrupt_file_error;

		int NumVecs = 0;
		int bytes_read = header->FLreadInt32(NumVecs);
		if (bytes_read != sizeof(int)) {
		    goto corrupt_file_error;
		}
		    
		// make the buffer big enough for the worst case pattern, which is an X2
		// pattern where each vector expands to 4 vectors.
		micro_instids.resize(NumVecs, 0);
		int* micro_buffer = &micro_instids[0];
		
		/* Read uinst record from file */
		bytes_read = header->FLreadInt32Array(micro_buffer, NumVecs);
		if (bytes_read != NumVecs*sizeof(int)) {
		    goto corrupt_file_error;
		}
                header->FLFinshSectionRead();
                delete header;
            }
        }
    }

    return micro_instids;

 corrupt_file_error:
    delete header;
    patlv->DisplayCorruptFileError();
    return micro_instids;
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns vector of vector identifier (one per vector) for given block of source pattern.
/// The valid blockNum value is: 0 <= blockNum < GetNumBlocks()
/// Returns empty vector, if either the blockNum or source pattern is invalid.
/// Note: The returned vector identifier is local to the pattern. To use it for UTLVectorIdSupport,
///       first convert it from local to global vector id using GetLVectorIdToVectorIdLookup() lookup.
/// Note: Use UTLVectorIdSupport for getting more information given the global vector identifier.
std::vector<int> UTLSrcPatVarSupport::
GetVectorIds(int blockNum, bool completeLoad) const
{


    UTLSrcPatVarSupport* ptr = ((UTLSrcPatVarSupport*)this);
    int numVectorData = 0;
    std::vector<int> vectorids;
    EVf_Section* header = NULL;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv == NULL) return vectorids;

    if ((patlv != NULL) && (blockNum >= 0)) {
        bool block_dirty = IsBlockDirty(blockNum);
        if ((block_dirty == true) || (completeLoad == true)) {
            // Then we need to load
            if (block_dirty == true) {
                // load from work space
                WSVectorDataStorage* ws_ptr = GetWSPtr();
                if (ws_ptr == NULL) {
                    // Error: Error in pattern workspace. Pin is dirty but there is no workspace?
                    return vectorids;
                }
                int offset = -1, size = -1;
                int* vecids = ws_ptr->GetIdNumberBlockData(blockNum, offset, size);
		vectorids.assign(vecids, vecids+size);
            }
            else {
                // load from file
		
                EVf_FlexVToc* VToc = NULL;
                EVf_FlexToc* WSToc = NULL;
		const EV_PatternType pattype;
		OpenFileToBlocks openFileToBlocks(patlv, VToc, WSToc, pattype);
		EVf_FlexFile *flex_file = openFileToBlocks.getFlexFile();
                if (VToc == NULL) {
		    goto corrupt_file_error;
                }

		int SectIndexes[EV_END_VECTOR_COMPONENTS];
		PatternLV::EVp_SetSectionIndexes (VToc, SectIndexes);
                int section_index = SectIndexes[EV_VECTOR_WIDNUM];
                if (section_index == -1) return vectorids;

		header = VToc->ReadSectionHeader(section_index, blockNum);
		if (header == NULL) goto corrupt_file_error;

		int NumVecs = 0;
		int bytes_read = header->FLreadInt32(NumVecs);
		if (bytes_read != sizeof(int)) {
		    goto corrupt_file_error;
		}
		    
		// make the buffer big enough for the worst case pattern, which is an X2
		// pattern where each vector expands to 4 vectors.
		vectorids.resize(NumVecs);
		int* vecid_buffer = &vectorids[0];
		
		/* Read uinst record from file */
		bytes_read = header->FLreadInt32Array(vecid_buffer, NumVecs);
		if (bytes_read != NumVecs*sizeof(int)) {
		    goto corrupt_file_error;
		}
                header->FLFinshSectionRead();
                delete header;
            }
        }
    }

    return vectorids;

 corrupt_file_error:
    delete header;
    patlv->DisplayCorruptFileError();
    return vectorids;
}



// ---------------------------------------------------------------------------

/// @par
/// This method returns detail micro-instruction information given the micro-instruction identifier.
/// Note: Use GetMicroInstrIds(blockNum) for getting list of micro-instruction identifier per vector.
UTLPatternMicroInstrData UTLSrcPatVarSupport::
GetMicroInstrData(const int microInstId) const
{
    micro_instr_id microid;
    microid.data = microInstId;
    UTLPatternMicroInstrData micro_data;

    if (microid.id.inst_id == MICRO_ID_RPT || microid.id.inst_id == MICRO_ID_RPT_MATCH || microid.id.inst_id == MICRO_ID_RPT_DPM) {
	micro_data.instr = UTL_GENERIC_REPEAT;
	micro_data.value = microid.id.repeat_count;
	if (microid.id.inst_id == MICRO_ID_RPT_MATCH)
	    micro_data.matchPipeline = true;
	if (microid.id.inst_id == MICRO_ID_RPT_DPM)
	    micro_data.sendPipeline = true;
    }
    else if (microid.id.inst_id != MICRO_ID_NOP) {
	EVP_MicroInstTable* micro_table = EVP_MicroInstDataManager::Instance()->GetMicroInstTable(GetID());
	if (micro_table == NULL) return micro_data;

	// check to see if the microid already exists in the micro inst table
	const UTLPatternMicroInstrData* microdata = micro_table->GetMicroInstData(microid.id.inst_id);
	if (microdata == NULL) {
	    // the microid is a new id, need to get the data and then add it to the micro-instr table
	    // so the next lookup will just return the ddata.

	    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
	    if (patlv != NULL) {
		MicroInstParser* micro_parser = patlv->GetMicroInstParser();
		const MicroInstTable* micro_inst_table = patlv->GetMicroInstTable();
		if (micro_parser == NULL || micro_inst_table == NULL) return micro_data;
		EVD_StateDataId microinstid(microid.id.inst_id);
		const char* micro_instr_str =  micro_inst_table->GetMicroInstData (microinstid);
		if (micro_instr_str != NULL) {
		    
		    EVi_RefTable* label_rec = NULL;
		    int num_labels = 0;
		    micro_parser->Parse(micro_instr_str, num_labels, label_rec);
		    micro_data = UTLPatternMicroInstrData(micro_parser, *this, (label_rec) ? label_rec->label : NULL, (label_rec) ? label_rec->offset : 0);
		    FreeRefTable(label_rec, num_labels);    // num labels is newed by validate, this will remove it
		    
		    // get the data now add it to the micro_inst_table
		    micro_table->AddMicroInst(micro_data, microid.id.inst_id);
		}
	    }
	}
	else
	    micro_data = *microdata;
    }

	
    return micro_data;
}

// ---------------------------------------------------------------------------
// Source pattern support: Other services
// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method return scan pins defined in the source pattern.
/// Returns invalid pins, if source pattern is invalid or there are no scan pins.
const UTL::PinML UTLSrcPatVarSupport::
GetScanPins() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EV_Pgid scan_pins =  patlv->GetScanPinList();
        return (UTL_GetPinMLFromPgid(scan_pins));
    }
    return (UTL_VOID);
}

#endif // !defined(STAND_ALONE)

std::vector<std::pair<int,int> > UTLSrcPatVarSupport::
GetScanVectorList() const
{
    std::vector<pair<int,int> > scanOffsets;
    WSVectorDataStorage *ws_ptr = GetWSPtr();
    if (ws_ptr)
    {
        int num_blocks = ws_ptr->GetNumBlocks();
        for (int block = 0; block < num_blocks; block++)
        {
            const VectorOffsetArray *vector_offsets = ws_ptr->GetOffsetArray();
            VectorOffsetData* vector_block = (*vector_offsets)[block].dref();

            int num_vectors = -1;
            int offset = -1;
            int64* scanOffsetsPtr = ws_ptr->GetScanOffsetsBlock(block, offset, num_vectors);
            if (scanOffsetsPtr)
            {
                for (int i = 0; i < num_vectors; i++)
                    if (scanOffsetsPtr[i] > 0)
                    {
                        int scanRecordIndex = scanOffsetsPtr[i] & WS_SCAN_OFFSET_MASK;
                        WSScanDefinition& scanDef = vector_block->GetScanDefintion(scanRecordIndex);
                        int scanChainLength = scanDef.ScanChainLength;
                        scanOffsets.push_back(pair<int,int>(offset+i, scanChainLength));
                    }
            }
        }
    }
    return scanOffsets;
}

//
// Return the data for the scan chain on pin pgid at vector_offset in the source pattern 
std::vector<int> UTLSrcPatVarSupport::
GetScanVectorData(int vector_offset, int pgid) const
{
    std::vector<int> scanVectorData; // return array
    WSVectorDataStorage *ws_ptr = GetWSPtr();
    WSVectorDataStorage *scan_ws_ptr = GetScanWSPtr();
    if (ws_ptr)
    {   //
        // first find the block
        int block = -1;
        int block_start_offset = -1;
        int num_block_vectors = -1;
        int64 *scanOffsetsPtr = NULL;
        int num_blocks = ws_ptr->GetNumBlocks();
        for (block = 0; block < num_blocks; block++)
        {
            scanOffsetsPtr = ws_ptr->GetScanOffsetsBlock(block, block_start_offset, num_block_vectors);
            // this block contains the requested vector offset, break
            if (vector_offset >= block_start_offset && vector_offset < (block_start_offset + num_block_vectors) && scanOffsetsPtr)
                break;
        }
        if (block == num_blocks) // the requested vector offset was not found, return empty array
            return (scanVectorData);

        int block_vector_offset = vector_offset - block_start_offset; // vector offset relative to the start of the block
        if (scanOffsetsPtr[block_vector_offset] > 0)
        {
            const VectorOffsetArray *vector_offsets = ws_ptr->GetOffsetArray();
            VectorOffsetData *vector_block = (*vector_offsets)[block].dref();
            int scanRecordIndex = scanOffsetsPtr[block_vector_offset] & WS_SCAN_OFFSET_MASK;
            WSScanDefinition& scanDef = vector_block->GetScanDefintion(scanRecordIndex);

            // variables that need to persist across iterations of the loop below to track the current scan block
            int16 *scan_pin_data = NULL;
            int scan_block = scanDef.ScanBlock;
            int scan_entry_index =  scanDef.ScanBlockEntryIndex;
            int numScanBlockEntries = scan_ws_ptr->GetNumScanBlockEntries(scan_block);
            int scan_elements_remaing = -1;
            bool new_block = true;
            while (scan_elements_remaing != 0)
            {
                if (scan_entry_index >= numScanBlockEntries)
                {   // advance to next scan block
                    scan_entry_index = 0;
                    scan_block++;
                    numScanBlockEntries = scan_ws_ptr->GetNumScanBlockEntries(scan_block);
                    new_block = true;
                }
                // get entry for this scan chain
                WSScanBlockEntry& scanBlockEntry = scan_ws_ptr->GetScanBlockEntry(scan_block, scan_entry_index);
                if (new_block)
                {
                    int ssize = 0;
                    int sblock_offset = 0;
                    // read the data from this scan block
                    scan_pin_data = scan_ws_ptr->GetPinVectorBlock(scan_block, pgid, sblock_offset, ssize);
                    new_block = false;
                }

                // scan_pin_data is an array with 4 vectors worth of scan data per 16 bit element.
                // there is 2-bits worth of scan data per vector in the lower 8 bits of each index of scan_pin_data
                for (int scan_index = 0; scan_index < scanBlockEntry.NumScanElements; scan_index++) {
                    // ScanBlockOffset tells us where in the array this scan chain starts
                    int scan_data_index = scan_index + scanBlockEntry.ScanBlockOffset; 
                    int scan_pin_data_index = scan_data_index / 4;  // array index into scan_pin_data
                    int scan_rec_shift = (scan_data_index % 4) * 2; // bit position of this vector's data in the word
                    int scanid = ((scan_pin_data[scan_pin_data_index]) >> scan_rec_shift) & 0x3;
                    scanVectorData.push_back(scanid);
                }
                // if scan_elements_remaing > 0, that means that this scan chain is continued in the next block
                scan_elements_remaing = scanBlockEntry.ScanElementsRemaining;
                scan_entry_index++;
            }
        }
    }
    return (scanVectorData);
}
// ---------------------------------------------------------------------------

/// @par
/// This method return number of background vectors defined in the source pattern.
/// Returns 0, if there are background vectors defined in the source pattern.
int UTLSrcPatVarSupport::
GetNumBackgroundVectors() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        return (patlv->GetNumBackgroundVectors());
    }
    return (0);
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the given background vector.
/// The valid bgIdx value is: 0 <= bgIdx < GetNumBackgroundVectors()
/// Returns 0, if there are background vectors defined in the source pattern.
std::vector<short int> UTLSrcPatVarSupport::
GetBackgroundVectorData(int bgIdx) const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        const EVP_ScanSupportData* scan_support = patlv->GetScanSupportData();
        if (scan_support != NULL) {
            int max_scan_pins = scan_support->GetMaxPgid();
            short int* bkVecData = patlv->GetBackgroundVectorData(bgIdx);
            if (bkVecData != NULL)
                return (std::vector<short int>(bkVecData, bkVecData + max_scan_pins + 1));
        }
    }
    return (std::vector<short int>());
}

// ---------------------------------------------------------------------------

// Returns the first vector offset in generic pattern for the specified block number
int UTLSrcPatVarSupport::
GetBlockStartOffset(const int blockNum, UTL_SrcBlkType blk_type) const
{
    WSVectorDataStorage *ws_ptr = NULL;
    if (blk_type == UTL_ScanBlk) 
	ws_ptr = GetScanWSPtr();
    else
	ws_ptr = GetWSPtr();
    
    if (ws_ptr != NULL) 
        return (ws_ptr->GetBlockStartOffset(blockNum));
    return (0);
}

// Returns the first vector offset in generic pattern for the specified block number and DigitalSlice
int UTLSrcPatVarSupport::
GetDigitalSliceBlockStartOffset(const UTLDigitalSlice& digSlice, const int blockNum, UTL_SrcBlkType block_type) const
{
    if (digSlice.GetDataRatio() <= 0) return 0;

    WSVectorDataStorage *ws_ptr = NULL;
    if (block_type == UTL_ScanBlk) 
	ws_ptr = GetScanWSPtr();
    else
	ws_ptr = GetWSPtr(digSlice.GetDataRatio());
    
    if (ws_ptr != NULL) 
        return (ws_ptr->GetBlockStartOffset(blockNum));
    return (0);
}


// ---------------------------------------------------------------------------

// Returns whether that block is dirty (due to change)
bool UTLSrcPatVarSupport::
IsBlockDirty(const int blockNum, UTL_SrcBlkType blk_type) const
{
    WSVectorDataStorage *ws_ptr = NULL;
    if (blk_type == UTL_ScanBlk) 
	ws_ptr = GetScanWSPtr();
    else
	ws_ptr = GetWSPtr();

    if (ws_ptr != NULL) {
	//	printf("is block dirty block = %d, ws = %x\n", blockNum, ws_ptr);
        WSBlockTesterChangeType tester_change_type = ws_ptr->GetTesterChangeFlag(blockNum);
        if ((tester_change_type == WSTesterBlockNoChange) || (tester_change_type == WSTesterBlockRemoved)) {
            WSBlockFileChangeType file_change_type = ws_ptr->GetFileChangeFlag(blockNum);
            if ( file_change_type != WSFileBlockNoChange ) {
                return true;
            } else {
                // no need to reload.
                return (false);
            }
        }
        return (true);
    }
    return (false);
}



// Returns whether that block for the specified DigitalSlice is dirty (due to change)
bool UTLSrcPatVarSupport::
IsDigitalSliceBlockDirty(const UTLDigitalSlice& slice, const int blockNum, UTL_SrcBlkType block_type) const
{
    if (slice.GetDataRatio() <= 0) return false;

    WSVectorDataStorage *ws_ptr = NULL;
    if (block_type == UTL_ScanBlk) 
	ws_ptr = GetScanWSPtr();
    else
	ws_ptr = GetWSPtr(slice.GetDataRatio());

    if (ws_ptr != NULL) {
	//	printf("is block dirty block = %d, ws = %x\n", blockNum, ws_ptr);
        WSBlockTesterChangeType tester_change_type = ws_ptr->GetTesterChangeFlag(blockNum);

        if ((tester_change_type == WSTesterBlockNoChange) || (tester_change_type == WSTesterBlockRemoved)) {
            WSBlockFileChangeType file_change_type = ws_ptr->GetFileChangeFlag(blockNum);
            if ( file_change_type != WSFileBlockNoChange ) {
                return true;
            } else {
                // no need to reload.
                return (false);
            }
        }
        return (true);
    }
    return (false);
}






// Clears the dirty flag for the specified block after the block has been loaded.
// This is used by the LoadSlice method when loading patterns after incremental edits.
bool UTLSrcPatVarSupport::
ClearBlockDirty(const int blockNum, UTL_SrcBlkType blk_type) const
{
   WSVectorDataStorage* ws_ptr = NULL;
   if (blk_type == UTL_ScanBlk) 
       ws_ptr = GetScanWSPtr();
   else
       ws_ptr = GetWSPtr();
   if (ws_ptr == NULL) return false;
   const VectorOffsetArray* vector_offsets = ws_ptr->GetOffsetArray(); 
   if (vector_offsets == NULL) return false;
   VectorOffsetData *vblock  = (VectorOffsetData*)(*vector_offsets)[blockNum].dref();
   if (vblock == NULL) return false;
   vblock->set_vo_tester_change(WSTesterBlockNoChange);
   return (true);
}


// Clears the dirty flag for the specified block and digital slice after the block has been loaded.
// This is used by the LoadSlice method when loading patterns after incremental edits.
bool UTLSrcPatVarSupport::
ClearDigitalSliceBlockDirty(const UTLDigitalSlice& slice, const int blockNum) const
{
    if (slice.GetDataRatio() <= 0) return false;
    WSVectorDataStorage* ws_ptr = GetWSPtr(slice.GetDataRatio());
    if (ws_ptr == NULL) return false;
    const VectorOffsetArray* vector_offsets = ws_ptr->GetOffsetArray(); 
    if (vector_offsets == NULL) return false;
    VectorOffsetData *vblock  = (VectorOffsetData*)(*vector_offsets)[blockNum].dref();
    if (vblock == NULL) return false;
    vblock->set_vo_tester_change(WSTesterBlockNoChange);
    return (true);
}



// ---------------------------------------------------------------------------

/// @par
/// This method return the size of the specified block.
/// Return value -1, for invalid pattern source object or invalid blockNum.
int UTLSrcPatVarSupport::
GetBlockSize(int blockNum,  UTL_SrcBlkType blk_type) const
{

    WSVectorDataStorage *ws_ptr = NULL;
    if (blk_type == UTL_ScanBlk) 
	ws_ptr = GetScanWSPtr();
    else
	ws_ptr = GetWSPtr();

    if (ws_ptr != NULL) {
        const VectorOffsetArray* vector_offsets = ws_ptr->GetOffsetArray(); 
        int num_blocks = ws_ptr->GetNumBlocks();
        if ((blockNum >= 0) && (blockNum < num_blocks) && (vector_offsets != NULL)) {
            const VectorOffsetData *vblock  = (*vector_offsets)[blockNum].dref();
            if (vblock != NULL)
                return (vblock->get_vo_size());
        }
    }
    return (-1);
}

/// @par
/// This method return the size of the specified block and digial slice.
/// Return value -1, for invalid pattern source object or invalid blockNum.
int UTLSrcPatVarSupport::
GetDigitalSliceBlockSize(const UTLDigitalSlice& slice, int blockNum, UTL_SrcBlkType block_type) const
{
    if (slice.GetDataRatio() <= 0) return -1;

    WSVectorDataStorage *ws_ptr = NULL;
    if (block_type == UTL_ScanBlk) 
	ws_ptr = GetScanWSPtr();
    else
	ws_ptr = GetWSPtr(slice.GetDataRatio());

    if (ws_ptr != NULL) {
        const VectorOffsetArray* vector_offsets = ws_ptr->GetOffsetArray(); 
        int num_blocks = ws_ptr->GetNumBlocks();
        if ((blockNum >= 0) && (blockNum < num_blocks) && (vector_offsets != NULL)) {
            const VectorOffsetData *vblock  = (*vector_offsets)[blockNum].dref();
            if (vblock != NULL)
                return (vblock->get_vo_size());
        }
    }
    return (-1);
}



// ---------------------------------------------------------------------------

// Returns the offset of the label (Format: LabelName) in the generic pattern. -1 in case of incorrect label name.
int UTLSrcPatVarSupport::
GetLabelLocation(const char* labelName) const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        int temp_return_label_phase = -1;
        return (patlv->GetLabelLoc(labelName, temp_return_label_phase));
    }
    return (-1);
}


/// @par
// Return a lookup between the ScanId which is a 2 bit value stored in the scan vector data
// and the lcellid which corresponds to that ScanId for the specified pin. This lookup is 
// used when loading the Scan Vector data.
std::vector<short int> UTLSrcPatVarSupport::
GetScanIdToLCellId(int pin)
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    std::vector<short int> scanid_to_lcellid;
    if (patlv != NULL) { 
	EVP_ScanSupportData* scanSubObj = patlv->GetScanSupportData();
	if (scanSubObj != NULL) {
	    Word2dArray& scan_lookup =  scanSubObj->GetScanidToCellidLookup();
	    WordArray& scan_pin_lookup = scan_lookup[pin];
	    int num_ids = scan_pin_lookup.LargestDefined() +1;
	    for (int scanid = 0; scanid < num_ids; scanid++) {
		int lcellid = scan_pin_lookup[scanid];
		scanid_to_lcellid.push_back(lcellid);
	    }
	}
    }
    return scanid_to_lcellid;
}



/// @par
/// returns a per vector array which contains the scan chain length. If the vector is 
/// not a scan vector the length will be 0.  If the pattern is not a UTL_SCAN_PAT an
/// empty array will be returned.
std::vector<int> UTLSrcPatVarSupport::
GetScanLengthBlockData(int block_num) 

{
    std::vector<int> scanVectorLengths;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv == NULL || patlv->IsScanPattern() == false) return scanVectorLengths;

    WSVectorDataStorage *ws_ptr = GetWSPtr();
    if (ws_ptr != NULL) {
	int offset  = 0;
	int numVectors = 0;
	int64_t* scan_offsets = ws_ptr->GetScanOffsetsBlock (block_num, offset, numVectors);
	if (scan_offsets != NULL) {
	    scanVectorLengths.resize(numVectors, 0);
	    for(int vec_index = 0; vec_index < numVectors; vec_index++) {
		if ((scan_offsets[vec_index] & WS_VEC_TYPE_SCAN) == WS_VEC_TYPE_SCAN) {
		    int vec_num = offset + vec_index;
		    EV_HeaderId scan_headerid = patlv->GetHeaderId(vec_num);
		    EVO_SignalHeader* scan_header = scan_headerid.GetHeader();
		    if (scan_header != NULL) 
			scanVectorLengths[vec_index] = scan_header->GetMaxScanChainLength();
		      
		}
	    }
	}
    }
	
    return scanVectorLengths;
}


// ---------------------------------------------------------------------------

std::vector<UTLScanLoadSupportData> UTLSrcPatVarSupport::
GetScanBlockData(int blockNum)
{
    std::vector<UTLScanLoadSupportData> scanLoadData;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv == NULL || patlv->IsScanPattern() == false) return scanLoadData;

    WSVectorDataStorage *ws_ptr = GetWSPtr();
    if (ws_ptr != NULL) {
	int offset  = 0;
	int numVectors = 0;
	int64_t* scan_offsets = ws_ptr->GetScanOffsetsBlock (blockNum, offset, numVectors);
	if (scan_offsets != NULL) {
	    for(int vec_index = 0; vec_index < numVectors; vec_index++) {
		if ((scan_offsets[vec_index] & WS_VEC_TYPE_SCAN) == WS_VEC_TYPE_SCAN) {
		    int vec_num = offset + vec_index;
		    EV_HeaderId scan_headerid = patlv->GetHeaderId(vec_num);
		    EVO_SignalHeader* scan_header = scan_headerid.GetHeader();
		    if (scan_header != NULL) {
			int chainLength = scan_header->GetMaxScanChainLength();
			UTLScanLoadSupportData scanData(vec_num, chainLength);
			scanLoadData.push_back(scanData);
		    }
		}
	    }
	}
    }
    return scanLoadData;
}

// ---------------------------------------------------------------------------

// Return pointer to Workspace VectorDataStorage from source pattern
WSVectorDataStorage* UTLSrcPatVarSupport::
GetWSPtr(int data_ratio) const
{
    PatternLV* src_pat = UTLSupportGetPatternLV(GetID());
    if (src_pat != NULL) {
        if (m_ws_ptr == NULL || cache_enabled == false) {
            bool opened_ws = false;
            ((UTLSrcPatVarSupport*)this)->m_ws_ptr = src_pat->GetWSPtr(opened_ws, TRUE);
        }
        return ((data_ratio > 1) ? (src_pat->GetDataRatioWSPtr(data_ratio)) : m_ws_ptr);
    }
    return (NULL);
}

// Return pointer to Scan Workspace VectorDataStorage from source pattern
WSVectorDataStorage* UTLSrcPatVarSupport::
GetScanWSPtr() const
{
    if (m_scan_ws_ptr == NULL || cache_enabled == false) {
        PatternLV* src_pat = UTLSupportGetPatternLV(GetID());
        if (src_pat != NULL) {
	    if (src_pat->IsScanPattern() == true) {
		bool opened_ws = false;
		((UTLSrcPatVarSupport*)this)->m_scan_ws_ptr = src_pat->GetScanWSPtr(opened_ws, TRUE);
	    }
        }
    }
    return (m_scan_ws_ptr);
}


/// @par
/// Enables caching the WorkSpace pointers to speed up pattern load and pattern translation.
/// Caching is disabled by default. Use with caution, Enable the caching at the start
/// of Load/Translation and Disable the cache at the end of the Load/Translation.
void UTLSrcPatVarSupport::
EnableCache()
{
    m_ws_ptr = NULL;
    m_scan_ws_ptr = NULL;
    cache_enabled = true;
}

/// @par
/// Disables caching the WorkSpace pointers.
void UTLSrcPatVarSupport::
DisableCache()
{
    m_ws_ptr = NULL;
    m_scan_ws_ptr = NULL;
    cache_enabled = false;
}

/// @par
/// Returns the name of a pin.
const char *UTLSrcPatVarSupport::
GetPinName(int pin) const
{
    PatternLV* sourcelv = UTLSupportGetPatternLV(GetID());
    const char* pinname = NULL;
    if (sourcelv != NULL) {
        EV_Pgid target_pin(pin);
	pinname = target_pin.GetName();
    }
    return pinname;
}

/// @par
/// Returns the reference name given the index.
const char * UTLSrcPatVarSupport::
GetPinReferenceNameByIndex(int index) const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    const char *pinrefname = NULL;
    if (patlv != NULL) {
        pinrefname = patlv->GetPinReferenceName(index);
    }
    return (pinrefname);
}




/// @par
/// This method returns a vector of cellids that are used by the specified pin in the
/// source PatternLV.  Note: the UTLPatternNamespaceSupport object can be used to get
/// the contents of the Cell.
/// Returns true if everything goes well.
bool UTLSrcPatVarSupport::
GetCellIds(int pin, std::set<int> &cellids) const 
{
    bool status = true;
    cellids.clear();
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if ( patlv != NULL ) {
#if !defined(STAND_ALONE)
        const EV_WFTidArray &wfts = patlv->GetWFTidArray();
        int numWfts = wfts.LargestDefined() + 1;
        EV_WFTid *arr1 = wfts.GetArray();
        for (int wftid_index = 0; wftid_index < numWfts; ++wftid_index) {
            EV_WFTData *wftData = arr1[wftid_index].GetData();
            if (wftData != NULL) {
                EVP_PatRefReqTable &preftable = wftData->GetPatRefReqTable();
                if (preftable.GetNumPins() > 0 ) {
                    int num_cellids = preftable.GetNumGCellIdsUsed(pin);
                    int *gcellList = preftable.GetGCellIDList(pin);
                    for (int ix = 0; ix < num_cellids; ix++) {
                        int gcellid = gcellList[ix];
                        UTLGCellSupport gcell_id(gcellid);
			int cellid = gcell_id.GetCellId();
			cellids.insert(cellid);
                    } 
                } 
            } 
        }
	
#else
	int domainId = patlv->GetDomainId();
        EVP_PinSupportData* PinSupportDataSubObj = patlv->GetPinSupportData();
        if (PinSupportDataSubObj == NULL) return -1;
	int maxpgid  = 0;
	int* PerPinDataRatios = PinSupportDataSubObj->GetPerPinDataRatios(maxpgid);
	
	EVP_PatternGroup* pg_ptr =  patlv->GetPGDomainPinsPtr();
	if ((pg_ptr == NULL) && (domainId < 0)) return false;
        int domainIdx = pg_ptr->GetDomainIndex(domainId);

        VirtVPtr2dArray* PatRefReqList = SAC_TestProg::GetPatRefReqs(domainIdx);
        int num_data_ratios = PatRefReqList->LargestDefined() + 1;
        for (int data_ratio = 0; data_ratio < num_data_ratios; data_ratio++) {
	    if (PerPinDataRatios[pin] != data_ratio) continue;
	    VirtVPtrArray& patrefreqs = (*PatRefReqList)[data_ratio];
            int num_lwftids = patrefreqs.LargestDefined() + 1;
            for (int lwftrefid = 0; lwftrefid < num_lwftids; lwftrefid++) {
                SAC_PatRefReqTable* reftable = (SAC_PatRefReqTable*)patrefreqs[lwftrefid].dref();
                if (reftable != NULL && reftable->GetNumPins() > 0 ) {
                    int num_cellids = reftable->GetNumCellIdsUsed(pin);
                    int *lcellList = reftable->GetCellIDList(pin);
                    for (int cellid = 0; cellid < num_cellids; cellid++) {
                        unsigned int usage_count = lcellList[cellid];
                        if (usage_count > 0)
                            cellids.insert(cellid);
                    } 
                }
            }
        }
	
#endif


    }
    else
        status = false;
    return status;
}





/// @par
// Returns true if the alias for a pin have different alias for one or more data
// ratio elements (e.g. for DataRatio 8 if any of the 8 aliases for that vector on
// a pin are different this method will return true. This is used for Data Ratio
// translations for HW that does not support HW DataRatio > 1.
bool UTLSrcPatVarSupport::
DataRatioAliasesDiffer() 
{
    bool dr_alias_differ = false;
    PatternLV* sourcelv = UTLSupportGetPatternLV(GetID());
    if (sourcelv != NULL)
	dr_alias_differ = sourcelv->GetDataRatioAliasesDifferFlag();
    return dr_alias_differ;
}


/// Returns true if the pattern defines a Default Vector.
bool  UTLSrcPatVarSupport::
DefaultVectorDefined()
{
    PatternLV* sourcelv = UTLSupportGetPatternLV(GetID());
    if (sourcelv != NULL)
	return  sourcelv->DefaultVectorUsed();
    return false;
}

/// Returns array of cellids per pgid. Each pin can have one or more cellids. "If the DataRatio
/// is 1 for the pgid, the array will be one element, if the DataRatio for a pgid is > 1, the array
/// will contain and element for each DataRatio index. The size of the array for each pgid
/// is that pins DataRatio.
std::vector<std::vector<short int>> UTLSrcPatVarSupport::
GetDefaultVectorCellIds()
{
    std::vector<std::vector<short int>> defaultVecCellids;
    PatternLV* sourcelv = UTLSupportGetPatternLV(GetID());
    if (sourcelv != NULL)
	defaultVecCellids =  sourcelv->GetDefaultVectorCellIds();
    return defaultVecCellids;
}

void UTLSrcPatVarSupport::
ForcePatternReload()
{
#if !defined(STAND_ALONE)
    PatternLV* sourcelv = UTLSupportGetPatternLV(GetID());
    if (sourcelv != NULL)
        sourcelv->ChangeNotify(EVP_StaleVectors, EVP_PatLVMarkDirty);
#endif // !defined(STAND_ALONE)
}


// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLInstrPatVarSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Instrument Pattern Variation support: General object support
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// Default constructor.
/// Useful for creating array of pattern support objects.
/// For normal usage, the UTLInstrPatVarSupport is obtained from UTLPatternSupport.
UTLInstrPatVarSupport::
UTLInstrPatVarSupport() :
    UTLBaseWrapper(UTLBaseWrapper::INTSR_PATLV),
    cache_enabled(false),
    m_ws_ptr(NULL)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new pattern support object given the identifier.
/// For normal usage, the UTLInstrPatVarSupport is obtained from UTLPatternSupport.
UTLInstrPatVarSupport::
UTLInstrPatVarSupport(const unsigned int instPatVarId) :
    UTLBaseWrapper(UTLBaseWrapper::INTSR_PATLV, instPatVarId),
    cache_enabled(false),
    m_ws_ptr(NULL)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Copy constructor
UTLInstrPatVarSupport::
UTLInstrPatVarSupport(const UTLInstrPatVarSupport& ot) :
    UTLBaseWrapper(UTLBaseWrapper::INTSR_PATLV, ot.GetID()),
    cache_enabled(false),
    m_ws_ptr(NULL)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Assignment operator
UTLInstrPatVarSupport& UTLInstrPatVarSupport::
operator=(const UTLInstrPatVarSupport& ot)
{
    SetID(ot.GetID());
    cache_enabled  = false;
    m_ws_ptr = NULL;
    return (*this);
}

// ---------------------------------------------------------------------------

/// @par
/// Destructor
UTLInstrPatVarSupport::
~UTLInstrPatVarSupport()
{
    cache_enabled = false;
    m_ws_ptr = NULL;
}

// ---------------------------------------------------------------------------
// Instrument Pattern Variation support: General services
// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method return the pattern name.
/// Returns UTL_VOID, for invalid source pattern.
const UTL::StringS UTLInstrPatVarSupport::
GetName() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL)
        return (UTL::StringS(patlv->GetName()));
    return (UTL::StringS());
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

/// @par
/// This method return the parent pattern support object.
/// Returns invalid UTLPatternSupport, for invalid source pattern.
UTLPatternSupport UTLInstrPatVarSupport::
GetParent() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EVO_TIPattern* tipat = patlv->GetParentObj();
        if (tipat != NULL)
            return (UTLPatternSupport(tipat->GetTIPatternID()));
    }
    return (UTLPatternSupport());
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the instrument pattern type.
/// Returns invalid UTLPatternType, for invalid instrument pattern object.
/// Note: Use GetPatternContent() identifies the instrument specific pattern type (e.g., CPM, DPM, ... for XS).
UTLPatternType UTLInstrPatVarSupport::
GetPatternType() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
	EV_PatternType pattype = patlv->GetPatternType();
	UTLPatternContent patcontent = pattype.GetPatternContent();
	int pdata_ratio = pattype.GetDataRatio();
	EVP_DigitalId digid = pattype.GetDigitalType();

	return (UTLPatternType(patcontent, (unsigned int)digid, pdata_ratio));
    }
    return (UTLPatternType(UTL_END_PATTERN_CONTENT_TYPES, 0, 0));
}

// ---------------------------------------------------------------------------
// Instrument Pattern Variation support: Source pattern services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// Return the source pattern support object
UTLSrcPatVarSupport UTLInstrPatVarSupport::
GetSourcePatLV() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EVO_TIPattern* tipat = patlv->GetParentObj();
        if (tipat != NULL) {
            PatternLV* src_patlv = tipat->GetGenericPatternLV(patlv->GetSegmentId());
            if (src_patlv != NULL)
                return (UTLSrcPatVarSupport(src_patlv->GetPatternLVID()));
        }
    }
    return (UTLSrcPatVarSupport());
}

// ---------------------------------------------------------------------------
// Instrument Pattern Variation support: Instrument pattern services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// Used by the translation to mark current instrument pattern variation not used.
/// Note: It does not removes its contents from the compiled binary file.
void UTLInstrPatVarSupport::
SetPatternNotUsed()
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
	patlv->RemoveDependentTranslations();
#if !defined(STAND_ALONE)    
	patlv->Destruct();
#else
	delete patlv;
#endif
    }
}

// ---------------------------------------------------------------------------

/// @par
/// Returns the translation type for current instument pattern variation.
UTL_TranslationType UTLInstrPatVarSupport::
GetTranslationType() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
	return patlv->GetTranslationType();
    }
    return LV_NoTranslation;
}

// ---------------------------------------------------------------------------

/// @par
/// This method is used to force complete retranslation of the source pattern for
/// this digital type.
void UTLInstrPatVarSupport::
ForceRetranslation()
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
	patlv->SetupTranslation (LV_CompleteTranslation); 
	patlv->SetTranslationState(LV_TranslationNeeded);

    }
}


/// This method is used to force the pattern to be reloaded
void UTLInstrPatVarSupport::
ForceReload()
{
#if !defined(STAND_ALONE)    
    UTLSrcPatVarSupport srcPatVar = GetSourcePatLV();
    PatternLV* patlv = UTLSupportGetPatternLV(srcPatVar.GetID());
    if (patlv != NULL)
        patlv->ChangeNotify((EVP_PatternLVStatus)(EVP_PatternStale), EVP_PatLVMarkDirty);   // force pattern to be reloaded
#endif
}

// ---------------------------------------------------------------------------

/// @par
/// This method return number of blocks in the instrument pattern.
/// Returns 0, for invalid instrument pattern.
int UTLInstrPatVarSupport::
GetNumBlocks() const
{
    
    WSVectorDataStorage *ws_ptr = GetWSPtr();
    if (ws_ptr != NULL) {
        int num_blocks = ws_ptr->GetNumBlocks();
        const VectorOffsetArray* vector_offsets = ws_ptr->GetOffsetArray(); 
        // Note: Some of the blocks may be empty (happens when reallocating using step size)
        if (vector_offsets) {
            for (int i = num_blocks-1; i >= 0; --i) {
                const VectorOffsetData *vblock  = (*vector_offsets)[i].dref();
                if ((vblock != NULL) && (vblock->get_vo_size() != 0))
                    break; // out of the for loop, since found last non-zero size block
                else
                    num_blocks--;
            }
        }
        return (num_blocks);
    }
    return (0);
}

// ---------------------------------------------------------------------------
// Instrument Pattern Variation support: Context support
// ---------------------------------------------------------------------------

/// @par
/// This method return the domain identifier for the instrument pattern.
/// Return value = 0, for valid non multi-time-domain instrument pattern.
/// Return value > 0, for valid multi-time-domain instrument pattern.
/// Return value = -1, for invalid instrument pattern.
int UTLInstrPatVarSupport::
GetDomainId() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL)
        return (patlv->GetSegmentId());
    return (-1);
}

// ---------------------------------------------------------------------------
// Instrument Pattern Variation support: Pin services
// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

/// @par
/// This method return all the Pins of the instrument pattern.
/// Return value is valid pins, for valid instrument pattern.
/// Return value is invalid/empty pins, for invalid instrument pattern.
/// Note: Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
const UTL::PinML UTLInstrPatVarSupport::
GetPins() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EV_Pgid lv_pins = patlv->GetLVPins();
        return (UTL_GetPinMLFromPgid(lv_pins));
    }
    return (UTL_VOID);
}

#endif // !defined(STAND_ALONE)

std::vector<int> UTLInstrPatVarSupport::
GetPinList() const
{
    vector<int> pin_list;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        EV_Pgid lv_pins = patlv->GetLVPins();
	int num_pins = 0;
	int* pin_listi = lv_pins.GetPinList(num_pins);
	pin_list.assign(pin_listi, pin_listi+num_pins);
    }
    return(pin_list);
}



// ---------------------------------------------------------------------------
// Instrument Pattern Variation support: Instrument pattern translation services
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// This method return the translation vector for partial translation.
/// Returns -1, if partial translation is not valid for the instrument pattern.
int UTLInstrPatVarSupport::
GetTranslationVec() const
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
	return patlv->GetTranslationVec();
    }
    return -1;
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// This methods finishes writing the InstrVar object to the upf file. The method
/// is used by the translaor when the translation in complete. The return value
/// will be 0 if there werw no erors, and non zero if there were errors writing
/// to the file.
int UTLInstrPatVarSupport::
CloseInstrVarFile()
{
    int status = -1;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
	status = patlv->CloseSession();
    }
    return status;
}
/// @endcond
    
// ---------------------------------------------------------------------------

/// @par
/// This method is to flush the existing block information to file
void UTLInstrPatVarSupport::
WriteVectorBlock()
{
    //bool status = true;
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        WSVectorDataStorage *ws_ptr = GetWSPtr();
        if (ws_ptr != NULL) {
	    /*status =*/ ws_ptr->WriteBlock();
	}
    }
}


// ---------------------------------------------------------------------------
// Used for managing the blob data for given TS Pattern Load Variation
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// This method allocates global data blob for given data index.
/// The data blob is already present, it is presized to given size before returning.
/// The data blob is not present, it is allocated for the size before returning.
/// It will set the compresion mode for the data blob based on controlFlag.
/// Returns false, for invalid data index or size.
bool UTLInstrPatVarSupport::
AllocTSData(int tsDataIndex, int size, InstrmentControlFlag controlFlag)
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        WSVectorDataStorage *ws_ptr = GetWSPtr();
        if (ws_ptr != NULL) {
            if (ws_ptr-> IsBlockAllocated() == false) {
                ws_ptr->AllocateBlockData();
            }
            // mode = InstrmentControlFlag = EVf_WriteMode (1-to-1 mapped)
            return (ws_ptr->AllocateGlobalInstrumentData(tsDataIndex, size, (int)controlFlag));
        }
    }
    return (false);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return instrument specific global data blob for the given data index.
/// Caller is responsible for providing large enought buffer to store the global data blob information.
/// The compressData flag identifies whether the blob data should be returned in LTXC proprietary zip format or uncompressed.
/// Returns the number of data (bytes) returned in the buffer.
/// Returns -1 (as error), for invalid data index or buffer_size.
int UTLInstrPatVarSupport::
GetTSData(int tsDataIndex, void* buffer, int buffer_size, bool compressData) const
{
    int numTSData = 0;
    WSVectorDataStorage *ws_ptr = GetWSPtr();
    if (ws_ptr != NULL) {
        numTSData = ws_ptr->GetGlobalInstrumentData(tsDataIndex, buffer, buffer_size, compressData);
	if (numTSData == 0 && ws_ptr->GetFileOpenMode() != EVf_Create)
	    // if file open mode is create there will be no data, if not and this is no data this
	    // is a error, return -1;
	    numTSData = -1;
    }
    return (numTSData);
}

/// @par
bool UTLInstrPatVarSupport::
SetTSData(int tsDataIndex, void* buffer, int buffer_size) 
{
    bool status = false;
    WSVectorDataStorage *ws_ptr = GetWSPtr();
    if (ws_ptr != NULL) {
        status = ws_ptr->SetGlobalInstrumentData(tsDataIndex, buffer, buffer_size);
    }
    return status;
}

// ---------------------------------------------------------------------------

/// @par
/// This method allocates data blob for given block number and data index.
/// The data blob is already present, it is presized to given size before returning.
/// The data blob is not present, it is allocated for the size before returning.
/// It will set the compresion mode for the data blob based on controlFlag.
/// Returns false, for invalid block number or data index or size.
bool UTLInstrPatVarSupport::
AllocTSBlockData(int blockNum, int tsDataIndex, int size, InstrmentControlFlag controlFlag)
{
    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
    if (patlv != NULL) {
        WSVectorDataStorage *ws_ptr = GetWSPtr();
        if (ws_ptr != NULL) {
            if (ws_ptr->IsBlockAllocated() == false) {
                ws_ptr->AllocateBlockData();
            }
            // mode = InstrmentControlFlag = EVf_WriteMode (1-to-1 mapped)
            return (ws_ptr->AllocateBlockInstrumentData(blockNum, tsDataIndex, size, (int)controlFlag));
        }
    }
    return (false);
}

// ---------------------------------------------------------------------------

/// @par
/// This method return instrument specific global data blob for the given block number and data index.
/// Caller is responsible for providing large enought buffer to store the block data blob information.
/// The compressData flag identifies whether the blob data should be returned in LTXC proprietary zip format or uncompressed.
/// Returns the number of data (bytes) returned in the buffer.
/// Returns -1 (as error), for invalid block number or data index or buffer_size.
int UTLInstrPatVarSupport::
GetTSBlockData(int blockNum, int tsDataIndex, void* buffer, int buffer_size, bool compressData,  bool completeLoad, bool force_seek) const
{
    int numTSBlockData = 0;
    bool load_from_file = false;
    bool block_dirty = false;
    UTLSrcPatVarSupport srcPatLV = GetSourcePatLV();
    block_dirty = srcPatLV.IsBlockDirty(blockNum);
    WSVectorDataStorage *ws_ptr = GetWSPtr();

    
    if (block_dirty == true || completeLoad == true) {
	if (block_dirty == true && completeLoad == false) {
	    // get data from the work space
	    numTSBlockData = ws_ptr->GetBlockInstrumentData(blockNum, tsDataIndex, buffer, buffer_size, compressData);
	}
	else {
	    
	    // load from file
	    
	    PatternLV* patlv = UTLSupportGetPatternLV(GetID());
	    EVf_FlexVToc* VToc = NULL;
	    EVf_FlexToc* WSToc = NULL;
	    const EV_PatternType pattype;
		OpenFileToBlocks openFileToBlocks(patlv, VToc, WSToc, pattype);
		EVf_FlexFile *flex_file = openFileToBlocks.getFlexFile();
	    if (VToc == NULL)  return (-1);
	    
	    EVf_FlexToc* ts_block_toc = VToc->RetrieveSubToc(blockNum, TRUE);
	    if (ts_block_toc == NULL)  return (-1);
	    
	    EVf_Section* header = ts_block_toc->ReadPinDataHeader(tsDataIndex, EVf_WriteCompressed, force_seek, EVf_IdBlockInstrDataBlob_ID);
	    if (header == NULL) return -1;
	    
	    if (compressData == false)    {
		EVf_WriteMode wr_mode = (EVf_WriteMode)header->GetValue1();
		if (wr_mode != EVf_WriteCompressed) {
		    header->SetWriteMode(wr_mode);
		}
		numTSBlockData = header->GetValue2();
		int bytes_read = header->FLreadInt8Array((int8*)buffer, numTSBlockData);
		if (bytes_read != numTSBlockData) {
		    delete header;
		    return -1;
		}
		
	    }
	    else {
		
		// return the compressed data directly from the disk
		
		numTSBlockData = 0; // number of bytes of compressed data
		header->FLReadNInt32(numTSBlockData);
		
		if (buffer_size < numTSBlockData) {
		    delete header;
		    return -1;
		}
		
		// read compressed data from the .epf file into DataBuffer
		int bytes_read = header->FLReadNInt8Array((int8*)buffer, numTSBlockData);      
		if (bytes_read != numTSBlockData) { 
		    delete header;
		    return -1;
		}
	    }
	    
	    delete header;
	}
    }
return (numTSBlockData);
}

/// @par
bool UTLInstrPatVarSupport::
SetTSBlockData(int blockNum, int tsDataIndex, void* buffer, int buffer_size)
{
   bool status = false;
    WSVectorDataStorage *ws_ptr = GetWSPtr();
    if (ws_ptr != NULL) {
       status = ws_ptr->SetBlockInstrumentData(blockNum, tsDataIndex, buffer, buffer_size);
    }
    return (status);
}

 
// ---------------------------------------------------------------------------

// Return pointer to Workspace VectorDataStorage from instrument pattern
WSVectorDataStorage* UTLInstrPatVarSupport::
GetWSPtr() const
{
    if (m_ws_ptr == NULL || cache_enabled == false) {
        PatternLV* instr_pat = UTLSupportGetPatternLV(GetID());
        if (instr_pat != NULL) {
            bool opened_ws = false;
            ((UTLInstrPatVarSupport*)this)->m_ws_ptr = instr_pat->GetWSPtr(opened_ws, TRUE, false, true);
        }
    }
    return (m_ws_ptr);
}

/// @par
/// Enables caching the WorkSpace pointers to speed up pattern load and pattern translation.
/// Caching is disabled by default. Use with caution, Enable the caching at the start
/// of Load/Translation and Disable the cache at the end of the Load/Translation.
void UTLInstrPatVarSupport::
EnableCache()
{
    m_ws_ptr = NULL;
    cache_enabled = true;
}

/// @par
/// Disables caching the WorkSpace pointers.
void UTLInstrPatVarSupport::
DisableCache()
{
    m_ws_ptr = NULL;
    cache_enabled = false;
}




// ***************************************************************************** 
// ***************************************************************************** 
//     END OF NEWER UDIG MODEL SUPPORT
// ***************************************************************************** 
// ***************************************************************************** 

// ***************************************************************************** 

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLPatternType support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// UTLPatternType class - Class for Pattern Type.
// ---------------------------------------------------------------------------
/// The UTLPatternType class is pattern type object shared between object models
/// (which support various user pattern types) and physical drivers (for support
/// of instrument specific pattern variations).

// ---------------------------------------------------------------------------




// ---------------------------------------------------------------------------

// Constrcutor for the physical driver's instrument pattern types
// contentId - unique identifier used by the instrument physical driver to identify various instrument pattern variations
//             valid range for contentId is 0 <= contentId < 256.
// digTypeId - digital type identifier for the instrument pattern
//             valid range for digTypeId is 0 <= digTypeId < 256.
// dataRatio - data ratio (e.g., 1, 2, 4, ...) for the instrument pattern
//             valid range for dataRatio is 0 <= dataRatio < 256.
UTLPatternType::
UTLPatternType(unsigned int contentId, unsigned int digTypeId, unsigned int dataRatio)
{
    fields.generic = 2;  // physical driver instrument pattern type
    fields.content = contentId;
    fields.digTypeId = digTypeId;
    fields.data_ratio = dataRatio;
}

// ---------------------------------------------------------------------------

// Copy constrcutor
UTLPatternType::
UTLPatternType(const UTLPatternType& ot)
{
    pat_type = ot.pat_type;
}

// ---------------------------------------------------------------------------

// Assignment operator
UTLPatternType& UTLPatternType::
operator=(const UTLPatternType& ot)
{
    pat_type = ot.pat_type;
    return (*this);
}

// ---------------------------------------------------------------------------

// Destructor
UTLPatternType::
~UTLPatternType()
{
    pat_type = 0;
}

// ---------------------------------------------------------------------------

// Returns true, if the PatternType is belongs to generic layer patterns.
// Returns false, for the instrument pattern type variations.
bool UTLPatternType::
IsGenericType() const
{
    return (fields.generic == 1);
}

// ---------------------------------------------------------------------------

// Returns the content identifier for the current pattern type.
// For the generic pattern type its one of Logic, Scan, Apg, Kap, etc.
// For the instrument pattern types its value is instrument specific known to its physical driver.
// Only applicable for physical driver pattern type variation. Returns Src (=0) for generic pattern type variation.
int UTLPatternType::
GetPatternContent() const
{
    return (fields.content);
}

// ---------------------------------------------------------------------------

// Returns non-zero digital type identifier (e.g., D96, XS, MPT, ...) for the current pattern variation.
// Only applicable for physical driver pattern type variation. Returns Src (=0) for generic pattern type variation.
int UTLPatternType::
GetDigitalTypeId() const
{
    return (fields.digTypeId);
}

// ---------------------------------------------------------------------------

// Returns non-zero data ratio (e.g., 1, 2, 4, ...) for the pattern variation type
// Only applicable for physical driver pattern type variation. Returns 0 for generic pattern type variation.
int UTLPatternType::
GetDataRatio() const
{
    return (fields.data_ratio);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
const char* UTLPatternType::
GetName() const
{
    int patContentNum = GetPatternContent();
    switch ( patContentNum ) {
    case UTL_KAP_PAT:
        return "KAP";
    case UTL_LOGIC_PAT:
        return "Main";
    case UTL_SCAN_PAT:
        return "Scan";
    case UTL_USEQ_PAT:
        return "USeq";
    default:
        return "UTLPatternType";
    }
}


// ---------------------------------------------------------------------------
// UTLPatternMicroInstrData class - Class for source pattern micro-instruction data 
// model support.
// ---------------------------------------------------------------------------
UTLPatternMicroInstrData::
UTLPatternMicroInstrData():
    instr(0),
    pinRefInstrs(0),
    value(0),
    sendPipeline(false),
    matchPipeline(false),
    trigused(),
    resyncused(),
    startused(),
    nextused(),
    holdused(),
    alignused(),
    labeloffset(0)
{
}


void ConvertPinReferenceIds (VBitArray& bitArray, std::set<int>& outputMap,  std::map<int, int>& globalRefIdToLocalId)
{
    // convert ids in startused to localids.
    VBitIterator bit_iterator(bitArray);
    VBitArray output_bits;
    while (bit_iterator.Next()) {
	int grefid = bit_iterator.GetBitNumber();
	int lrefid = grefid;
	if (globalRefIdToLocalId.empty() == false) 
	    lrefid = globalRefIdToLocalId[grefid];
	outputMap.insert(lrefid);
    }
}

// ---------------------------------------------------------------------------
// UTLPatternMicroInstrData class - Class for source pattern micro-instruction data 
// model support (create type basic micro-instr)
// ---------------------------------------------------------------------------
UTLPatternMicroInstrData::
UTLPatternMicroInstrData(unsigned int inst, unsigned int operand):
    instr(inst),
    pinRefInstrs(0),
    value(operand),
    sendPipeline(false),
    matchPipeline(false),
    trigused(),
    resyncused(),
    startused(),
    nextused(),
    holdused(),
    alignused(),
    labeloffset(0)
{
}

// ---------------------------------------------------------------------------
// UTLPatternMicroInstrData class - Class for source pattern micro-instruction data 
// model support.
// ---------------------------------------------------------------------------
UTLPatternMicroInstrData::
UTLPatternMicroInstrData(MicroInstParser* parser,
			 const UTLSrcPatVarSupport& srcPatLV,
			 const char* label_name,
			 int label_offset):
    instr(0),
    pinRefInstrs(0),
    value(0),
    sendPipeline(false),
    matchPipeline(false),
    trigused(),
    resyncused(),
    startused(),
    nextused(),
    holdused(),
    alignused(),
    labeloffset(0)
{
    if (parser == NULL) return;
    instr = parser->Instr();
    pinRefInstrs = parser->Instr4();
    VBitArray trigUsedBits = parser->GetTrigUsed();
    VBitArray resyncUsedBits = parser->GetInitUsed();
    VBitArray startUsedBits = parser->GetStartUsed();
    VBitArray nextUsedBits = parser->GetNextUsed();
    VBitArray holdUsedBits = parser->GetHoldUsed();
    VBitArray alignUsedBits = parser->GetAlignUsed();

    // need to convert the PinReferenceIds in startused, nextused, holduser, alignused from global ids into
    // local ids.
    
    int num_pin_refs = srcPatLV.GetNumPinReferences(UTL_PAT_REF_ANY);;
    std::map<int, int> globalRefIdToLocalId;

#if !defined(STAND_ALONE)
    if (num_pin_refs > 0) {
	for(int pin_ref_index = 0; pin_ref_index < num_pin_refs; pin_ref_index++) {
	    int pinRefId = srcPatLV.GetPinReferenceId(UTL_PAT_REF_ANY, pin_ref_index);
	    globalRefIdToLocalId[pinRefId] = pin_ref_index;
	}
    }
#endif

    if (trigUsedBits.LargestDefined() >= 0) {
	std::map<int, int> gtolmap;
	ConvertPinReferenceIds(trigUsedBits, trigused, gtolmap);
    }

    if (resyncUsedBits.LargestDefined() >=0) {
	std::map<int, int> gtolmap;
	ConvertPinReferenceIds(resyncUsedBits, resyncused, gtolmap);
    }

    if (startUsedBits.LargestDefined() >= 0) {
	ConvertPinReferenceIds(startUsedBits, startused, globalRefIdToLocalId);
    }
    if (nextUsedBits.LargestDefined() >= 0) {
	ConvertPinReferenceIds(nextUsedBits, nextused, globalRefIdToLocalId);
	
    }
    if (holdUsedBits.LargestDefined() >= 0) {
	ConvertPinReferenceIds(holdUsedBits, holdused, globalRefIdToLocalId);
	
    }
    if (alignUsedBits.LargestDefined() >= 0) {
	ConvertPinReferenceIds(alignUsedBits, alignused, globalRefIdToLocalId);
    }


    value = parser->Value();
    if (label_name != NULL)
	labelname = label_name;
    labeloffset = label_offset;
}



UTLPatternMicroInstrData& UTLPatternMicroInstrData::
operator=(const UTLPatternMicroInstrData& ot)
{
    instr = ot.GetInstr();
    pinRefInstrs = ot.GetPinReferenceInstrs();
    trigused = ot.GetTrigUsed();
    resyncused = ot.GetResyncUsed();
    startused = ot.GetStartUsed();
    nextused = ot.GetNextUsed();
    holdused = ot.GetHoldUsed();
    alignused = ot.GetAlignUsed();

    value = ot.GetOperand();
    sendPipeline = ot.sendPipeline;
    matchPipeline = ot.matchPipeline;
    if (ot.labelname.c_str() != NULL)
	labelname = ot.labelname;
    labeloffset = ot.labeloffset;
    return *this;
}

bool UTLPatternMicroInstrData::
operator==(const UTLPatternMicroInstrData& ot) const
{
    return (instr == ot.instr && value == ot.value && sendPipeline == ot.sendPipeline && matchPipeline == ot.matchPipeline && pinRefInstrs == ot.pinRefInstrs && trigused == ot.trigused &&
	    resyncused == ot.resyncused && startused == ot.startused && nextused == ot.nextused && holdused == ot.holdused && alignused == ot.alignused && labelname == ot.labelname &&
	    labeloffset == ot.labeloffset);
}

bool UTLPatternMicroInstrData::
operator<(const UTLPatternMicroInstrData& ot) const
{
    bool lessthan = true;
    unsigned32 combined_inst = instr;
    unsigned32 combined_ot_inst = ot.instr;
    if (combined_inst == combined_ot_inst) {
	if (value == ot.value) {
	    if (pinRefInstrs == ot.pinRefInstrs) {
		if (labelname == ot.labelname)
		    lessthan = (labeloffset < ot.labeloffset);
		else
		    lessthan = (labelname < ot.labelname);
	    }
	    else
		lessthan = (pinRefInstrs < ot.pinRefInstrs);
	}
	else
	    lessthan = (value < ot.value);
    }
    else 
	lessthan = (combined_inst < combined_ot_inst);
    
    return lessthan;
}


UTLPatternMicroInstrData::
~UTLPatternMicroInstrData()	
{
}

void UTLPatternMicroInstrData::
Clear()
{
    instr = 0;
    pinRefInstrs = 0;
    value = 0;
    sendPipeline = false;
    matchPipeline = false;
    trigused.clear();
    resyncused.clear();
    startused.clear();
    nextused.clear();
    holdused.clear();
    alignused.clear();
    labeloffset = 0;
}



unsigned int  UTLPatternMicroInstrData::
GetInstr() const
{
    return instr;
}


unsigned int UTLPatternMicroInstrData::
GetPinReferenceInstrs() const
{
    return pinRefInstrs;
}

unsigned int UTLPatternMicroInstrData::
GetOperand() const
{
    return value;
}

const std::set<int>& UTLPatternMicroInstrData::
GetNextUsed() const
{
    return nextused;
}

const std::set<int>& UTLPatternMicroInstrData::
GetHoldUsed() const
{
    return holdused;
}

const std::set<int>& UTLPatternMicroInstrData::
GetAlignUsed() const
{
    return alignused;
}

const std::set<int>& UTLPatternMicroInstrData::
GetStartUsed() const
{
    return startused;
}

const std::set<int>& UTLPatternMicroInstrData::
GetTrigUsed() const
{
    return trigused;
}

const std::set<int>& UTLPatternMicroInstrData::
GetResyncUsed() const
{
    return resyncused;
}

bool UTLPatternMicroInstrData::
IsNOP() const
{
    return (instr == 0 && pinRefInstrs == 0);
}

bool UTLPatternMicroInstrData::
ContainsSendPipeline() const
{
    return sendPipeline;
}

bool UTLPatternMicroInstrData::
ContainsMatchPipeline() const
{
    return matchPipeline;
}

bool UTLPatternMicroInstrData::
IsCategoryOther() const
{
    // return true if not NOP, or RPT and some other instr is valid.
    return  ((instr != 0 && ((instr& UTL_GENERIC_REPEAT) == 0)) || pinRefInstrs != 0);
}



bool UTLPatternMicroInstrData::
IsRptOnly() const
{
    return((instr == UTL_GENERIC_REPEAT) && (pinRefInstrs == 0));
}

bool UTLPatternMicroInstrData::
IsRptWithOther() const
{
     unsigned32 type1 = (instr & UTL_GENERIC_TYPE1_MASK);
    return ((type1 == UTL_GENERIC_REPEAT) && (instr != type1 || pinRefInstrs != 0));
}


std::string UTLPatternMicroInstrData::
GetType1Str() const
{

    std::string retstr;

    if (instr != 0) {
	unsigned32 type1 = (instr & UTL_GENERIC_TYPE1_MASK);
	switch(type1) {
	case UTL_GENERIC_COND:
	    retstr ="COND ";
	    switch(value) {
	    case UTL_COND_F1: retstr +="F1";	break;
	    case UTL_COND_F2: retstr +="F2";	break;
	    case UTL_COND_F3: retstr +="F3";	break;
	    case UTL_COND_NOT_F1: retstr +="!F1";	break;
	    case UTL_COND_NOT_F2: retstr +="F2";	break;
	    case UTL_COND_NOT_F3: retstr +="F3";	break;
	    case UTL_COND_NZCA: retstr +="NZCA"; break;
	    case UTL_COND_NZCB: retstr +="NZCB"; break;
	    case UTL_COND_NZCC: retstr +="NZCC"; break;
	    case UTL_COND_NZCD: retstr +="NZCD"; break;
	    case UTL_COND_PASS: retstr +="PASS"; break;
	    case UTL_COND_FAIL: retstr +="FAIL"; break;
	    case UTL_COND_SEQF: retstr +="SEQF"; break;
	    case UTL_COND_USBF: retstr +="USBF"; break;
	    case UTL_COND_GF: retstr +="GF"; break;
	    case UTL_COND_ARMED: retstr += "ARMED"; break;
	    case UTL_COND_ARM_READY: retstr += "ARM_READY"; break;
	    case UTL_COND_NOT_ARMED: retstr += "!ARMED"; break;
	    case UTL_COND_NOT_ARM_READY: retstr += "!ARM_READY"; break;
	    
	    }
	    break;

	case UTL_GENERIC_ARM:
	    retstr ="ARM ";
	    switch(value) {
	    case UTL_GENERIC_ARM_DDR3_DQS_WL: retstr +="DDR3_DQS_WL"; break;
	    case UTL_GENERIC_ARM_LPDDR3_DQS_WL: retstr += "LPDDR3_DQS_WL"; break;
	    case UTL_GENERIC_ARM_LPDDR3_CA_TR: retstr += "LPDDR3_CA_TR"; break;
	    }
	    break;

	case UTL_GENERIC_JUMP_SUB:
	case UTL_GENERIC_COND_JUMP_SUB:
	case UTL_GENERIC_JUMP:
	case UTL_GENERIC_COND_JUMP: {

	    switch(type1) {
	    case UTL_GENERIC_JUMP_SUB:  retstr ="JSR "; break;
	    case UTL_GENERIC_COND_JUMP_SUB:  retstr ="CJSR "; break;
	    case UTL_GENERIC_JUMP:  retstr ="JMP "; break;
	    case UTL_GENERIC_COND_JUMP: retstr ="CJMP "; break;
	    }
	    if (labelname.empty() == false)
		retstr += labelname;
	    else 
		retstr +=". ";
	    if (labeloffset != 0) {
		if (labeloffset > 0)
		    retstr += "+";
		char laboffset[32];
		sprintf(laboffset,"%d", labeloffset);
		retstr += labeloffset;
	    }
	}
	break;

	case UTL_GENERIC_END_LOOPA: retstr ="ENDLOOPA";   break;
	case UTL_GENERIC_END_LOOPB: retstr ="ENDLOOPB";   break; 
	case UTL_GENERIC_END_LOOPC: retstr ="ENDLOOPC";   break;
	case UTL_GENERIC_END_LOOPD: retstr ="ENDLOOPD";   break;
	case UTL_GENERIC_END_LOOPE: retstr ="ENDLOOPE";   break;
	case UTL_GENERIC_END_LOOPF: retstr ="ENDLOOPF";   break;
	case UTL_GENERIC_END_LOOPG: retstr ="ENDLOOPG";   break;
	case UTL_GENERIC_END_LOOPH: retstr ="ENDLOOPH";   break;

        case UTL_GENERIC_SINGLE_PASS_MATCH:  retstr ="SPMATCH";  break;

	case UTL_GENERIC_SELECT:
	case UTL_GENERIC_REPEAT:
	case UTL_GENERIC_START_LOOPA:
	case UTL_GENERIC_START_LOOPB:
	case UTL_GENERIC_START_LOOPC:
	case UTL_GENERIC_START_LOOPD:
	case UTL_GENERIC_START_LOOPE:
	case UTL_GENERIC_START_LOOPF:
	case UTL_GENERIC_START_LOOPG:
	case UTL_GENERIC_START_LOOPH:
	case UTL_GENERIC_LOAD_COUNTERA:
	case UTL_GENERIC_LOAD_COUNTERB:
	case UTL_GENERIC_LOAD_COUNTERC:
	case UTL_GENERIC_LOAD_COUNTERD:
	case UTL_GENERIC_MATCH_VECTOR: {
	    
	    switch (type1) {
	    case UTL_GENERIC_SELECT:    retstr = "SELECT "; break;
	    case UTL_GENERIC_REPEAT:    retstr ="RPT ";  break;
	    case UTL_GENERIC_START_LOOPA:  retstr ="LOOPA "; break;
	    case UTL_GENERIC_START_LOOPB:  retstr ="LOOPB "; break;
	    case UTL_GENERIC_START_LOOPC:  retstr ="LOOPC "; break;
	    case UTL_GENERIC_START_LOOPD:  retstr ="LOOPD "; break;
	    case UTL_GENERIC_START_LOOPE:  retstr ="LOOPE "; break;
	    case UTL_GENERIC_START_LOOPF:  retstr ="LOOPF "; break;
	    case UTL_GENERIC_START_LOOPG:  retstr ="LOOPG "; break;
	    case UTL_GENERIC_START_LOOPH:  retstr ="LOOPH "; break;
	    case UTL_GENERIC_LOAD_COUNTERA: retstr ="LCA ";  break;
	    case UTL_GENERIC_LOAD_COUNTERB: retstr ="LCB ";  break;
	    case UTL_GENERIC_LOAD_COUNTERC: retstr ="LCC ";  break;
	    case UTL_GENERIC_LOAD_COUNTERD: retstr ="LCD ";  break;
	    case UTL_GENERIC_MATCH_VECTOR: retstr ="MATCHVECTOR "; break;
	    }
	    
	    char valuestr[32];
	    sprintf(valuestr, "%d",value);
	    retstr += valuestr;
	}
	break;

	case UTL_GENERIC_STOP_IDLE:  retstr ="STOP_IDLE";   break;
	case UTL_GENERIC_STOP_FAIL:  retstr ="STOP_FAIL";   break;
	case UTL_GENERIC_REPEAT_CPU: retstr ="RPT_CPU";     break;
	case UTL_GENERIC_START_LOOP_CPU: retstr ="LOOP_CPU";   break;
	case UTL_GENERIC_END_LOOP_CPU:   retstr ="ENDLOOP_CPU";  break;
	case UTL_GENERIC_RET_SUB: retstr ="RET"; break;
	case UTL_GENERIC_COND_RET_SUB:
		retstr ="CRET";
		switch(value) {
		case UTL_COND_USBF: retstr +="USBF"; break;
		}
		break;

	case UTL_GENERIC_JUMP_SUB_INDIRECT:  retstr ="JSRI";  break;
	case UTL_GENERIC_COND_JUMP_SUB_INDIRECT:   retstr ="CJSRI"; break;
	case UTL_GENERIC_STOP_KEEP_ALIVE: retstr ="STOP_KA"; break;

	case UTL_GENERIC_END_CLOOPA:
	case UTL_GENERIC_END_CLOOPB:
	case UTL_GENERIC_END_CLOOPC:
	case UTL_GENERIC_END_CLOOPD:
	case UTL_GENERIC_END_CLOOPE:
	case UTL_GENERIC_END_CLOOPF:
	case UTL_GENERIC_END_CLOOPG:
	case UTL_GENERIC_END_CLOOPH:
		switch(type1) {
		case UTL_GENERIC_END_CLOOPA: retstr ="CENDLOOPA ";	break;
		case UTL_GENERIC_END_CLOOPB: retstr ="CENDLOOPB ";	break;
		case UTL_GENERIC_END_CLOOPC: retstr ="CENDLOOPC ";	break;
		case UTL_GENERIC_END_CLOOPD: retstr ="CENDLOOPD ";	break;
		case UTL_GENERIC_END_CLOOPE: retstr ="CENDLOOPE ";	break;
		case UTL_GENERIC_END_CLOOPF: retstr ="CENDLOOPF ";	break;
		case UTL_GENERIC_END_CLOOPG: retstr ="CENDLOOPG ";	break;
		case UTL_GENERIC_END_CLOOPH: retstr ="CENDLOOPH ";	break;
		}

		switch(value) {
		case UTL_COND_F1: retstr +="F1";	break;
		case UTL_COND_F2: retstr +="F2";	break;
		case UTL_COND_F3: retstr +="F3";	break;
		case UTL_COND_NOT_F1: retstr +="!F1";	break;
		case UTL_COND_NOT_F2: retstr +="F2";	break;
		case UTL_COND_NOT_F3: retstr +="F3";	break;
		case UTL_COND_NZCA: retstr +="NZCA"; break;
		case UTL_COND_NZCB: retstr +="NZCB"; break;
		case UTL_COND_NZCC: retstr +="NZCC"; break;
		case UTL_COND_NZCD: retstr +="NZCD"; break;
		case UTL_COND_PASS: retstr +="PASS"; break;
		case UTL_COND_FAIL: retstr +="FAIL"; break;
		case UTL_COND_SEQF: retstr +="SEQF"; break;
		case UTL_COND_GF: retstr +="GF"; break;
		case UTL_COND_ARMED: retstr +="ARMED"; break;
		case UTL_COND_NOT_ARMED: retstr +="!ARMED"; break;
		case UTL_COND_ARM_READY: retstr +="ARM_READY"; break;
		case UTL_COND_NOT_ARM_READY: retstr +="!ARM_READY"; break;
		case UTL_COND_USBF: retstr +="USBF"; break;
		}
		break;

	case UTL_GENERIC_START_CLOOPA:
	case UTL_GENERIC_START_CLOOPB:
	case UTL_GENERIC_START_CLOOPC:
	case UTL_GENERIC_START_CLOOPD:
	case UTL_GENERIC_START_CLOOPE:
	case UTL_GENERIC_START_CLOOPF:
	case UTL_GENERIC_START_CLOOPG:
	case UTL_GENERIC_START_CLOOPH: {
	    switch (type1) {
	    case UTL_GENERIC_START_CLOOPA:  retstr ="CLOOPA "; break;
	    case UTL_GENERIC_START_CLOOPB:  retstr ="CLOOPB "; break;
	    case UTL_GENERIC_START_CLOOPC:  retstr ="CLOOPC "; break;
	    case UTL_GENERIC_START_CLOOPD:  retstr ="CLOOPD "; break;
	    case UTL_GENERIC_START_CLOOPE:  retstr ="CLOOPE "; break;
	    case UTL_GENERIC_START_CLOOPF:  retstr ="CLOOPF "; break;
	    case UTL_GENERIC_START_CLOOPG:  retstr ="CLOOPG "; break;
	    case UTL_GENERIC_START_CLOOPH:  retstr ="CLOOPH "; break;
	    }
	    
	    char valuestr[32];
	    sprintf(valuestr, "%d",value);
	    retstr += valuestr;
		
	}
	break;
	}
    }

    return  retstr;
}

std::string UTLPatternMicroInstrData::
GetType2Str() const
{
    std::string retstr;

    unsigned int type2 = (instr & UTL_GENERIC_TYPE2_MASK);
    if ((type2 & UTL_GENERIC_DCA) == UTL_GENERIC_DCA)
	retstr += "CA--";
    if ((type2 & UTL_GENERIC_DCB) == UTL_GENERIC_DCB) {
	if (retstr.empty() == false) retstr += ", ";
	retstr += "CB--";
    }
    if ((type2 & UTL_GENERIC_DCC) == UTL_GENERIC_DCC) {
	if (retstr.empty() == false) retstr += ", ";
	retstr += "CC--";
    }
    if ((type2 & UTL_GENERIC_DCD) == UTL_GENERIC_DCD) {
	if (retstr.empty() == false) retstr += ", ";
	retstr += "CD--";
    }
    if ((type2 & UTL_GENERIC_FAIL_ENABLED) == UTL_GENERIC_FAIL_ENABLED) {
	if (retstr.empty() == false) retstr += ", ";
	retstr += "FAIL_ON";
    }
    if ((type2 & UTL_GENERIC_FAIL_DISABLED) == UTL_GENERIC_FAIL_DISABLED) {
	if (retstr.empty() == false) retstr += ", ";
	retstr += "FAIL_OFF";
    }
    if ((type2 & UTL_GENERIC_TEST_COUNT_ENABLE) == UTL_GENERIC_TEST_COUNT_ENABLE) {
	if (retstr.empty() == false) retstr += ", ";
	retstr += "TC_ON";
    }
    if ((type2 & UTL_GENERIC_TEST_COUNT_DISABLE) == UTL_GENERIC_TEST_COUNT_DISABLE) {
	if (retstr.empty() == false) retstr += ", ";
	retstr += "TC_OFF";
    }
    if ((type2 & UTL_GENERIC_FAIL_SEQF) == UTL_GENERIC_FAIL_SEQF) {
	if (retstr.empty() == false) retstr += ", ";
	retstr += "FAIL_SEQF";
    }

    if ((type2 & (UTL_GENERIC_FLAG | UTL_GENERIC_RESET_FLAG )) >0) {
	if ((value & UTL_GENERIC_FLAG_MASK) > 0) {
	    if (retstr.empty() == false) retstr += ", ";
	    retstr += "SETFLAG(";
	    if ((value & UTL_GENERIC_FLAG_F1) == UTL_GENERIC_FLAG_F1)
		retstr += "F1";
	    if ((value & UTL_GENERIC_FLAG_F2) == UTL_GENERIC_FLAG_F2)
		retstr += "F2";
	    if ((value & UTL_GENERIC_FLAG_F3) == UTL_GENERIC_FLAG_F3)
		retstr += "F3";
	    if ((value & UTL_GENERIC_FLAG_CPU) == UTL_GENERIC_FLAG_CPU)
		retstr += "CPU";
	    if ((value & UTL_GENERIC_FLAG_SEQF) == UTL_GENERIC_FLAG_SEQF)
		retstr += "SEQF";
	    if ((value & UTL_GENERIC_FLAG_GF) == UTL_GENERIC_FLAG_GF)
		retstr += "GF";
	    if ((value & UTL_GENERIC_FLAG_USBF) == UTL_GENERIC_FLAG_USBF)
		retstr += "USBF";
	    if ((value & UTL_GENERIC_FLAG_ARMED) == UTL_GENERIC_FLAG_ARMED)
		retstr += "ARMED";
	    if ((value & UTL_GENERIC_FLAG_ARM_BUSY) == UTL_GENERIC_FLAG_ARM_BUSY)
		retstr += "ARM_BUSY";
	    retstr += ")";
	}
	
	if (
	    (((value & UTL_GENERIC_FLAG_F1) == 0) && ((value & (UTL_GENERIC_FLAG_F1 <<1)) == UTL_GENERIC_FLAG_F1<<1)) || 
	    (((value & UTL_GENERIC_FLAG_F2) == 0) && ((value & (UTL_GENERIC_FLAG_F2 <<1)) == UTL_GENERIC_FLAG_F2<<1))  || 
	    (((value & UTL_GENERIC_FLAG_F3) == 0) && ((value & (UTL_GENERIC_FLAG_F3 <<1)) == UTL_GENERIC_FLAG_F3<<1)) ||
	    (((value & UTL_GENERIC_FLAG_CPU) == 0) && ((value & (UTL_GENERIC_FLAG_CPU <<1)) == UTL_GENERIC_FLAG_CPU<<1)) || 
	    (((value & UTL_GENERIC_FLAG_SEQF) == 0) && ((value & (UTL_GENERIC_FLAG_SEQF <<1)) == UTL_GENERIC_FLAG_SEQF<<1)) || 
	    (((value & UTL_GENERIC_FLAG_USBF) == 0) && ((value & (UTL_GENERIC_FLAG_USBF <<1)) == UTL_GENERIC_FLAG_USBF<<1))  ||
	    (((value & UTL_GENERIC_FLAG_ARMED) == 0) && ((value & (UTL_GENERIC_FLAG_ARMED <<1)) == UTL_GENERIC_FLAG_ARMED<<1)) ||
	    (((value & UTL_GENERIC_FLAG_ARM_BUSY) == 0) && ((value & (UTL_GENERIC_FLAG_ARM_BUSY <<1)) == UTL_GENERIC_FLAG_ARM_BUSY<<1)) ||
	    (((value & UTL_GENERIC_FLAG_GF) == 0) && ((value & (UTL_GENERIC_FLAG_GF <<1)) == UTL_GENERIC_FLAG_GF<<1))
	    ) {
	    
	    if (retstr.empty() == false) retstr += ", ";
	    retstr += "RESETFLAG(";
	    if (value & (UTL_GENERIC_FLAG_F1 <<1))
		retstr += "F1";
	    if (value & (UTL_GENERIC_FLAG_F2 <<1))
		retstr += "F2";
	    if (value & (UTL_GENERIC_FLAG_F3 <<1))
		retstr += "F3";
	    if (value & (UTL_GENERIC_FLAG_CPU <<1))
		retstr += "CPU";
	    if (value & (UTL_GENERIC_FLAG_SEQF <<1))
		retstr += "SEQF";
	    if (value & (UTL_GENERIC_FLAG_GF <<1))
		retstr += "GF";
	    if (value & (UTL_GENERIC_FLAG_USBF <<1))
		retstr += "USBF";
	    if (value & (UTL_GENERIC_FLAG_ARMED <<1))
		retstr += "ARMED";
	    if (value & (UTL_GENERIC_FLAG_ARM_BUSY <<1))
		retstr += "ARM_BUSY";
	    retstr += ")";
	}
    }
    
    return  retstr;
}


std::string UTLPatternMicroInstrData::
GetPinReferenceStr() const
{
    std::string retstr;
    
    int segment = 0;
    boolean start_used = (startused.size() > 0);
    boolean next_used = (nextused.size() > 0);
    boolean hold_used = (holdused.size() > 0);
    boolean align_used = (alignused.size() >0);
    boolean trig_used = (trigused.size() >=0);
    boolean resync_used = (resyncused.size() >=0);  

    if (start_used == false && next_used == false && hold_used == false && align_used == false && trig_used == false && resync_used == false) 
	return retstr;
    
  int string_size = 0;
  // loop through each refrence type and get the instructions for that type.
  for (int ref_type = 0; ref_type < 6; ref_type++)  {

      if ((ref_type == 0 ) && start_used == FALSE) continue;
      if ((ref_type == 1 ) && next_used == FALSE) continue;
      if ((ref_type == 2 ) && hold_used == FALSE) continue;
      if ((ref_type == 3 ) && align_used == FALSE) continue;
      if ((ref_type == 4 ) && trig_used == FALSE) continue;
      if ((ref_type == 5 ) && resync_used == FALSE) continue;
      
      int maxdspid = -1;
      const std::set<int>* bset = NULL;
      std::string nameStr;
      switch(ref_type) {
      case 0: bset = &startused; nameStr = "START "; break;
      case 1: bset = &nextused; nameStr = "NEXT ";  break;
      case 2: bset = &holdused; nameStr = "HOLD "; break;
      case 3: bset = &alignused; nameStr = "ALIGN "; break;
      case 4: bset = &trigused; nameStr = "TRIG "; break;
      case 5: bset = &resyncused; nameStr = "RESYNC "; break;
      }

      std::set<int>::iterator bsetIter;
      for (bsetIter = bset->begin(); bsetIter != bset->end(); bsetIter++) {
	  if (retstr.empty() == false) retstr += ", ";
	  retstr += nameStr;

	  int dspid = *bsetIter;
	  if (ref_type < 4) {
	      PinReferenceId pinrefid(dspid);
	      const char* pinref_name = pinrefid.GetName();
	      retstr += pinref_name;
	  }
	  else {
	      TriggerRefId syncrefid(dspid);
	      const char* trig_name = syncrefid.GetName();
	      retstr += trig_name;	  
	  }
      }
  }

  return retstr;
}



std::string UTLPatternMicroInstrData::
GetInstStr() const
{
    std::string instr_str;
    std::string type1_str = GetType1Str();
    if (type1_str.empty() == false)
	instr_str = type1_str;

    std::string type2_str = GetType2Str();
    if (type2_str.empty() == false) {
	if (instr_str.empty() == true)
	    instr_str = type2_str;
	else {
	    instr_str += ", ";
	    instr_str += type2_str;
	}
    }
	
    std::string pin_ref_instr_str = GetPinReferenceStr();
    if (pin_ref_instr_str.empty() == false) {
	if (instr_str.empty() == true)
	    instr_str = pin_ref_instr_str;
	else {
	    instr_str += ", ";
	    instr_str += pin_ref_instr_str;
	}
    }

    return instr_str;
}

	
void  UTLPatternMicroInstrData::
DebugDump() const
{
    if (instr != 0) {
	unsigned32 type1 = (instr & UTL_GENERIC_TYPE1_MASK);
	std::string type1_str =  GetType1Str();
	printf("Type1 Inst = %s \n", type1_str.c_str());
    }

    bool contains_type2 = ((instr & ~UTL_GENERIC_TYPE1_MASK) != 0);
    if (contains_type2) {
	printf("Type2 Inst = ");
	unsigned int type2 = (instr & UTL_GENERIC_TYPE2_MASK);
	if ((type2 & UTL_GENERIC_DCA) == UTL_GENERIC_DCA)
	    printf ("CA--, ");
	if ((type2 & UTL_GENERIC_DCB) == UTL_GENERIC_DCB)
	    printf ("CB--, ");
	if ((type2 & UTL_GENERIC_DCC) == UTL_GENERIC_DCC)
	    printf ("CC--, ");
	if ((type2 & UTL_GENERIC_DCD) == UTL_GENERIC_DCD)
	    printf ("CD--, ");
	if ((type2 & UTL_GENERIC_FAIL_ENABLED) == UTL_GENERIC_FAIL_ENABLED)
	    printf ("FAIL_ON, ");
	if ((type2 & UTL_GENERIC_FAIL_DISABLED) == UTL_GENERIC_FAIL_DISABLED)
	    printf ("FAIL_OFF, ");
	if ((type2 & UTL_GENERIC_TEST_COUNT_ENABLE) == UTL_GENERIC_TEST_COUNT_ENABLE)
	    printf ("TC_ON, ");
	if ((type2 & UTL_GENERIC_TEST_COUNT_DISABLE) == UTL_GENERIC_TEST_COUNT_DISABLE)
	    printf ("TC_OFF, ");
	if ((type2 & UTL_GENERIC_FAIL_SEQF) == UTL_GENERIC_FAIL_SEQF)
	    printf ("FAIL_SEQF, ");

	if ((type2 & UTL_GENERIC_FLAG) == UTL_GENERIC_FLAG) {
	    if ((value & (UTL_GENERIC_FLAG_F1 < 1)) || (value & (UTL_GENERIC_FLAG_F2 < 1)) || (value & (UTL_GENERIC_FLAG_F3 < 1)) ||
	    		(value & (UTL_GENERIC_FLAG_CPU < 1)) || (value & (UTL_GENERIC_FLAG_SEQF < 1)) || (value & (UTL_GENERIC_FLAG_USBF < 1)) ||
	    		(value & (UTL_GENERIC_FLAG_GF < 1))) {
		printf ("SETFLAG(");
		if (value & (UTL_GENERIC_FLAG_F1))
		    printf ("F1, ");
		if (value & (UTL_GENERIC_FLAG_F2))
		    printf ("F2, ");
		if (value & (UTL_GENERIC_FLAG_F3))
		    printf ("F3, ");
		if (value & (UTL_GENERIC_FLAG_CPU))
		    printf ("CPU, ");
		if (value & (UTL_GENERIC_FLAG_SEQF))
		    printf ("SEQF, ");
		if (value & (UTL_GENERIC_FLAG_GF))
		    printf ("GF, ");
		if (value & (UTL_GENERIC_FLAG_USBF))
		    printf ("USBF, ");
	    printf ("), ");
	    }
	    if ((value & (UTL_GENERIC_FLAG_F1)) || (value & (UTL_GENERIC_FLAG_F2)) || (value & (UTL_GENERIC_FLAG_F3)) ||
	    		(value & (UTL_GENERIC_FLAG_CPU)) || (value & (UTL_GENERIC_FLAG_SEQF)) || (value & (UTL_GENERIC_FLAG_USBF)) ||
	    		(value & (UTL_GENERIC_FLAG_GF))) {
		
		printf (", ");
		printf ("RESETFLAG(");
		if (value & (UTL_GENERIC_FLAG_F1))
		    printf ("F1, ");
		if (value & (UTL_GENERIC_FLAG_F2))
		    printf ("F2, ");
		if (value & (UTL_GENERIC_FLAG_F3))
		    printf ("F3, ");
		if (value & (UTL_GENERIC_FLAG_CPU))
		    printf ("CPU, ");
		if (value & (UTL_GENERIC_FLAG_SEQF))
		    printf ("SEQF, ");
		if (value & (UTL_GENERIC_FLAG_GF))
		    printf ("GF, ");
		if (value & (UTL_GENERIC_FLAG_USBF))
		    printf ("USBF, ");
		printf (") ");
	    }
	}
	printf ("\n");
    }

   
    if (pinRefInstrs != 0) {
	printf("PinReference Inst = ");
	int pin_ref_instr = GetPinReferenceInstrs();
	if (pin_ref_instr & UTL_GENERIC_TRIG)
	    printf("EVTRIG,");
	if (pin_ref_instr & UTL_GENERIC_RESYNC)
	    printf("EVINIT,");
	if (pin_ref_instr & UTL_GENERIC_START)
	    printf("START,");
	if (pin_ref_instr & UTL_GENERIC_NEXT) 
	    printf("NEXT,");
	if (pin_ref_instr & UTL_GENERIC_HOLD) 
	    printf("HOLD,");
	if (pin_ref_instr & UTL_GENERIC_ALIGN) 
	    printf("ALIGN,");
	printf ("\n");
    }
}
    


/// @par
/// This method return number of labels in the source pattern.
/// Returns 0, for invalid source pattern.
bool UTLSrcPatVarSupport::
ContainsLabels() const
{
    int num_labels = 0;
    PatternLV* srcLV = UTLSupportGetPatternLV(GetID());
    if (srcLV != NULL) 
	num_labels = srcLV->GetNumLabels(); 
    return (num_labels > 0);

}

/// @par
bool UTLSrcPatVarSupport::
ContainsNonRptInstructions() const
{
  int num_micro_insts = 0; 
    PatternLV* srcLV = UTLSupportGetPatternLV(GetID());
    if (srcLV != NULL) {
	const MicroInstTable* micro_table = srcLV->GetMicroInstTable();
	if (micro_table != NULL)
	    num_micro_insts = micro_table->GetNumMicroInst();
    }
    return (num_micro_insts > 0);
}


const char* UTLSrcPatVarSupport::
GetLabel(int vector_offset, int label_index) const
{
    const char* label_name = NULL;
    PatternLV* srcLV = UTLSupportGetPatternLV(GetID());
    if (srcLV != NULL) 
	label_name = srcLV->GetLabel(vector_offset, label_index);
    return label_name;
}

int UTLSrcPatVarSupport::
GetNumLabels(int vector_offset) const
{
    PatternLV* srcLV = UTLSupportGetPatternLV(GetID());
    int numOccurrance = 0;
    if (srcLV != NULL)
    	numOccurrance = srcLV->GetNumLabels(vector_offset);
    return numOccurrance;
}

int UTLSrcPatVarSupport::
GetNumMicroInstrRefs() const
{
    int NumRefs = 0;
#if !defined(STAND_ALONE)

    PatternLV* srcLV = UTLSupportGetPatternLV(GetID());
    if (srcLV != NULL) {
	const MicroInstRefTable *RefTable = (const MicroInstRefTable *)srcLV->GetMicroInstRefTable();
	if (RefTable != NULL) {
	    int num_refs = RefTable -> NumReferences ();
	    for (int ref_index = 0; ref_index < num_refs; ref_index++) {
		PatternLV* plv = NULL;
		int addr = -1;
		int ref_type = -1;
		int resolved_addr = -1;
		int ref_status = -1;
		char* refname = NULL;
		const char* ref_name = NULL;
		bool status = RefTable->GetReferenceData(ref_index, ref_name, addr, ref_type, plv, resolved_addr, ref_status);
		if (ref_type == EVi_RefJmp || ref_type == EVi_RefJsr || ref_type == EVi_RefLoopCPU || ref_type == EVi_RefEndLoopCPU)
		    NumRefs++;
	    }
	}
    }

#endif // !defined(STAND_ALONE)

    return NumRefs;
}

//--------------------------------------------------------------------------------
// Returns data from Reference Table.
//--------------------------------------------------------------------------------
UTLSrcPatVarSupport UTLSrcPatVarSupport::
GetMicroInstrRef(int ref_index, const char* &refname, int& addr, int& resolved_addr, UTL_MicroRefType& ref_type)
{
  UTLSrcPatVarSupport resolved_pat;

#if !defined(STAND_ALONE)

  PatternLV* srcLV = UTLSupportGetPatternLV(GetID());
  if (srcLV != NULL) {
      const MicroInstRefTable *RefTable = (const MicroInstRefTable *)srcLV->GetMicroInstRefTable();
      if (RefTable != NULL) {
          PatternLV* plv = NULL;
          int target_index = 0;
          int num_refs = RefTable -> NumReferences ();
          for (int rindex = 0; rindex < num_refs; rindex++) {
              int reftype =0;
	      int ref_status=0;
              const char* ref_name = NULL;
              bool status = RefTable->GetReferenceData(rindex, ref_name, addr, reftype, plv, resolved_addr, ref_status);
              if (reftype == EVi_RefJmp || reftype == EVi_RefJsr || reftype == EVi_RefEndLoopCPU) {
                  if (ref_index == target_index) {
                      if (status == 0 && plv != NULL) {
                          resolved_pat = UTLSrcPatVarSupport(plv->GetPatternLVID());
                          if (reftype == EVi_RefJmp)
                              ref_type = UTL_MICRO_REF_JMP;
                          else if (reftype == EVi_RefJsr)
                              ref_type = UTL_MICRO_REF_JSR;
                          else if (reftype == EVi_RefEndLoopCPU)
                              ref_type = UTL_MICRO_REF_ENDLOOP_CPU;
                          refname = ref_name;
                          return resolved_pat;
                      }
                  }
                  else
                      target_index++;
              }
          }
      }
  }
#endif // !defined(STAND_ALONE)
  return resolved_pat;
}


/// @par
/// returns string which contains the micro-instruction for the specified vector. The
/// string will be empty if the vector does not contain a micro-instruction.
std::string UTLSrcPatVarSupport::
GetMicroInstr(int srcOffset) const
{
  PatternLV* srcLV = UTLSupportGetPatternLV(GetID());
  std::string microInst;
  if (srcLV != NULL)
      microInst = srcLV->GetMicroInst (srcOffset);

  return microInst;
}



//*****************************************************************************
// Class UTLPatSelectSupport
//*****************************************************************************
UTLPatSelectSupport::UTLPatSelectSupport() : UTLBaseWrapper(UTLBaseWrapper::PATTERN_SELECT_ID)
{

}
UTLPatSelectSupport::UTLPatSelectSupport(unsigned int id) : UTLBaseWrapper(UTLBaseWrapper::PATTERN_SELECT_ID, id)
{
}

UTLPatSelectSupport::UTLPatSelectSupport(const UTLPatSelectSupport &ot) : UTLBaseWrapper(UTLBaseWrapper::PATTERN_SELECT_ID, ot.GetID())
{
}

UTLPatSelectSupport::~UTLPatSelectSupport()
{
}

UTLPatSelectSupport &UTLPatSelectSupport::operator=(const UTLPatSelectSupport &ot)
{
	SetID(ot.GetID());
	return (*this);
}

// Return the pattern select value of the specified pin. If this is called on a
// pin that is not part of the object the method will return UTL::InvalidPatSel.
UTL::PatSelField UTLPatSelectSupport::GetPatternSelect(int pin) const
{
	EVP_PSELId pselid(GetID(), EVP_ID_PSelID);
	if ( pselid.Valid() && (pin >= 0) ) {
		return pselid.GetData(pin);
	} else {
		return UTL::InvalidPatSel;
	}
}

// Return the PSelId index if successful, otherwise, return -1.
int UTLPatSelectSupport::GetPatSelIdIndex() const
{
	EVP_PSELId pselid(GetID(), EVP_ID_PSelID);
	if ( pselid.Valid() ) {
		return pselid.GetIdIndex();
	} else {
		return -1;
	}
}

//*****************************************************************************
// Class UTLDirIdSupport
//*****************************************************************************
UTLDirIdSupport::UTLDirIdSupport() : UTLBaseWrapper(UTLBaseWrapper::PATTERN_DIRECTION_ID)
{

}
UTLDirIdSupport::UTLDirIdSupport(unsigned int id) : UTLBaseWrapper(UTLBaseWrapper::PATTERN_DIRECTION_ID, id)
{
}

UTLDirIdSupport::UTLDirIdSupport(const UTLDirIdSupport &ot) : UTLBaseWrapper(UTLBaseWrapper::PATTERN_DIRECTION_ID, ot.GetID())
{
}

UTLDirIdSupport::~UTLDirIdSupport()
{
}

UTLDirIdSupport &UTLDirIdSupport::operator=(const UTLDirIdSupport &ot)
{
	SetID(ot.GetID());
	return (*this);
}

// Return the direction value of the specified pin. If this is called on a
// pin that is not part of the object the method will return -1.
int UTLDirIdSupport::GetDirection(int pin) const
{
	EVP_IdDir dirid(GetID());
	if ( dirid.Valid() && (pin >= 0) ) {
		return dirid.GetData(pin);
	} else {
		return -1;
	}
}

// Return the vector of ints that represent a direction value for each pin 
// contained within this direction id.
std::vector<int> UTLDirIdSupport::GetDirectionData() const
{
    EVP_IdDir dirid(GetID());
    return (dirid.GetData());
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// DomainGWidSupport: General object support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// Default constructor.
/// Useful for creating array of domain gwid support objects.
/// For normal usage, use the UTLDomainGWidSupport with identifier.
UTLDomainGWidSupport::
UTLDomainGWidSupport() :
    UTLBaseWrapper(UTLBaseWrapper::DOMAIN_GWID_ID)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// Creates new domain gwid support object given the identifier.
/// This is the most common way UTLDomainGWidSupport object is created.
UTLDomainGWidSupport::
UTLDomainGWidSupport(unsigned int id) :
    UTLBaseWrapper(UTLBaseWrapper::DOMAIN_GWID_ID, id)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// Copy constructor
UTLDomainGWidSupport::
UTLDomainGWidSupport(const UTLDomainGWidSupport& ot) :
    UTLBaseWrapper(UTLBaseWrapper::DOMAIN_GWID_ID, ot.GetID())
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// Assignment operator
UTLDomainGWidSupport& UTLDomainGWidSupport::
operator=(const UTLDomainGWidSupport& ot)
{
    SetID(ot.GetID());
    return (*this);
}

// ---------------------------------------------------------------------------

/// Destructor
UTLDomainGWidSupport::
~UTLDomainGWidSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// Use UTLGWidSupport for getting more information given the GWid.
/// Returns empty GWids, for invalid DomainGWid support object.
void UTLDomainGWidSupport::
GetGWidIds(const UTLDigitalSlice& digSlice, std::vector<unsigned int>& gwidSupport) const
{
    gwidSupport.clear();
    if (Valid()) {
        EVP_DomainGWID domain_gwid_id(GetID());
        gwidSupport = domain_gwid_id.GetGwids(digSlice);
    }
}

/// This method return the vector of DomainGWidStruct for current DomainGWid.
/// Use UTLGWidSupport for getting more information given the GWid.
/// Returns empty GWids, for invalid DomainGWid support object.
void UTLDomainGWidSupport::
GetGWidIds(std::vector<DomainGWidStruct>& domainGWids) const
{
    domainGWids.clear();
    if (Valid()) {
        EVP_DomainGWID domain_gwid_id(GetID());
        std::vector<unsigned int> domain_gwid_id_data = domain_gwid_id.GetData();
        std::vector<unsigned int>::const_iterator iter = domain_gwid_id_data.begin();
        int num_slices = *iter; ++iter;
        if (num_slices > 0) {
            domainGWids.resize(num_slices);
            for (int slice_index = 0; slice_index < num_slices; ++slice_index) {
                domainGWids[slice_index].digSlice = *iter; ++iter;
                int slice_data_ratio = domainGWids[slice_index].digSlice.GetDataRatio();
                if (slice_data_ratio < 0) break; // out of for loop, due to bad data
                domainGWids[slice_index].gwidSupport = std::vector<unsigned int>(iter, iter + slice_data_ratio);
                iter += slice_data_ratio;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// UTLDomainPatSelIdSupport class - Class for DomainPatSelId model support.
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// Default constructor.
/// Useful for creating array of UTLDomainPatSelIdSupport objects.
/// For normal usage, use the UTLDomainPatSelIdSupport with identifier.
UTLDomainPatSelIdSupport::
UTLDomainPatSelIdSupport() :
    UTLBaseWrapper(UTLBaseWrapper::DOMAIN_PSEL_ID)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// Creates new domain PatSelId support object given the identifier.
/// This is the most common way UTLDomainPatSelIdSupport object is created.
UTLDomainPatSelIdSupport::
UTLDomainPatSelIdSupport(unsigned int id) :
    UTLBaseWrapper(UTLBaseWrapper::DOMAIN_PSEL_ID, id)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// Copy constructor
UTLDomainPatSelIdSupport::
UTLDomainPatSelIdSupport(const UTLDomainPatSelIdSupport& ot) :
    UTLBaseWrapper(UTLBaseWrapper::DOMAIN_PSEL_ID, ot.GetID())
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// Assignment operator
UTLDomainPatSelIdSupport& UTLDomainPatSelIdSupport::
operator=(const UTLDomainPatSelIdSupport& ot)
{
    SetID(ot.GetID());
    return (*this);
}

// ---------------------------------------------------------------------------

/// Destructor
UTLDomainPatSelIdSupport::
~UTLDomainPatSelIdSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// This method return the PatSelId used to build the DomainPatSelId for the given digital slice.
/// Use UTLPatSelectSupport for getting more information given the PatSelId.
/// Returns empty PatSelId, for invalid DomainPatSelId support object.
void UTLDomainPatSelIdSupport::
GetPatSelIds(const UTLDigitalSlice& digSlice, std::vector<unsigned int>& patSelIdSupport) const
{
    patSelIdSupport.clear();
    if (Valid()) {
        EVP_DomainPSelId domain_psel_id(GetID());
        patSelIdSupport = domain_psel_id.GetPSelIds(digSlice);
    }
}

// ---------------------------------------------------------------------------

/// This method return the vector of DomainPatSelIdStruct for current DomainPatSelId.
/// Use UTLPatSelectSupport for getting more information given the PatSelId.
/// Returns empty PatSelId, for invalid DomainPatSelId support object.
void UTLDomainPatSelIdSupport::
GetPatSelIds(std::vector<DomainPatSelIdStruct>& domainPatSelIds) const
{
    domainPatSelIds.clear();
    if (Valid()) {
        EVP_DomainPSelId domain_psel_id(GetID());
        std::vector<unsigned int> domain_psel_id_data = domain_psel_id.GetData();
        std::vector<unsigned int>::const_iterator iter = domain_psel_id_data.begin();
        int num_slices = *iter; ++iter;
        if (num_slices > 0) {
            domainPatSelIds.resize(num_slices);
            for (int slice_index = 0; slice_index < num_slices; ++slice_index) {
                domainPatSelIds[slice_index].digSlice = *iter; ++iter;
                int slice_data_ratio = domainPatSelIds[slice_index].digSlice.GetDataRatio();
                if (slice_data_ratio < 0) break; // out of for loop, due to bad data
                domainPatSelIds[slice_index].patSelIdSupport = std::vector<unsigned int>(iter, iter + slice_data_ratio);
                iter += slice_data_ratio;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// UTLDomainDirIdSupport class - Class for DomainDirId model support.
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// Default constructor.
/// Useful for creating array of UTLDomainDirIdSupport objects.
/// For normal usage, use the UTLDomainDirIdSupport with identifier.
UTLDomainDirIdSupport::
UTLDomainDirIdSupport() :
    UTLBaseWrapper(UTLBaseWrapper::DOMAIN_DIR_ID)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// Creates new domain DirId support object given the identifier.
/// This is the most common way UTLDomainDirIdSupport object is created.
UTLDomainDirIdSupport::
UTLDomainDirIdSupport(unsigned int id) :
    UTLBaseWrapper(UTLBaseWrapper::DOMAIN_DIR_ID, id)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// Copy constructor
UTLDomainDirIdSupport::
UTLDomainDirIdSupport(const UTLDomainDirIdSupport& ot) :
    UTLBaseWrapper(UTLBaseWrapper::DOMAIN_DIR_ID, ot.GetID())
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// Assignment operator
UTLDomainDirIdSupport& UTLDomainDirIdSupport::
operator=(const UTLDomainDirIdSupport& ot)
{
    SetID(ot.GetID());
    return (*this);
}

// ---------------------------------------------------------------------------

/// Destructor
UTLDomainDirIdSupport::
~UTLDomainDirIdSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// This method return the DirIds used to build the DomainDirId for the given digital slice.
/// Use UTLDirIdSupport for getting more information given the DirId.
/// Returns empty DirIds, for invalid DomainDirId support object.
void UTLDomainDirIdSupport::
GetDirIds(const UTLDigitalSlice& digSlice, std::vector<unsigned int>& dirIdSupport) const
{
    dirIdSupport.clear();
    if (Valid()) {
        EVP_DomainDirId domain_dir_id(GetID());
        dirIdSupport = domain_dir_id.GetDirIds(digSlice);
    }
}

// ---------------------------------------------------------------------------

/// This method return the vector of DomainDirIdStruct for current DomainDirId.
/// Use UTLDirIdSupport for getting more information given the DirId.
/// Returns empty DirIds, for invalid DomainDirId support object.
void UTLDomainDirIdSupport::
GetDirIds(std::vector<DomainDirIdStruct>& domainDirIds) const
{
    domainDirIds.clear();
    if (Valid()) {
        EVP_DomainDirId domain_dir_id(GetID());
        std::vector<unsigned int> domain_dir_id_data = domain_dir_id.GetData();
        std::vector<unsigned int>::const_iterator iter = domain_dir_id_data.begin();
        int num_slices = *iter; ++iter;
        if (num_slices > 0) {
            domainDirIds.resize(num_slices);
            for (int slice_index = 0; slice_index < num_slices; ++slice_index) {
                domainDirIds[slice_index].digSlice = *iter; ++iter;
                int slice_data_ratio = domainDirIds[slice_index].digSlice.GetDataRatio();
                if (slice_data_ratio < 0) break; // out of for loop, due to bad data
                domainDirIds[slice_index].dirIdSupport = std::vector<unsigned int>(iter, iter + slice_data_ratio);
                iter += slice_data_ratio;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------


