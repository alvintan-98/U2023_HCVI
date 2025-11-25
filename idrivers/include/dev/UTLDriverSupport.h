/*************************************************************************\
* (c) Copyright 2002-2018, LTX-Credence Corporation                       *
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

/** @file 
    @brief Serialization support for broadcasting instruments
    @ingroup Drivers */

#include <set>
#include <vector>
#include <map>
#include <algorithm>
#include <exception>
#include <iostream>
#include "dev/UTLProperty.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/SegmentRsrcIter.h"

// @cond INTERNAL
// this class holds an int or a double
class CriterionValue
{
public:
    union value_union
    {
        double doubleValue;
        int intValue;
    };
    enum type_union
    {
        doubleType,
        intType
    };

private:
    value_union m_value;
    type_union  m_type;
    
public:
    inline CriterionValue() { SetInvalid(); }
    inline CriterionValue(int value) { Set(value);}
    inline CriterionValue(double value) { Set(value);}
    inline bool Valid() const { return (m_type != intType || m_value.intValue != -1234); }
    inline void Set (int value) { m_value.intValue = value; m_type = intType;}
    inline void Set (double value) { m_value.doubleValue = value; m_type = doubleType;}
    inline void SetInvalid () {Set(-1234);}
    inline bool operator== ( const CriterionValue &other) const {
        return((m_type == other.m_type) && 
               ((m_type == intType) ? (m_value.intValue == other.m_value.intValue) : 
                (m_value.doubleValue == other.m_value.doubleValue)));
    }
    inline bool operator== (int other) const { return(m_type == intType && m_value.intValue == other);}        
    inline bool operator== (double other) const { return(m_type == doubleType && m_value.doubleValue == other);}
    inline bool operator!= (int other) const { return(!(operator==(other)));}        
    inline bool operator!= (double other) const { return(!(operator==(other)));}  
    inline bool operator!= (const CriterionValue &other) const { return(!(operator==(other)));}
    inline bool operator< (const CriterionValue &other) const { 
        return((m_type == doubleType ? m_value.doubleValue : (double)m_value.intValue) < (other.m_type == doubleType ? other.m_value.doubleValue : (double)other.m_value.intValue)); 
    }
    inline void operator= (int value) { Set(value);}
    inline void operator= (double value) { Set(value);}
    inline CriterionValue& operator= (const CriterionValue &other) 
        {m_type = other.m_type; m_value.doubleValue = other.m_value.doubleValue; return *this;}
    inline operator int () const { return(m_type == intType ? m_value.intValue : (int)m_value.doubleValue);}
    inline operator double () const { return(m_type == doubleType ? m_value.doubleValue : (double)m_value.intValue);}
    inline type_union GetType () const { return m_type;}
    inline double GetDouble() const {return m_value.doubleValue;}
    inline int    GetInt() const {return m_value.intValue;}
    inline const double* const GetDoublePointer() const {return(const double* const)(m_type == doubleType ? &m_value.doubleValue : NULL);}
    inline const int*    const GetIntPointer() const {return(const int* const)(m_type == intType ? &m_value.intValue : NULL);}
};

// This type represents a vector of criterion values.
typedef std::vector<CriterionValue> CriterionValueVector;
std::ostream &operator<< (std::ostream &out, const CriterionValueVector &val);

// This class represents a reference of a CriterionValue vector.
// It's needed for use with maps and pairs since they do not allow passing a
// reference directly. The boost library has an equivalent template called
// reference_wrapper, but it doesn't work because it's missing the < operator.
// This is implemented without a template for a better code readability.
class CriterionValueVectorRef
{
    CriterionValueVector* Ref;
public:
    CriterionValueVectorRef (CriterionValueVector& ref): Ref(&ref) 
        {}
    operator CriterionValueVector& () const 
        {return *Ref;}
    bool operator< (const CriterionValueVectorRef& oth) const 
        {return *Ref < *(oth.Ref);}
};

//
// This class is designed as a helper for driver implementers to batch up hardware writes
// into the most efficient parallel writes rather than expensive serialize pin writes.
// The class takes as input a number of criteria to be met, e.g.
//    The value to be programmed must be the same across all pins.
//    The value to be programmed must be a specific value
//    The value to be programmed must be any value other than a specific value
//    The value in the cache must be the same across all pins, etc.
// The class also takes as input the values of the criteria for each of the pins of interest.
// 
// Then the class will calculate a list of pins for each parallel write and generate temporary pgids
//    for each pin list. The user can request the pgid and the relevant values for each criteria
//    associated with that pin list.
// 
// The class only works for pins on which all sites have the same value. Pins with varying values
// per site are referred to as non-homogeneous pins and will not be included in any of the generated
// pin lists. There is a separate pgid generated for non-homogeneous pins and it is the user's 
// responsibility to deal with them.

class UTLParallelWriteHelper
{
public:
    enum CriterionType
     {
         Ignore,
         AllTheSame,
         EqualsValue,
         NotEqual
     };
public:
    static const int MIN_PINLIST; // the smallest number of pins for which we want to create a temporary pgid
    typedef std::pair < int, std::vector < CriterionValue > > PgidlistEntry; // entry is a pgid and a value for each criterion
    typedef std::pair < std::vector<int>, std::vector <CriterionValue> > PinValuesPair; // a list of pins and a value for each criterion

    // The constructor takes the original list of pins and the number of criteria we can use to presize the array
    UTLParallelWriteHelper(const utl_IPinML& pins, int numCriteria_arg); 
    void ClearAllCriteria()
    {
        for (std::vector<CriterionType>::iterator typeItr = type.begin(); typeItr != type.end(); typeItr++)
        {
            *typeItr = Ignore;
        }
    }
    inline void SetCriteria (int criteriaIdx, CriterionType typeArg) { 
        type[criteriaIdx] = typeArg; 
    }
    inline void SetCriteria (int criteriaIdx, CriterionType typeArg, CriterionValue value) { 
        type[criteriaIdx] = typeArg; 
        matchValue[criteriaIdx] = value;
    }
    inline void SetValue (int criteriaIdx, const utl_PinSRec &pin, CriterionValue value)
    {
        int pgid = pin.GetPgid();
        // found the pin already
        int currentIdx = pgidToIndexLookup[pgid];
        if (currentIdx != -1)
        {   // check to make sure the stored value matches this new value
            const CriterionValue &existingValue = values[currentIdx][criteriaIdx];
            if (existingValue.Valid())
            {
                if (value != existingValue)
                    nonHomogeneousPins[currentIdx] = true;
            }
            else
                values[currentIdx][criteriaIdx] = value;
        }
        else
        { // this pgid had not get been encountered, add it to the arrays
            currentIdx = values.size();
            std::vector<CriterionValue> newValues(numCriteria);
            newValues[criteriaIdx] = value;
            values.push_back(newValues);
            pgids.push_back(pgid);
            nonHomogeneousPins.push_back(false);
            pgidToIndexLookup[pgid] = currentIdx;
        }
    };
    int GetIntValue (int criteriaIdx, int pgidIdx);
    double GetDoubleValue (int criteriaIdx, int pgidIdx);
    utl_IPinML GetIPinML (int pgidIdx);

    int GetPgid (int pgidIdx);                           // get the pgid for this pgidIdx
    utl_IPinML GetNonHomogeneousPins ();                 // get the internal pin ml for the non-homogeneous pin list
    int GetNumPgid();                                    // get the number of pgids in the list
    void CalculatePgidList();
    void DumpPgidlist ();                                // debug dump

    private:
        int numCriteria;
        // these 3 vectors share the same index
        std::vector< std::vector<CriterionValue> > values;  // vector of vectors, first idx is the pin, second is the criteria
        std::vector<int> pgids;                            // vector of pgids, same index as the values array
        std::vector<bool> nonHomogeneousPins;              // vector of whether each pin is homogeneous for this criterion
        std::vector<int> pgidToIndexLookup;
        std::vector<CriterionType> type;                   // type of matching used by this criterion
        std::vector<CriterionValue> matchValue;            // match value for the Equal and NotEqual types

        std::vector< PgidlistEntry > m_pgidlist; // array of pgids and the values that accompany them
        std::vector<int> originalPinList;        // the original pgidlist that was passed in
        int m_nonHomogeneousPinlist;             // pgid of pins that were not homogeneous
        int originalPgid;                        // pgid of original pgidlist
};
// @endcond

/// Serialization criterion type for broadcasting instruments
/*  If drivers for broadcasting instruments need to send different values per
    pin or site to the hardware, they can define a criterion for each value that
    can be used by the serializer (UTL_SERIALIZER) to decide how to break up
    the pins into groups for optimum performance. The need for this comes from 
    the inability of such instruments to broadcast per pin/site values, i.e. 
    they can broadcast only scalars. */
enum UTL_CRITERION_TYPE
{
    /// The serializer will ensure the value tagged with this criterion is the same for all pins and sites of a group. All non-homogenous pins will be on the serialize list.
    UTL_CRITERION_SCALAR,
    /// The grouping will require the value to match a reference value. All homogenous mismatching pins will be skipped and the non-homogenous pins will be on the serialize list.
    UTL_CRITERION_MATCH,
    /// The grouping will require the value to mismatch a reference value. All homogenous matching pins will be skipped and the non-homogenous pins will be on the serialize list.
    UTL_CRITERION_MISMATCH,
    /// The run-time value is constant and is specified through the reference value. The behavior is identical with UTL_CRITERION_SCALAR for the rest.
    UTL_CRITERION_CONSTANT
};

/// This structure holds information per criterion.
/** There is no need for a copy constructor or equal operator since this
    is a standard structure with no extra memory allocation. */
struct UTL_SERIALIZE_CRITERION
{
    /// Criterion type
    UTL_CRITERION_TYPE Type;
    
    /// Criterion value type
    enum 
    {
        /// Double value
        DOUBLE_VALUE,
        /// Integer value
        INT_VALUE,
        // Unsigned value
        UNSIGNED_VALUE,
        /// Boolean value
        BOOL_VALUE
    } ValueType;

    /// Criterion property
    UTL_PROPERTY* Property;
    
    /// Criterion match reference value
    CriterionValue MatchReference;
    
    /// Duplicate property
    bool DuplicateProperty;
    
    /// Operator equal
    UTL_SERIALIZE_CRITERION& operator= (const UTL_SERIALIZE_CRITERION& other)
        {Type = other.Type; Property = other.Property;
         ValueType = other.ValueType;    
         MatchReference = other.MatchReference; 
         DuplicateProperty = other.DuplicateProperty; return *this;}

    /// Copy constructor
    UTL_SERIALIZE_CRITERION (const UTL_SERIALIZE_CRITERION& other)
        {*this = other;}

    /// Default constructor
    UTL_SERIALIZE_CRITERION (): Type (UTL_CRITERION_SCALAR), 
        ValueType (INT_VALUE), Property (NULL), DuplicateProperty (false) {}

    /// Constructor for an integer value
    UTL_SERIALIZE_CRITERION (UTL_CRITERION_TYPE type,
                             UTL_PROPERTY* property, int value, bool duplicateProperty) :
        Type (type), Property (property), 
        ValueType (INT_VALUE), MatchReference (value), DuplicateProperty (duplicateProperty) {}
         
    /// Constructor for an unsigned value
    UTL_SERIALIZE_CRITERION (UTL_CRITERION_TYPE type,
                             UTL_PROPERTY* property, unsigned value, bool duplicateProperty) :
        Type (type), Property (property), 
        ValueType (UNSIGNED_VALUE), MatchReference ((int)value), DuplicateProperty (duplicateProperty) {}
         
    /// Constructor for a double value
    UTL_SERIALIZE_CRITERION (UTL_CRITERION_TYPE type,
                             UTL_PROPERTY* property, double value, bool duplicateProperty) :
        Type (type), Property (property),
        ValueType (DOUBLE_VALUE), MatchReference (value), DuplicateProperty (duplicateProperty) {}

    /// Constructor for a boolean value
    UTL_SERIALIZE_CRITERION (UTL_CRITERION_TYPE type,
                             UTL_PROPERTY* property, bool value, bool duplicateProperty) :
        Type (type), Property (property), 
        ValueType (BOOL_VALUE), MatchReference ((int)value), DuplicateProperty (duplicateProperty) {}

    friend std::ostream& operator<< (std::ostream &out, const UTL_SERIALIZE_CRITERION& val);
};

/// Serialization criteria container for broadcasting instruments
/** This class lets the caller define different criteria and specify 
    how the serializer (UTL_SERIALIZER) should use them to break up pins and
    values into groups to achieve optimum performance for an instrument setup in
    case the parameters differ per pin or site and broadcasting to all pins
    and sites is not possible. */
    
class UTL_SERIALIZE_CRITERIA
{
    /// This vector holds the criteria information.
    std::vector<UTL_SERIALIZE_CRITERION> Criteria;

    /// Indicates if there is a criterion that has a valid driver property.
    bool HasProperty;

    /// Indicates if a driver property is registered in many criteria.
    bool HasDuplicateProperties;

    /// Indicates if all criteria are scalar.
    bool IsScalar;

    /// Indicates if the criteria may be redundant.
    bool IsRedundancyEnabled;

    // find predicate
    class IsDuplicateProperty {
    public:
        IsDuplicateProperty(UTL_PROPERTY const *const property) :
            Property(property) {
        }

        bool operator()(UTL_SERIALIZE_CRITERION const &criterion) {
            return Property == criterion.Property;
        }
    
    private:
        UTL_PROPERTY const *const Property;
    };

public:

    /// Constructor
    /** The redundancy flag indicates whether the user values may be redundant
        with the property cache or not. In the latter case the serializer 
        iterator won't skip any pins for redundancy reasons, which is useful
        for measure statements. */
    UTL_SERIALIZE_CRITERIA(bool enable_redundancy = true) : 
        HasProperty(false), HasDuplicateProperties(false), IsScalar(true), IsRedundancyEnabled(enable_redundancy)
        {Criteria.reserve(10);}

    /// Adds an int criterion.
    /** The ID needs to be zero-based. 
        A driver property pointer is needed to access the property cache. 
        Null can be passed if no cache should be involved. The serializer iterator
        uses the cache for redundancy checks and it also stores the values into 
        it at the end of the iteration. 
        A match reference value can be specified. It's required for criteria 
        that involve matching. */
    void AddInt (int criterion_id, UTL_CRITERION_TYPE type, 
                 UTL_PROPERTY* property = NULL, int match_reference = 0);
    
    /// Adds a double criterion
    /** The ID needs to be zero-based. 
        A driver property pointer is needed to access the property cache. 
        Null can be passed if no cache should be involved. The serializer iterator
        uses the cache for redundancy checks and it also stores the values into 
        it at the end of the iteration. 
        A match reference value can be specified. It's required for criteria 
        that involve matching. */
    void AddDouble (int criterion_id, UTL_CRITERION_TYPE type, 
                    UTL_PROPERTY* property = NULL, double match_reference = 0);

    /// Adds an unsigned criterion
    /** The ID needs to be zero-based. 
        A driver property pointer is needed to access the property cache. 
        Null can be passed if no cache should be involved. The serializer iterator
        uses the cache for redundancy checks and it also stores the values into 
        it at the end of the iteration. 
        A match reference value can be specified. It's required for criteria 
        that involve matching.*/
    void AddUnsigned (int criteria_id, UTL_CRITERION_TYPE type, 
                      UTL_PROPERTY* property = NULL, unsigned match_reference = 0);

    /// Adds a boolean criterion
    /** The ID needs to be zero-based. 
        A driver property pointer is needed to access the property cache. 
        Null can be passed if no cache should be involved. The serializer iterator
        uses the cache for redundancy checks and it also stores the values into 
        it at the end of the iteration. 
        A match reference value can be specified. It's required for criteria 
        that involve matching. */
    void AddBool (int criteria_id, UTL_CRITERION_TYPE type, 
                  UTL_PROPERTY* property = NULL, bool match_reference = 0);

    /// Returns the information for a given criterion ID.
    const UTL_SERIALIZE_CRITERION& Get (int criterion_id) const 
        {return Criteria[criterion_id];}          

    /// Returns the number of criterions.
    int GetNumCriteria () const
        {return Criteria.size();}    

    /// Indicates if there is a criterion that has a property.
    bool HasAnyProperty() const {return HasProperty;}

    /// Indicates if there is a criterion that has a property.
    bool HasAnyDuplicateProperties() const {return HasDuplicateProperties;}

    /// Indicates if all criteria are scalar.
    bool IsAllScalar() const {return IsScalar;}

    /// Indicates if the criteria may be redundant.
    bool IsRedundant() const {return IsRedundancyEnabled;}

    friend std::ostream& operator<< (std::ostream &out, const UTL_SERIALIZE_CRITERIA& val);
};

/// This type is a pair consisting of a pin group Pgid and a set of scalar values that go with it.
typedef std::pair <int, CriterionValueVectorRef> UTL_PGID_AND_VALUES_PAIR; 

/// This type is a map for finding a list of Pgids for a given set of scalar values.
typedef std::map <CriterionValueVectorRef, std::vector<int> > VALUES_AND_PGIDS_MAP;

/// Serialization resolver for broadcasting instruments
/** This class lets the caller register pins, a set of criteria and run-time 
    values for them and then determine how the pins and sites should be 
    serialized to allow broadcasting of scalars in an optimal way. 
    Providing a run-time value for each criterion is not mandatory. If one is 
    provided, it will be compared with the property cache for redundancy if
    a property pointer has been provided to the criterion.
    If no run-time value is specified, then a value for a given criterion
    will be obtained from the property cache. 
    If the run-time value is not directly provided by the user but is inferred
    from the use model and is constant, it can be supplied at criterion 
    definition time using the constant criterion type.
    The following example shows how the serializer should be used.
    The criteria object should be created and the criterions defined once, 
    typically in the constructor of a driver property. As little as possible
    criteria should be used for performance reasons.
    Then the serializer object is created and run-time-values are passed to it.
    Then a serializer iterator is used to serialize the pins and sites as 
    necessary and access new (RTV) or old (property cache) scalar values.
    The iterator's Begin method provides optional control of which part of the 
    serialization to be executed (serial pins&sites, parallel groups or all) and
    also control of the automatic property cache update at the end of the iteration
    which is enabled by default.
    In some cases the RTVs need to be modified before passing to the 
    serializer. For example, user range and filter frequency values need to be 
    converted to actuals since the property cache needs to contain actuals 
    for such parameters. That can be accomplished with a standard pin/value 
    iterator upfront.
    @code
    UTL_SERIALIZE_CRITERIA Criteria; 

    enum CRITERIA_ID
    {
        CRITERIA_ID_FORCE_TYPE,   
        CRITERIA_ID_FORCE_VALUE,  
        CRITERIA_ID_FORCE_RANGE,  
        CRITERIA_ID_FORCE_RANGE_CACHE,
        CRITERIA_ID_CLAMP_MIN,    
        CRITERIA_ID_CLAMP_MAX,
        ...    
    };
    
    Criteria.AddInt    (CRITERIA_ID_FORCE_TYPE,        UTL_CRITERION_CONSTANT, PrForceType, VI_FORCE_V);             
    Criteria.AddDouble (CRITERIA_ID_FORCE_VALUE,       UTL_CRITERION_SCALAR,   PrVForce);                
    Criteria.AddDouble (CRITERIA_ID_FORCE_RANGE,       UTL_CRITERION_SCALAR,   PrVForceRange);           
    Criteria.AddDouble (CRITERIA_ID_FORCE_RANGE_CACHE, UTL_CRITERION_SCALAR,   PrVForceRange);
    Criteria.AddDouble (CRITERIA_ID_CLAMP_MIN,         UTL_CRITERION_SCALAR,   PrIClampMin); 
    Criteria.AddDouble (CRITERIA_ID_CLAMP_MAX,         UTL_CRITERION_SCALAR,   PrIClampMax);             

    ...

    UTL_SERIALIZER serializer (pins, Criteria);
    serializer.SetDouble (CRITERIA_ID_FORCE_VALUE, st.Vforce);
    serializer.SetDouble (CRITERIA_ID_FORCE_RANGE, converted_range);
    serializer.SetDouble (CRITERIA_ID_CLAMP_MIN,   st.Iclampmin);
    serializer.SetDouble (CRITERIA_ID_CLAMP_MIN,   st.Iclampmin);
  
    UTL_SERIALIZER_PHX_ITER iter(serializer);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        double vForce          = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
        double vRange          = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_RANGE);
        double vRangeOld       = iter.GetOldDoubleValue(CRITERIA_ID_FORCE_RANGE_CACHE);
        double iClampMin       = iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MIN);
        double iClampMax       = iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MIN);
        int    connectMode     = iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
        int    measType        = iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE);
        int    gateState       = iter.GetOldIntValue(CRITERIA_ID_GATE_STATE;
        double configI         = iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
        VI_SOURCE_TYPE source  = (VI_SOURCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_SOURCE_TYPE);
        const LTXC::Core::Resource& rsrc = iter.GetResource();
              LTXC::Core::Register& reg  = iter.GetRegister();
        ...
    }    
    @endcode
    
    See the UTL_SERIALIZER_ITER class for the description of the iterator methods. */

class UTL_SERIALIZER_BASE
{
protected:
    /// Redundancy check flag
    static bool CheckRedundancy;
    
    /// Input pins
    const utl_IPinML& IPins;

    /// Input pins
    UTL::PinML Pins;
    
    // Pins to serialize (non-homogenous or non-matching/mismatching a ref value)
    UTL::PinML PinsToSerialize;
    
    /// Criteria
    const UTL_SERIALIZE_CRITERIA& Criteria;
    
    /// Number of criteria
    int NumCriteria;
    
    /// Number of pins
    int NumPins;

    /// Maximum site number
    UTL::SITE MaxSite;

    /// Pointers to the run-time values. It's a 2D array (NumCriteria*MaxSite). Null if the RTVs are scalar.
    const void** RTVPointersPerCriteriaAndSite;

    /// Scalar values per criteria, if any
    CriterionValueVector ScalarValues;

    /// This vector contains the Pgids of homogenous pins or groups each with a matching set of scalar values.
    std::vector<UTL_PGID_AND_VALUES_PAIR> PgidAndValuesPairs;

    /// Indicates if all values are scalar.
    bool AllValuesScalar;
    
    /// Indicates if the RTV values are scalar.
    bool RTVValuesScalar;
    
    /// Resolve flag - indicates if the serialization has been resolved.
    bool Resolved;
    
    /// This indicates if the generation of temporary pin groups is allowed.
    bool AllowTempPinGroups;
    
    /// Sets the MaxSite to be used
    void SetMaxSite(const UTL::SITE& max_site)
        {MaxSite = max_site;}

    /// Reserve space for a number of pins for efficiency reasons.
    /// The vector can grow beyond that if necessary.
    void ReservePgidAndValuesPairs(unsigned int cnt) {PgidAndValuesPairs.reserve(cnt);}

    /// Add a pin to the list of pins to be serialized
    void AddPinToSerializeList(const unsigned int pin_index)
        {PinsToSerialize += Pins[pin_index];}

    /// Add all pins to the list of pins to be serialized
    void SerializeAllPins() {PinsToSerialize = Pins;}

    /// Indicates if all the values are scalar
    void SetAllValuesScalar(const bool status) {AllValuesScalar = status;}

    /// Indicates if the RTV values are scalar.
    void SetRTVValuesScalar(const bool status) {RTVValuesScalar = status;}

    /// Indicates if the serialization has been resolved.
    void SetResolved(const bool status) {Resolved = status;}

    /// Returns an array of values that is valid if the RTVs are scalar.
    CriterionValueVector& AccessScalarValues() {return ScalarValues;}
    
    /// Returns an array of Pgid&values pairs for the homogenous pin group subsets.
    std::vector<UTL_PGID_AND_VALUES_PAIR>& AccessPgidAndValuesPairs()
        {return PgidAndValuesPairs;}
    
    /// Looks for scalars in RunTimeValues and captures the scalar values in the given vector.
    /*  It also checks for criterions without an RTV and a property pointer is
        available. It reports an error and returns false if that's not true.
        It updates the IsAllScalar flag if it detects non-scalar RTVs. */
    virtual bool ExamineRTVsForScalars (CriterionValueVector& scalar_values) = 0;

    /// Once the RunTimeValues have been identified as scalars this checks if the non-RTVs are scalars too.
    /*  The scalar values are stored in the given vector.
        It updates the IsAllScalar flag if it detects non-scalar non-RTVs. */
    virtual void ProcessScalarValues (CriterionValueVector& scalar_values) = 0;
    
    /// Once the RunTimeValues have been identified as scalars this checks if the non-RTVs are scalars too.
    /*  The scalar values are stored in the given vector.
        It updates the IsAllScalar flag if it detects non-scalar non-RTVs.
        Unlike ProcessScalarValues, this method is optimized for the case when
        the CheckRedundancy flag is set to false. */
    virtual void ProcessScalarValuesNoRedundancy (CriterionValueVector& scalar_values) = 0;
    
public:
    /// Constructor
    UTL_SERIALIZER_BASE (const utl_IPinML& pins, const UTL_SERIALIZE_CRITERIA& criteria, bool allow_temp_pingroups);

    /// Destructor
    virtual ~UTL_SERIALIZER_BASE ();

    /// Resolves the serialization. Returns true on success. Called by the UTL_SERIALIZER_ITER by default.
    virtual bool Resolve() = 0;

    /// Resets the serializer structures in case it needs to be resolved again with the same criteria and different values.
    void Reset();
    
    /// Returns the list of pins to serialize.
    const UTL::PinML& GetPinsToSerialize() const {return PinsToSerialize;}

    /// Returns the number of criteria.
    const int GetNumCriteria() const {return NumCriteria;}

    /// Returns the number of pins.
    const int GetNumPins() const {return NumPins;}

    /// Indicates if all values (RTV or not) are scalar.
    bool IsAllScalar() const {return AllValuesScalar;}
    
    /// Indicates if the RTV values are scalar.
    bool IsRTVScalar() const {return RTVValuesScalar;}

    /// Indicates if the serialization has been resolved.
    bool IsResolved() const {return Resolved;}

    /// Indicates if the generation of temporary pin groups are allowed
    bool IsTempPinGroupsAllowed() const {return AllowTempPinGroups;}

// @cond INTERNAL
    /// Enables or disables the redundancy checks. Enabled by default.
    ///    
    ///    WARNING : READ BELOW AND HEED IT
    ///    
    /** Depending on the workstation speed, the size of the HW transaction, and
        the pin and site count one or the other may have a better performance.
        Setting the redundancy check to false will skip the redundancy check
        only in cases where that may have substantial performance benefits.
        Note that this affects all drivers and should only be used at a
        system level and not in the individual drivers. */
    ///    
    ///    WARNING : READ ABOVE AND HEED IT
    ///    
    static void SetRedundancyCheck (bool enable) {CheckRedundancy = enable;}
// @endcond
    
    /// Returns the status of the redundancy check flag.
    static bool GetRedundancyCheck() {return CheckRedundancy;}

    /// Returns an array of Pgid&values pairs for the homogenous pin group subsets.
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& GetPgidAndValuesPairs() const
        {return PgidAndValuesPairs;}

    /// Returns an array of RTV pointers (NumCriteria*MaxSite) or NULL if the RTVs are all scalar.
    /** The MaxSite is returned as well. */
    const void** GetRunTimeValuePointers(UTL::SITE& max_site) const
        {max_site = MaxSite; return RTVPointersPerCriteriaAndSite;}
    
    /// Returns an array of values that is valid if the RTVs are scalar.
    const CriterionValueVector& GetScalarValues() const {return ScalarValues;}
    
    /// Returns the serializer pins in IPinML form.    
    const utl_IPinML& GetIPins() const {return IPins;}

    /// Returns the serializer pins in PinML form
    const UTL::PinML& GetPins() const {return Pins;}

    /// Returns the serializer criteria.    
    const UTL_SERIALIZE_CRITERIA& GetCriteria() const {return Criteria;}

    /// Indicates if a pin by index is redundant.    
    virtual bool IsPinRedundant(int pin_index) const = 0;

    /// Indicates if the RTV values are available.
    virtual bool IsRTVAvailable(int criterion_id) const = 0;

    /// Returns a double value for a given criteria at every step of the SERIAL_GROUP iteration.
    virtual double GetNewDoublePinSiteValue(int criterion_index) const;

    /// Returns an integer value for a given criteria at every step of the SERIAL_GROUP iteration.
    virtual int GetNewIntPinSiteValue(int criterion_index) const;

    friend std::ostream &operator<< (std::ostream& out, const UTL_SERIALIZER_BASE& val);
};

class UTL_SERIALIZER : public UTL_SERIALIZER_BASE
{
    /// Run-time value pointers as passed by the caller, indexed by the criterion ID.
    const UTL::BasicVar** RunTimeValues;
    
    /// This structure holds information per each pin of the original pin group.
    struct PER_PIN_INFO
    {
        /// A flag indicating if the values for all criteria are the same for all sites.
        bool IsHomogenous;
        
        /// A flag indicating if the values for all criteria are redundant compared to the property cache.
        bool IsRedundant;
        
        /// The Pgid for the pin.
        int Pgid;
        
        /// A value per criterion. Meaningful only if IsHomogenous is true.
        CriterionValueVector Values;
        
        PER_PIN_INFO(): IsHomogenous(true), IsRedundant(true), Pgid (-1) {}
    };
    
    /// This vector holds the the per pin information. The index is the pin index in the original pin group.
    PER_PIN_INFO* PinInfo;                           

    /// Updates the pin info from a scalar RTV.
    /** This version is used when the caller has provided a run-time value.
        It also checks if the value is redundant for the criterion in case
        a property has been associated with the latter. */
    template<class ValType, class PropType> 
    void AddPinInfoFromScalarRTV (PER_PIN_INFO* pininfo, int instance,
                                  const UTL_SERIALIZE_CRITERION* criterion,    
                                  int criterion_index, ValType value);

    /// Updates the pin info and detects if the values are homogenous for the given pin.
    /** This version is used when the caller has provided a run-time value.
        It also checks if the value is redundant for the criterion in case
        a property has been associated with the latter. */
    template<class ValType, class PropType> 
    void AddPinInfoFromRTV (PER_PIN_INFO* pininfo, int instance, 
                            const UTL_SERIALIZE_CRITERION* criterion,    
                            int criterion_index, ValType value);

    /// Updates the pin info and detects if the values are homogenous for the given pin.
    /** This version is used when the caller has not provided a run-time value
        and the property cache needs to be used instead. It detects if the
        property cache is not scalar for all pins and clears AllValuesScalar. */
    template<class ValType, class PropType>  
    void AddPinInfoFromScalarCache (PER_PIN_INFO* pininfo, int instance,
                                    const UTL_SERIALIZE_CRITERION* criterion,    
                                    int criterion_index, CriterionValue& value);
    
    /// Updates the pin info and detects if the values are homogenous for the given pin.
    /** This version is used when the caller has not provided a run-time value
        and the property cache needs to be used instead. It detects if the
        property cache is not scalar for all pins and clears AllValuesScalar. 
        Unlike AddPinInfoFromScalarCache this method does not check for redundancies.*/
    template<class ValType, class PropType>  
    void AddPinInfoFromScalarCacheNoRedundancy (PER_PIN_INFO* pininfo, 
                            int instance, PropType* property,     
                            int criterion_index, CriterionValue& value);
    

    /// Updates the pin info and detects if the values are homogenous for the given pin.
    /** This version is used when the caller has not provided a run-time value
        and the property cache needs to be used instead. It doesn't look
        for the cache to be scalar. */
    template<class ValType, class PropType>  
    void AddPinInfoFromCache (PER_PIN_INFO* pininfo, int instance, 
                              const UTL_SERIALIZE_CRITERION* criterion,    
                              int criterion_index);
    
    /// Looks for scalars in RunTimeValues and captures the scalar values in the given vector.
    /*  It also checks for criterions without an RTV and a property pointer is 
        available. It reports an error and returns false if that's not true. 
        It updates the AllValuesScalar flag if it detects non-scalar RTVs. */
    bool ExamineRTVsForScalars (CriterionValueVector& scalar_values);

    /// Once the RunTimeValues have been identified as scalars this checks if the non-RTVs are scalars too.
    /*  The scalar values are stored in the given vector. 
        It updates the AllValuesScalar flag if it detects non-scalar non-RTVs. */
    void ProcessScalarValues (CriterionValueVector& scalar_values);
    
    /// Once the RunTimeValues have been identified as scalars this checks if the non-RTVs are scalars too.
    /*  The scalar values are stored in the given vector. 
        It updates the AllValuesScalar flag if it detects non-scalar non-RTVs. 
        Unlike ProcessScalarValues, this method is optimized for the case when
        the CheckRedundancy flag is set to false. */
    void ProcessScalarValuesNoRedundancy (CriterionValueVector& scalar_values);
    
    /// Populates the PinInfo array with non-scalar values.
    void ProcessNonScalarValues ();

    /// Obtains the RTV pointers for the per site iterator.
    void SaveRTVPointers ();

public:
    /// Constructor
    UTL_SERIALIZER (const utl_IPinML& pins, const UTL_SERIALIZE_CRITERIA& criteria, bool allow_temp_pingroups = true);

    /// Destructor
    ~UTL_SERIALIZER ();

    /// Passes a double run-time value per pin/site for a given criterion.
    void SetDouble (int criterion_id, const UTL::FloatM1D& value)
        {RunTimeValues[criterion_id] = &value;}

    /// Passes an integer run-time value per pin/site for a given criterion.
    void SetInt (int criterion_id, const UTL::IntM1D& value)
        {RunTimeValues[criterion_id] = &value;}

    /// Passes an enumerated run-time value per pin/site for a given criterion.
    void SetInt (int criterion_id, const UTL::BasicEnumM1D& value)
        {RunTimeValues[criterion_id] = &value;}

    /// Passes an unsigned run-time value per pin/site for a given criterion.
    void SetUnsigned (int criterion_id, const UTL::UnsignedM1D& value)
        {RunTimeValues[criterion_id] = &value;}

    /// Passes a boolean run-time value per pin/site for a given criterion.
    void SetBool (int criterion_id, const UTL::BoolM1D& value)
        {RunTimeValues[criterion_id] = &value;}    
        
    /// Resolves the serialization. Returns true on success. Called by the UTL_SERIALIZER_ITER by default.
    bool Resolve();

    /// Resets the serializer structures in case it needs to be resolved again with the same criteria and different values.
    void Reset();
    
    /// Returns the run-time values.
    const UTL::BasicVar** GetRunTimeValues() const 
        {return RunTimeValues;}

    /// Indicates if a pin by index is redundant.
    bool IsPinRedundant(int pin_index) const
        {return PinInfo[pin_index].IsRedundant;}

    /// Indicates if the RTV values are available.
    bool IsRTVAvailable(int criterion_id) const
        {return RunTimeValues[criterion_id] != NULL;}

#if 0
    friend std::ostream &operator<< (std::ostream& out, const UTL_SERIALIZER& val);
#endif
};

class UTL_SERIALIZER_SCALAR : public UTL_SERIALIZER_BASE
{        
    /// A flag indicating if the values for all criteria are redundant compared to the property cache.
    bool IsRedundant;

    /// Run-time value pointers as passed by the caller, indexed by the criterion ID.
    CriterionValueVector RunTimeValues;

    /// Updates the IsRedundant flag from a scalar RTV.
    /** This version is used when the caller has provided a run-time value.
        It also checks if the value is redundant for the criterion in case
        a property has been associated with the latter. */
    template<class ValType, class PropType> 
    void CheckRedundantFromScalarRTV (int instance,
                                      const UTL_SERIALIZE_CRITERION* criterion,    
                                      ValType value);

    /// Updates the IsRedundant flag depending on constant criterion.
    /** This version is used when the caller has not provided a run-time value
        and the property cache needs to be used instead. It detects if the
        property cache is not scalar for all pins and clears AllValuesScalar. */
    template<class ValType, class PropType>  
    void CheckRedundantFromScalarCache (int instance,
                                        const UTL_SERIALIZE_CRITERION* criterion,    
                                        CriterionValue& value);

    /// Updates the AllValuesScalar flag
    /** This version is used when the caller has not provided a run-time value
        and the property cache needs to be used instead. It detects if the
        property cache is not scalar for all pins and clears AllValuesScalar. 
        Unlike CheckRedundantFromScalarCache this method does not check for redundancies.*/
    template<class ValType, class PropType>  
    void CheckScalarCacheNoRedundancy (int instance,
                                       const UTL_SERIALIZE_CRITERION* criterion,    
                                       CriterionValue& value);
    

    /// Looks for scalars in RunTimeValues and captures the scalar values in the given vector.
    /*  It also checks for criterions without an RTV and a property pointer is 
        available. It reports an error and returns false if that's not true. 
        It updates the AllValuesScalar flag if it detects non-scalar RTVs. */
    bool ExamineRTVsForScalars (CriterionValueVector& scalar_values);

    /// Once the RunTimeValues have been identified as scalars this checks if the non-RTVs are scalars too.
    /*  The scalar values are stored in the given vector. 
        It updates the AllValuesScalar flag if it detects non-scalar non-RTVs. */
    void ProcessScalarValues (CriterionValueVector& scalar_values);
    
    /// Once the RunTimeValues have been identified as scalars this checks if the non-RTVs are scalars too.
    /*  The scalar values are stored in the given vector. 
        It updates the AllValuesScalar flag if it detects non-scalar non-RTVs. 
        Unlike ProcessScalarValues, this method is optimized for the case when
        the CheckRedundancy flag is set to false. */
    void ProcessScalarValuesNoRedundancy (CriterionValueVector& scalar_values);

public:
    /// Constructor
    UTL_SERIALIZER_SCALAR (const utl_IPinML& pins,  const UTL_SERIALIZE_CRITERIA& criteria, bool allow_temp_pingroups = true);

    /// Destructor
    ~UTL_SERIALIZER_SCALAR ();

    /// Passes a double run-time value for a given criterion.
    void SetDouble (int criterion_id, const double value)
        {RunTimeValues[criterion_id] = value;}

    /// Passes an integer run-time value for a given criterion.
    void SetInt (int criterion_id, const int value)
        {RunTimeValues[criterion_id] = value;}

    /// Passes an unsigned run-time value for a given criterion.
    void SetUnsigned (int criterion_id, const unsigned value)
        {RunTimeValues[criterion_id] = (int) value;}

    /// Passes a boolean run-time value for a given criterion.
    void SetBool (int criterion_id, const bool value)
        {RunTimeValues[criterion_id] = value;}

    /// Resolves the serialization. Returns true on success. Called by the UTL_SERIALIZER_ITER by default.
    bool Resolve();

    /// Resets the serializer structures in case it needs to be resolved again with the same criteria and different values.
    void Reset();
    
    /// Indicates if a pin by index is redundant.
    bool IsPinRedundant(int pin_index) const
        {return IsRedundant;}

    /// Indicates if the RTV values are available.
    bool IsRTVAvailable(int criterion_id) const
        {return RunTimeValues[criterion_id].Valid();}

    /// Returns a double value for a given criteria at every step of the SERIAL_GROUP iteration.
    double GetNewDoublePinSiteValue(int criterion_index) const;

    /// Returns an integer value for a given criteria at every step of the SERIAL_GROUP iteration.
    int GetNewIntPinSiteValue(int criterion_index) const;

#if 0
    friend std::ostream &operator<< (std::ostream& out, const UTL_SERIALIZER_SCALAR& val);
#endif
};

/// This is a base class for the serializer iterators.
/** There are two major iterators derived from it - one that iterates parallel
    pin groups and the corresponding values and another that iterates through
    the sites&pins of the pins identified for serialization by the 
    UTL_SERIALIZER_BASE object. Besides being an interface class, this object
    has the knowledge of how to obtain "old" values from the property cache.*/
class UTL_SERIALIZER_ITER_BASE
{
protected:
    /// A reference to a serializer base object:
    const UTL_SERIALIZER_BASE& Serializer;

    /// Hardware synchronization flag (see the constructor):
    bool HWSync;
    
    /// Obtains a resource instance for access to the property cache. 
    /** For derived parallel iterators the instance of any channel of the 
        current group will do. It has to be the instance of the current pin/site
        for derived pin/site iterators. */
    virtual int GetInstance() = 0;

    /// Obtains the current pin_index for access to non-scalar RTVs from pin/site iterators. 
    virtual int GetPinIndex() = 0;

    /// Obtains the current site for access to non-scalar RTVs from pin/site iterators. 
    virtual UTL::SITE GetSite() = 0;

public:
    /// Constructor
    /** Passing true to hw_sync for iterators that care about that will cause a
        wait at the end of the transactions for each segment to ensure the last
        one has been received by the hardware. 
        This is needed for instrument statements that require queuing a settling delay,
        such as Connect, Disconnect, ForceV, etc. The default value of that 
        parameter is false. **/
    UTL_SERIALIZER_ITER_BASE (const UTL_SERIALIZER_BASE& serializer, bool hw_sync = false):
        Serializer(serializer), HWSync(hw_sync) {}

    /// Destructor
    virtual ~UTL_SERIALIZER_ITER_BASE () {}

    /// Returns a double RTV for a given criteria at every step of the iteration.
    virtual double GetNewDoubleValue(int criterion_index) = 0;

    /// Returns a double property cache value for a given criteria at every step of the iteration.
    virtual double GetOldDoubleValue(int criterion_index);

    /// Returns an integer RTV for a given criteria at every step of the iteration.
    virtual int GetNewIntValue(int criterion_index) = 0;
    
    /// Returns an integer property cache value for a given criteria at every step of the iteration.
    virtual int GetOldIntValue(int criterion_index);
    
    /// Returns an IPinML at every step of the iteration.
    virtual utl_IPinML GetIPinML() = 0;
    
    /// Returns an PinSrec at every step of the iteration (for pin/site serialization).
    virtual const utl_PinSRec& GetPinSRec() = 0;

    /// Returns a tester bus Resource object for the current pin(s).
    virtual const LTXC::Core::Resource& GetResource() const
        {return LTXC::Core::ResourceManager::Reference().getNullResource();}

    /// Returns a tester bus Register object for HW access preset with the current pin(s).
    virtual LTXC::Core::Register& GetRegister()
        {return LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister();}

    /// Starts the iterator.
    virtual void Begin() {}

    /// Returns true if the iterator has reached its end.
    virtual bool End() = 0;
    
    /// Advances the iterator.
    virtual void Next() = 0;
};

/// This object handles the serialization of parallel and serial pins and sites.
/** It needs to be derived from for a HW site management if that's specific for a
    given tester type (e.g. Diamondx). */
class UTL_SERIALIZER_ITER
{
protected:
    /// A reference to a serializer object
    UTL_SERIALIZER_BASE& Serializer;
    
    /// Hardware synchronization flag (see the constructor):
    bool HWSync;
    
    /// Current iterator in use (parallel or serial)
    UTL_SERIALIZER_ITER_BASE* CurrentIterator;
    
    /// Saved cache update flag
    bool UpdateCache;

public:
    /// Indicates what groups to iterate through.
    enum MODE
    {
        /// Iterate through the serial group and then through the parallel ones.
        ALL_GROUPS = 3,
        /// Iterate through the parallel groups, each with a set of scalar values.
        PARALLEL_GROUPS = 1,
        /// Iterate through the pins and sites of the serial group.
        SERIAL_GROUP = 2
    };
    
    /// Constructor
    /** Passing true to hw_sync for iterators that care about that will cause a
        wait at the end of the transactions for each segment to ensure the last
        one has been received by the hardware. 
        This is needed for instrument statements that require queuing a settling delay,
        such as Connect, Disconnect, ForceV, etc. The default value of that 
        parameter is false. **/
    UTL_SERIALIZER_ITER (UTL_SERIALIZER_BASE& serializer, bool hw_sync = false);

    /// Destructor
    ~UTL_SERIALIZER_ITER() 
        {if (CurrentIterator) delete CurrentIterator;}
    
    /// Returns a double RTV for a given criteria at every step of the iteration.
    double GetNewDoubleValue(int criterion_index)
        {return CurrentIterator->GetNewDoubleValue(criterion_index);}

    /// Returns a double property cache value for a given criteria at every step of the iteration.
    double GetOldDoubleValue(int criterion_index)
        {return CurrentIterator->GetOldDoubleValue(criterion_index);}

    /// Returns an integer RTV for a given criteria at every step of the iteration.
    int GetNewIntValue(int criterion_index)
        {return CurrentIterator->GetNewIntValue(criterion_index);}
    
    /// Returns an integer property cache for a given criteria at every step of the iteration.
    int GetOldIntValue(int criterion_index)
        {return CurrentIterator->GetOldIntValue(criterion_index);}
    
    /// Returns an unsigned RTV for a given criteria at every step of the iteration.
    unsigned GetNewUnsignedValue(int criterion_index)
        {return (unsigned)GetNewIntValue(criterion_index);}
    
    /// Returns an unsigned property cache value for a given criteria at every step of the iteration.
    unsigned GetOldUnsignedValue(int criterion_index)
        {return (unsigned)GetOldIntValue(criterion_index);}
    
    /// Returns a bool RTV for a given criteria at every step of the iteration.
    bool GetNewBoolValue(int criterion_index)
        {return (bool)GetNewIntValue(criterion_index);}
    
    /// Returns a bool property cache value for a given criteria at every step of the iteration.
    bool GetOldBoolValue(int criterion_index)
        {return (bool)GetOldIntValue(criterion_index);}
    
    /// Returns an IPinML at every step of the iteration.
    utl_IPinML GetIPinML()
        {return CurrentIterator->GetIPinML();}

    /// Returns an PinSrec at every step of the iteration (for pin/site serialization).
    const utl_PinSRec& GetPinSRec()
        {return CurrentIterator->GetPinSRec();}
    
    /// Starts the iterator.
    virtual void Begin(); 

    /// Starts the iterator. Allows to select which groups to iterate and to disable the cache update.
    void Begin(UTL_SERIALIZER_ITER::MODE mode, bool update_cache = true) 
        {Mode = mode; UpdateCache = update_cache; Begin();}
    
    /// Returns true if the iterator has reached its end. Switch to the next iterator if necessary.
    virtual bool End(); 
    
    /// Advances the iterator
    void Next() {CurrentIterator->Next();}
    
    /// Advance operators
    UTL_SERIALIZER_ITER& operator++ ()      {Next(); return *this;}
    UTL_SERIALIZER_ITER& operator++ (int)   {Next(); return *this;}
    
    MODE GetCurrentMode() {return CurrentMode;}
    
protected:
    /// Saved iteration mode
    MODE Mode;

    /// Current iteration mode (parallel or serial)
    MODE CurrentMode;
    
    /// Updates the property cache.
    virtual void UpdatePropertyCache() const;
};

inline UTL_SERIALIZER_ITER::UTL_SERIALIZER_ITER(UTL_SERIALIZER_BASE& serializer, bool hw_sync): 
        Serializer(serializer), Mode(ALL_GROUPS), CurrentMode(ALL_GROUPS),
        UpdateCache(true), CurrentIterator(NULL), HWSync(hw_sync) {}

/// This is a serializer iterator for pin groups with scalar values each.
class UTL_SERIALIZER_PARALLEL_ITER: public UTL_SERIALIZER_ITER_BASE
{
    /// Serializer info iterator:
    std::vector<UTL_PGID_AND_VALUES_PAIR>::const_iterator VectorIter;
    
    /// PinSRec pointer for the first pin of the current group. NULL if never queried.
    const utl_PinSRec* FirstPinSRec;

    /// Resource instance of the first pin/site of the current group. Valid only if FirstPinSRec is valid.    
    int FirstInstance;
    
    /// Obtains a valid instance for access to the property cache. 
    /** The instance of any channel of the current group will do. */
    int GetInstance()
        {if (!FirstPinSRec) GetPinSRec(); return FirstInstance;}
    
    /// Not applicable. 
    int GetPinIndex() {return 0;}

    /// Not applicable. 
    UTL::SITE GetSite() {return UTL::NO_SITES;}
    
public:
    /// Constructor
    UTL_SERIALIZER_PARALLEL_ITER (const UTL_SERIALIZER_BASE& serializer, bool hw_sync = false):
        UTL_SERIALIZER_ITER_BASE (serializer, hw_sync), FirstPinSRec(NULL) {Begin();}

    /// Returns a double value for a given criteria at every step of the iteration.
    double GetNewDoubleValue(int criterion_index)
        {return ((CriterionValueVector&)VectorIter->second)[criterion_index].GetDouble();}

    /// Returns an integer value for a given criteria at every step of the iteration.
    int GetNewIntValue(int criterion_index)
        {return ((CriterionValueVector&)VectorIter->second)[criterion_index].GetInt();}

    /// Returns an IPinML at every step of the iteration. 
    utl_IPinML GetIPinML()
    {
        utl_IPinML ipins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid(VectorIter->first));
        const utl_IPinML& fullipins = Serializer.GetIPins();
        ipins.SetFilter(fullipins.GetHWTypes()); 
        if (fullipins.IsRsrcFiltered())
            ipins.FilterToTesterBusRsrc(fullipins.GetFilteredTesterBusResource()); 
        return ipins;
    }
    
    /// Returns an SRec for the first pin/site in the group.
    const utl_PinSRec& GetPinSRec()
    {
        if (!FirstPinSRec) {
            FirstPinSRec = &(*(GetIPinML().Begin()));
            FirstInstance = FirstPinSRec->GetInstance();
        }    
        return *FirstPinSRec;
    }

    /// Starts the iterator.
    void Begin()
        {VectorIter = Serializer.GetPgidAndValuesPairs().begin();}

    /// Returns true if the iterator has reached its end.
    bool End()
        {return VectorIter == Serializer.GetPgidAndValuesPairs().end();}
    
    /// Advances the iterator.
    void Next()
        {++VectorIter; FirstPinSRec = NULL;}
};

/// This is a serializer iterator base for pin and site iteration.
/** It's meant to use the original Serializer pins after applying the PinsToSerialize
    list as a pin filter. It knows how to access the values, but the actual iteration
    needs to be done in a derived class. */
class UTL_SERIALIZER_PIN_SITE_ITER_BASE: public UTL_SERIALIZER_ITER_BASE
{
    /// Max site
    UTL::SITE MaxSite;
    
    /// Pointer to the RTV pointers per criterion and site.
    const void ** RTVPtrs;
    
public:
    /// Constructor
    UTL_SERIALIZER_PIN_SITE_ITER_BASE (const UTL_SERIALIZER_BASE& serializer, bool hw_sync = false):
        UTL_SERIALIZER_ITER_BASE (serializer, hw_sync)
        {RTVPtrs = Serializer.GetRunTimeValuePointers(MaxSite);}

    /// Returns a double value for a given criteria at every step of the iteration.
    double GetNewDoubleValue(int criterion_index);

    /// Returns an integer value for a given criteria at every step of the iteration.
    int GetNewIntValue(int criterion_index);
};

/// This is a serializer iterator for pin and site iteration.
/** It goes through the original pins and skips those that are not part of the
    list for serialization by pin and site. It's done this way as opposed to
    iterating the latter list because the user data is tied positionally to
    the original pin list. */
class UTL_SERIALIZER_PIN_SITE_ITER: public UTL_SERIALIZER_PIN_SITE_ITER_BASE
{
    /// Pin iterator
    utl_IPinMLIter PinIterator;

    /// Obtains a valid instance for access to the property cache. 
    int GetInstance()
        {return (*PinIterator).GetInstance();}

    /// Obtains the current pin_index for access to non-scalar RTVs.
    int GetPinIndex()
        {return (*PinIterator).GetPinIndex();}

    /// Obtains the current site for access to non-scalar RTVs. 
    UTL::SITE GetSite()
        {return (*PinIterator).GetSite();}
    
    /// Skip any parallel pins and advance the iterator as many times as necessary:
    void SkipParallelPins();

public:
    /// Constructor
    UTL_SERIALIZER_PIN_SITE_ITER (const UTL_SERIALIZER_BASE& serializer, bool hw_sync = false):
        UTL_SERIALIZER_PIN_SITE_ITER_BASE (serializer, hw_sync) {Begin();}

    /// Returns an IPinML for the current pin - probably not needed.
    utl_IPinML GetIPinML()
    {
        utl_IPinML ipins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((*PinIterator).GetPgid()));
        const utl_IPinML& fullipins = Serializer.GetIPins();
        ipins.SetFilter(fullipins.GetHWTypes()); 
        if (fullipins.IsRsrcFiltered())
            ipins.FilterToTesterBusRsrc(fullipins.GetFilteredTesterBusResource()); 
        return ipins;
    }
    
    /// Returns an PinSrec at every step of the iteration (for pin/site serialization).
    const utl_PinSRec& GetPinSRec()
        {return *PinIterator;}

    /// Starts the iterator.
    void Begin()
        {PinIterator = Serializer.GetIPins().Begin(); SkipParallelPins();}

    /// Returns true if the iterator has reached its end.
    bool End()
        {return PinIterator.End();}
    
    /// Advances the iterator.
    void Next()
        {++PinIterator; SkipParallelPins();}
};

/// This is a Phoenix bus (DMDx) serializer iterator for parallel and serial pins and sites.
/** See the UTL_SERIALIZER documentation for details on the usage. */
class UTL_SERIALIZER_PHX_ITER: public UTL_SERIALIZER_ITER
{
public:
    /// Constructor
    /** Passing true to hw_sync will cause a wait at the end of the transactions
        for each segment to ensure the last one has been received by the hardware. 
        This is needed for instrument statements that require queuing a settling delay,
        such as Connect, Disconnect, ForceV, etc. The default value of that 
        parameter is false. **/
    UTL_SERIALIZER_PHX_ITER (UTL_SERIALIZER_BASE& serializer, bool hw_sync = false):
        UTL_SERIALIZER_ITER (serializer, hw_sync) {} 
         
    /// Starts the iterator.
    void Begin(); 

    /// Starts the iterator. Allows to select which groups to iterate and to disable the cache update.
    void Begin(UTL_SERIALIZER_ITER::MODE mode, bool update_cache = true) 
        {UTL_SERIALIZER_ITER::Begin(mode, update_cache);}

    /// Returns true if the iterator has reached its end.
    bool End();

    /// Returns a tester bus Resource object for the current pin(s):
    const LTXC::Core::Resource& GetResource() const
        {return CurrentIterator->GetResource();}

    /// Returns a tester bus Register object for HW access preset with the current pin(s):
    LTXC::Core::Register& GetRegister()
        {return CurrentIterator->GetRegister();}
};

/// This is a Phoenix (DMDx) serializer iterator for pin groups with scalar values each.
/** It's an extension to the standard parallel pin group iterator with the 
    addition of a nested segment iterator. */
class UTL_SERIALIZER_PHX_PARALLEL_ITER: public UTL_SERIALIZER_PARALLEL_ITER
{
    /// Tester bus Register object
    LTXC::Core::Register& Reg;
    
    /// Current IPinML
    utl_IPinML IPins;

    /// Resource object to iterate
    LTXC::Core::Resource Rsrc;
    
    /// Segment iterator pointer
    LTXC::Core::SegmentRsrcIter* SegmentIter;
    
    /// Valid segment flag to help determine the end of a non-empty segment for HW sync purposes.
    bool IsSegmentValid;
    
    /// Starts the segment iterator and sets the register object.
    void BeginSegment()
    {
        if (SegmentIter) delete SegmentIter;

        IPins = UTL_SERIALIZER_PARALLEL_ITER::GetIPinML();
        Rsrc = IPins.GetFilteredTesterBusResource();
        SegmentIter = new LTXC::Core::SegmentRsrcIter(Rsrc);

        IsSegmentValid = false;
        for(; !SegmentIter->atEnd(); ++(*SegmentIter)) {
            IPins.FilterToTesterBusRsrc(**SegmentIter);
            if (IPins.Begin()->Valid()) {
                Reg.setResource(**SegmentIter);
                IsSegmentValid = true;
                return;
            }
        }
    }

    /// Advances the segment iterator and sets the register object. 
    /** Generates a sync event for the outgoing segment if enabled. 
        Returns true if the next segment is valid. */
    bool NextSegment();

public:
    /// Constructor
    UTL_SERIALIZER_PHX_PARALLEL_ITER (const UTL_SERIALIZER_BASE& serializer, bool hw_sync):
        UTL_SERIALIZER_PARALLEL_ITER (serializer, hw_sync), 
        SegmentIter (NULL), IsSegmentValid (false),
        Reg (LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister()) 
        {if (!UTL_SERIALIZER_PARALLEL_ITER::End()) BeginSegment();} 

    // Destructor
    ~UTL_SERIALIZER_PHX_PARALLEL_ITER()
        {if (SegmentIter) delete SegmentIter;}    

    /// Starts the iterator.
    void Begin()
    {
        UTL_SERIALIZER_PARALLEL_ITER::Begin(); 
        if (!UTL_SERIALIZER_PARALLEL_ITER::End()) BeginSegment();
    }

    /// Returns true if the iterator has reached its end.
    bool End()
        {return UTL_SERIALIZER_PARALLEL_ITER::End();} 
        
    /// Advances the iterator.
    void Next()
    {
        if (!NextSegment())
        {
            UTL_SERIALIZER_PARALLEL_ITER::Next();
            if (!UTL_SERIALIZER_PARALLEL_ITER::End()) 
                BeginSegment();
        }
    }

    /// Returns a tester bus Resource object for the current pin(s).
    virtual const LTXC::Core::Resource& GetResource() const
        {return **SegmentIter;}

    /// Returns a tester bus Register object for HW access preset with the current pin(s).
    virtual LTXC::Core::Register& GetRegister()
        {return Reg;}

    utl_IPinML GetIPinML() 
    {
        return IPins;
    }
};

/// This is a Phoenix (DMDx) serializer iterator for pin and site iteration.
class UTL_SERIALIZER_PHX_PIN_SITE_ITER: public UTL_SERIALIZER_PIN_SITE_ITER
{
    /// Tester bus Register object
    LTXC::Core::Register& Reg;
    
    /// Resource object to return as necessary
    LTXC::Core::Resource Rsrc;
    
    /// Valid segment flag to help determine the end of a non-empty segment for HW sync purposes.
    bool IsSegmentValid;
    
    /// Sets the current resource to Reg.
    void SetResource()
    {
        if (UTL_SERIALIZER_PIN_SITE_ITER::End()) return;
        Rsrc = GetPinSRec().GetTesterBusResourceItem();
        Reg.setResource(Rsrc);
        IsSegmentValid = true;
    }
    
public:
    /// Constructor
    UTL_SERIALIZER_PHX_PIN_SITE_ITER (const UTL_SERIALIZER_BASE& serializer, bool hw_sync):
        UTL_SERIALIZER_PIN_SITE_ITER (serializer, hw_sync), IsSegmentValid (false),
        Reg (LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister()) 
        {SetResource();}    

    /// Starts the iterator.
    void Begin()
        {UTL_SERIALIZER_PIN_SITE_ITER::Begin(); SetResource();}

    /// Returns true if the iterator has reached its end.
    bool End();
    
    /// Advances the iterator.
    void Next()
        {UTL_SERIALIZER_PIN_SITE_ITER::Next(); SetResource();}

    /// Returns a tester bus Resource object for the current pin(s).
    virtual const LTXC::Core::Resource& GetResource() const
        {return Rsrc;}

    /// Returns a tester bus Register object for HW access preset with the current pin(s).
    virtual LTXC::Core::Register& GetRegister()
        {return Reg;}

    utl_IPinML GetIPinML() 
    {
        utl_IPinML ipins(UTL_SERIALIZER_PIN_SITE_ITER::GetIPinML());
        ipins.FilterToTesterBusRsrc(Rsrc);
        return ipins;
    }
};

