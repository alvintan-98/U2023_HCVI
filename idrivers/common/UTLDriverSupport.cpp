#include <iostream>
#include <UTLDriverSupport.h>
#include <stdexcept>
#include <UTLTempPgidCache.h>
#include <dev/UTLPropertyPM1D.h>
#include <BaseObjSupport.h>
#include <sys/time.h>
#include <Profiler/Region_Timer.hxx>

using namespace std;
using namespace UTL;

//#define DEBUG_SERIALIZER
#ifdef DEBUG_SERIALIZER
static timeval tv;

static void start_timer ()
    {gettimeofday(&tv, NULL);}
    
static float stop_timer ()
{
    timeval tve;
    gettimeofday(&tve, NULL);
    return tve.tv_sec - tv.tv_sec + float(tve.tv_usec - tv.tv_usec)/1e6;
}    
#endif

//
// helper stream insertion operators for debug output
ostream &operator<< (ostream &out, set<int> pins)
{
    out << "(";
    for (set<int>::iterator pinsItr = pins.begin(); pinsItr != pins.end(); ++pinsItr)
        out << *pinsItr << ",";
    out << ")";
    return out;
}
ostream &operator<< (ostream &out, vector<int> pins)
{
    out << "(";
    for (vector<int>::iterator pinsItr = pins.begin(); pinsItr != pins.end(); ++pinsItr)
        out << *pinsItr << ",";
    out << ")";
    return out;
}

// The constructor takes the original list of pins and the number of criteria we can use to presize the array
UTLParallelWriteHelper::
UTLParallelWriteHelper(const utl_IPinML& pins, int numCriteria_arg) : numCriteria(numCriteria_arg)
{
    values.reserve (1000);
    pgids.reserve(1000);
    nonHomogeneousPins.reserve(1000);
    pgidToIndexLookup.resize(16384, -1);
    type.resize(numCriteria_arg);
    matchValue.resize(numCriteria_arg);
    // store the original pgid and the list of pins it contains. This is the most likely existing pinlist
    // we will need to write, so we check before creating a temporary pinlist with the same contents.
    originalPgid = pins.GetPgid();
    set<int> originalPinSet;
    for (utl_IPinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr )
        originalPinSet.insert ((*pItr).GetPgid());

    originalPinList = vector<int> ( originalPinSet.begin(), originalPinSet.end());
}

int UTLParallelWriteHelper::
GetIntValue (int criteriaIdx, int pgidIdx)
{
    try
    {
        return (int)m_pgidlist.at(pgidIdx).second.at(criteriaIdx);
    }
    catch ( exception &e )
    {
        throw runtime_error ("UTLParallelWriteHelper::GetIntValue illegal parameters.");
    }
    return -1;
}

double UTLParallelWriteHelper::
GetDoubleValue (int criteriaIdx, int pgidIdx)
{
    try
    {
        return m_pgidlist.at(pgidIdx).second.at(criteriaIdx);
    }
    catch ( exception &e )
    {
        ostringstream errmsg;
        errmsg << "UTLParallelWriteHelper::GetDoubleValue illegal parameters. criteriaIdx =" << criteriaIdx << " pgidIdx=" << pgidIdx << endl;
        throw runtime_error (errmsg.str().c_str());
    }
    return -1.0;
}

utl_IPinML UTLParallelWriteHelper::
GetIPinML (int pgidIdx)
{
    int pgid = GetPgid (pgidIdx);
    UTL::PinML pgidPinML = UTL_GetPinMLFromPgid (pgid);
    utl_IPinML rval = UTL_GetInternalPinML(pgidPinML);
    return rval;
}

//
// get the pgid for this pgidIdx
int UTLParallelWriteHelper::
GetPgid (int pgidIdx)
{
    try
    {
        return m_pgidlist.at(pgidIdx).first;
    }
    catch ( exception &e )
    {
        throw runtime_error ("UTLParallelWriteHelper::GetPgid illegal parameters.");
    }
    return -1;
}

//
// get the internal pin ml for the non-homogeneous pin list
utl_IPinML UTLParallelWriteHelper::
GetNonHomogeneousPins ()
{
    if (m_nonHomogeneousPinlist >= 0)
    {
        UTL::PinML pgidPinML = UTL_GetPinMLFromPgid (m_nonHomogeneousPinlist);
        return  UTL_GetInternalPinML(pgidPinML);
    }
    else
        return utl_IPinML();
}

// get the number of pgids in the list
int UTLParallelWriteHelper::
GetNumPgid()
{
    return(m_pgidlist.size());
}

//
// This is where the heavy lifting is done for this algorithm. The list of ranges is gotten from
// each of the criteria and the pin lists are permuted together. e.g.
// If criteria 1 had two values: 1.0 on pins 1, 2, 3, 4 and 2.0 on 5, 6, 7, 8
// and criteria 2 had two values: 1.5 on pins 1, 2, 5, 6 and 2.5 on pins 3, 4, 7, 8
// Then the permutations would be (1.0, 1.5) on pins 1, 2 (1.0, 2.5) on pins 3, 4 
//                                (2.0, 1.5) on pins 5, 6 and (2.0, 2.5) on pins 7, 8
// Once all of the permutation have been calculated, a pgid is generated for each pin list
// also, the non-homogeneous pins for all criteria are summed into one list.
void UTLParallelWriteHelper::
CalculatePgidList()
{
    Region_Timer rt ("UTLParallelWriteHelper::CalculatePgidList", __FILE__, __LINE__, 0);
    m_pgidlist.clear();
    try
    {
        map <vector<CriterionValue>, vector<int> > valuesToPinlistMap;
        vector <int> nonHomogeneousPinvector;
        int numPins = pgids.size();
        vector<CriterionValue> pgidValues(numCriteria);
        for (int ii = 0; ii < numPins; ii++)
        {
            // Build a vector of the match values for each criteria
            int pgid = pgids[ii];
            bool skipPin = false;
            for (int jj = 0; jj < numCriteria && !skipPin; jj++)
            {
                const CriterionValue &thisValue = values[ii][jj];
                const CriterionType &matchType = type[jj];
                const CriterionValue &thisMatchValue = matchValue[jj];
                if (nonHomogeneousPins[ii] && matchType != Ignore) // this pin's values are non-homogeneous
                {
                    nonHomogeneousPinvector.push_back(pgid); // save the pgid and skip this pin
                    skipPin = true;
                }
                else if (matchType == AllTheSame || (matchType == EqualsValue && thisMatchValue == thisValue))
                    pgidValues[jj] = thisValue; // store the match value
                else if (matchType == Ignore || (matchType == NotEqual && thisMatchValue != thisValue))
                    pgidValues[jj] = -1; // don't care, make the match value -1
                else
                    skipPin = true; // skip this pin entirely
            }
            if (!skipPin)
            {
                // now that we have a vector of the criteria match values, add it to a map
                // along with the pgid. We will be building a vector of pgids with the same
                // list of match values per criteria
                map<vector<CriterionValue>, vector<int> >::iterator lb = valuesToPinlistMap.lower_bound(pgidValues);
                // found the requested pin list already in the cache
                if (lb != valuesToPinlistMap.end() && pgidValues == lb->first)
                {
                    lb->second.push_back(pgid);
                }
                else
                {
                    vector<int> pinlist;
                    pinlist.reserve(100);
                    pinlist.push_back(pgid);
                    valuesToPinlistMap.insert ( make_pair (pgidValues, pinlist) );
                }
            }
        }
        //
        // Now generate pgids for each of the pinlists
        int temp_pgid_count = 2; // Start with 2 (arbit) to keep those many pgid reserved for other usage
        for (map <vector<CriterionValue>, vector<int> >::iterator valuesToPinlistMapItr = valuesToPinlistMap.begin(); valuesToPinlistMapItr != valuesToPinlistMap.end(); valuesToPinlistMapItr++)
        {
            vector<CriterionValue> pgidValues = valuesToPinlistMapItr->first;
            vector<int> pinlist = valuesToPinlistMapItr->second;
            sort (pinlist.begin(), pinlist.end());
            //
            // first check to see if this pinlist is the same as the original pinlist that was passed in
            if (pinlist == originalPinList)
            {   // it was, just add the original pgid to the list
                m_pgidlist.push_back ( PgidlistEntry (originalPgid, pgidValues) );
            }

            //
            // Does the number of pins in the list exceed the min size to create a temp pinlist? (limited to GetCacheLimit() size to protect over-writing)
            // NOTE: For cases where unique values are more than GetCacheLimit(), excess unique values will be flattended out and written individually.
            //       This is done since UTLTempPgidCache maintains fixed number (GetCacheLimit()) of pgid and uses them in earliest use fashion, as there is no usage count to avoid performance overhead.
            //       Without the check against the limit for excessing unique values, it used to over-write the temp pgid. with new content before its been used by SERIALIZER.
            else if ((pinlist.size() > MIN_PINLIST) && (temp_pgid_count < UTLTempPgidCache::GetCacheLimit()))
            {   // yes, create a temporary pgid
                int pgid = UTLTempPgidCache::GetInstance()->GetPgid(pinlist); // create a pgid for the pin list
                ++temp_pgid_count;
                m_pgidlist.push_back ( PgidlistEntry (pgid, pgidValues));
            }
            else
            {   // just add each individual pin to the list
                for (vector<int>::const_iterator pinItr = pinlist.begin(); pinItr != pinlist.end(); pinItr++)
                {
                    m_pgidlist.push_back ( PgidlistEntry (*pinItr, pgidValues));
                }
            }
        }
        m_nonHomogeneousPinlist = -1;
        //
        // build the list of nonHomogeneousPins
        if (nonHomogeneousPinvector.size() > 0)
        {
            sort (nonHomogeneousPinvector.begin(), nonHomogeneousPinvector.end());
            if (nonHomogeneousPinvector == originalPinList)
                m_nonHomogeneousPinlist = originalPgid;
            else
                m_nonHomogeneousPinlist = UTLTempPgidCache::GetInstance()->GetPgid(nonHomogeneousPinvector); // create a pgid for the pin list
        }
//      DumpPgidlist ();
    }
    catch (exception &err)
    {
        throw runtime_error ("UTLParallelWriteHelper::CalculatePgids() internal error.");
    }
}

void UTLParallelWriteHelper::
DumpPgidlist ()
{
    cout << "Dumping Pgidlist" << endl;

    for (int ii = 0; ii < m_pgidlist.size(); ii++)
    {
        cout << "values{";
        for (int jj = 0; jj < m_pgidlist[ii].second.size(); jj++)
        {
            cout << (double)(m_pgidlist[ii].second[jj]) << ",";
        }
        cout << "} ";
        cout << " pins " << m_pgidlist[ii].first;
        if (m_pgidlist[ii].first == originalPgid)
            cout << " (original pgid)";
        cout << endl;
    }
    if (m_nonHomogeneousPinlist != -1)
        std::cout << "Non-homogeneous pins list: " << m_nonHomogeneousPinlist << endl;
}

const int UTLParallelWriteHelper::MIN_PINLIST = 3; // smallest size of pinlist that we will create a new pgid for

///////////////////////////// Serialization Criteria ///////////////////////////

void UTL_SERIALIZE_CRITERIA::AddInt (int criterion_id, 
	UTL_CRITERION_TYPE type, UTL_PROPERTY* property, int match_reference)
{
    bool duplicateProperty = false;
    if (property) {
        if ( !(property->GetValueType() & (UTL_PROPERTY_VALUE_ENUM | UTL_PROPERTY_VALUE_INT)) ) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "AddInt() serialization criteria driver property value type mismatch.",
                NO_SITES, "Property ID", IntS(property->GetID()), "Property ValueType", UnsignedS(property->GetValueType()), __FILE__, __LINE__);
            return;
        }
        HasProperty = true;
        duplicateProperty = std::any_of(Criteria.begin(), Criteria.end(), IsDuplicateProperty(property));
    }
    if (Criteria.size() <= criterion_id)
        Criteria.resize (criterion_id + 1);
    Criteria[criterion_id] = UTL_SERIALIZE_CRITERION (type, property, match_reference, duplicateProperty);
    if ((type != UTL_CRITERION_SCALAR) && (type != UTL_CRITERION_CONSTANT))
        IsScalar = false;
    HasDuplicateProperties |= duplicateProperty;
}                 

void UTL_SERIALIZE_CRITERIA::AddUnsigned (int criterion_id, 
    UTL_CRITERION_TYPE type, UTL_PROPERTY* property, unsigned match_reference)
{
    bool duplicateProperty = false;
    if (property) {
        if ( !(property->GetValueType() & UTL_PROPERTY_VALUE_UNSIGNED) ) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "AddUnsigned() serialization criteria driver property value type mismatch.",
                NO_SITES, "Property ID", IntS(property->GetID()), "Property ValueType", UnsignedS(property->GetValueType()), __FILE__, __LINE__);
            return;
        }
        HasProperty = true;
        duplicateProperty = std::any_of(Criteria.begin(), Criteria.end(), IsDuplicateProperty(property));
    }
    if (Criteria.size() <= criterion_id)
        Criteria.resize (criterion_id + 1);
    Criteria[criterion_id] = UTL_SERIALIZE_CRITERION (type, property, match_reference, duplicateProperty);    
    if ((type != UTL_CRITERION_SCALAR) && (type != UTL_CRITERION_CONSTANT))
        IsScalar = false;
    HasDuplicateProperties |= duplicateProperty;
}                 

void UTL_SERIALIZE_CRITERIA::AddDouble (int criterion_id, 
	UTL_CRITERION_TYPE type, UTL_PROPERTY* property, double match_reference)
{
    bool duplicateProperty = false;
    if (property) {
        if ( !(property->GetValueType() & UTL_PROPERTY_VALUE_FLOAT) ) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "AddDouble() serialization criteria driver property value type mismatch.",
                NO_SITES, "Property ID", IntS(property->GetID()), "Property ValueType", UnsignedS(property->GetValueType()), __FILE__, __LINE__);
            return;
        }
        HasProperty = true;
        duplicateProperty = std::any_of(Criteria.begin(), Criteria.end(), IsDuplicateProperty(property));
    }
    if (Criteria.size() <= criterion_id)
        Criteria.resize (criterion_id + 1);
    Criteria[criterion_id] = UTL_SERIALIZE_CRITERION (type, property, match_reference, duplicateProperty);    
    if ((type != UTL_CRITERION_SCALAR) && (type != UTL_CRITERION_CONSTANT))
        IsScalar = false;
    HasDuplicateProperties |= duplicateProperty;
}                 

void UTL_SERIALIZE_CRITERIA::AddBool (int criterion_id, 
	UTL_CRITERION_TYPE type, UTL_PROPERTY* property, bool match_reference)
{
    bool duplicateProperty = false;
    if (property) {
        if ( !(property->GetValueType() & UTL_PROPERTY_VALUE_BOOL) ) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "AddBool() serialization criteria driver property value type mismatch.",
                NO_SITES, "Property ID", IntS(property->GetID()), "Property ValueType", UnsignedS(property->GetValueType()), __FILE__, __LINE__);
            return;
        }
        HasProperty = true;
        duplicateProperty = std::any_of(Criteria.begin(), Criteria.end(), IsDuplicateProperty(property));
    }
    if (Criteria.size() <= criterion_id)
        Criteria.resize (criterion_id + 1);
    Criteria[criterion_id] = UTL_SERIALIZE_CRITERION (type, property, match_reference, duplicateProperty);    
    if ((type != UTL_CRITERION_SCALAR) && (type != UTL_CRITERION_CONSTANT))
        IsScalar = false;
    HasDuplicateProperties |= duplicateProperty;
}                 

///////////////////////////// Serializer Base //////////////////////////////////

bool UTL_SERIALIZER_BASE::CheckRedundancy = true;

UTL_SERIALIZER_BASE::UTL_SERIALIZER_BASE (const utl_IPinML& pins, 
                                const UTL_SERIALIZE_CRITERIA& criteria, bool allow_temp_pingroups)
  : IPins(pins), Criteria(criteria), Resolved(false),
    NumCriteria(criteria.GetNumCriteria()), 
    NumPins(pins.GetNumPins()), ScalarValues(NumCriteria),
    AllValuesScalar(true), RTVPointersPerCriteriaAndSite(NULL),
    RTVValuesScalar(true), AllowTempPinGroups(allow_temp_pingroups)
{
    // Get the original PinML:
    Pins = UTL_GetPinMLFromPgid(IPins.GetPgid());
}

UTL_SERIALIZER_BASE::~UTL_SERIALIZER_BASE ()
{
}

void UTL_SERIALIZER_BASE::Reset ()
// Resets the serializer structures for a new Resolve.
{
    Resolved = false;
    AllValuesScalar = RTVValuesScalar = true;
    PinsToSerialize.Erase();
    PgidAndValuesPairs.clear();
    
    for (CriterionValueVector::iterator pscalar = ScalarValues.begin(); pscalar != ScalarValues.end(); ++pscalar)
        pscalar->SetInvalid();
}

double UTL_SERIALIZER_BASE::GetNewDoublePinSiteValue(int criterion_index) const
{
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
        "GetNewDoublePinSiteValue() needs implementation in the derived class.",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);

    return (0.0);
}

int UTL_SERIALIZER_BASE::GetNewIntPinSiteValue(int criterion_index) const
{
    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
            "GetNewIntPinSiteValue() needs implementation in the derived class.",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);

    return (0);
}


//////////////////////////////// Serializer ////////////////////////////////////

UTL_SERIALIZER::UTL_SERIALIZER (const utl_IPinML& pins, 
                                const UTL_SERIALIZE_CRITERIA& criteria, bool allow_temp_pingroups)
  : UTL_SERIALIZER_BASE(pins, criteria, allow_temp_pingroups)
{
    RunTimeValues = (const BasicVar**) calloc(NumCriteria, sizeof (BasicVar*));

    PinInfo = new PER_PIN_INFO[NumPins];
    if (!Criteria.IsRedundant())
    {
        PER_PIN_INFO* pinfo = PinInfo;
        for (PER_PIN_INFO* pinfo_end = pinfo + NumPins; pinfo < pinfo_end; ++pinfo)
            pinfo->IsRedundant = false;
    }
    
    // Reserve space for a number of pins for efficiency reasons. The vector
    // can grow beyond that if necessary.
    PgidAndValuesPairs.reserve(1000);
}

UTL_SERIALIZER::~UTL_SERIALIZER ()
{
    if (RTVPointersPerCriteriaAndSite)
        free (RTVPointersPerCriteriaAndSite);
    if (RunTimeValues) 
       free (RunTimeValues);
    delete [] PinInfo;
}

void UTL_SERIALIZER::Reset ()
// Resets the serializer structures for a new Resolve.
{
    UTL_SERIALIZER_BASE::Reset();
    
    if (RTVPointersPerCriteriaAndSite)
    {
        free (RTVPointersPerCriteriaAndSite);
        RTVPointersPerCriteriaAndSite = NULL;
    }

    const BasicVar** pvalue = RunTimeValues;
    for (int i = 0; i < NumCriteria ; ++i, ++pvalue)
        *pvalue = NULL;

    PER_PIN_INFO* pinfo = PinInfo;
    bool redundant = Criteria.IsRedundant();
    for (PER_PIN_INFO* pinfo_end = pinfo + NumPins; pinfo < pinfo_end; ++pinfo)
    {
        pinfo->Pgid = -1;
        pinfo->IsHomogenous = true;
        pinfo->IsRedundant = redundant;
        pinfo->Values.clear();
    }
}

template<class ValType, class PropType> 
void UTL_SERIALIZER::AddPinInfoFromScalarRTV (PER_PIN_INFO* pininfo, int instance, 
    							  const UTL_SERIALIZE_CRITERION* criterion,	
								  int criterion_index, ValType value)
// Adds a value to PinInfo in the case of a scalar rt value. 
// Check for redundancy with the property associated with the criterion.                                
{
	// Check if the rt value is redundant with the property cache:
    PropType* property = (PropType*)(criterion->Property);
    if (property)
    {
    	if (!property->IsRedundant(instance, value))
    		pininfo->IsRedundant = false;
    }
    else        
    	pininfo->IsRedundant = false;

    // Save the value:
    pininfo->Values[criterion_index] = value;
}    

template<class ValType, class PropType> 
void UTL_SERIALIZER::AddPinInfoFromRTV (PER_PIN_INFO* pininfo, int instance,
			    					    const UTL_SERIALIZE_CRITERION* criterion,	
										int criterion_index, ValType value)
// Adds a value to PinInfo in the case of an rt value.
// Check if the value is homogenous for the given pin.
// Check for redundancy with the property associated with the criterion.                                
{
	// Check if the rt value is redundant with the property cache:
    PropType* property = (PropType*)(criterion->Property);
    if (property)
    {
    	if (!property->IsRedundant(instance, value))
    		pininfo->IsRedundant = false;
    }
    else        
   		pininfo->IsRedundant = false;

	// Bail out if the pin exists and is not homogenous already:
    if (!pininfo->IsHomogenous) return;
    
    // Save the value if it's new, otherwise check if it's homogenous:
    CriterionValue& existing_value = pininfo->Values[criterion_index];
    if (!existing_value.Valid())
	    existing_value = value;
    else if (existing_value != value)
    	pininfo->IsHomogenous = false;
}    

template<class ValType, class PropType> 
void UTL_SERIALIZER::AddPinInfoFromScalarCache (PER_PIN_INFO* pininfo, int instance, 
    							    const UTL_SERIALIZE_CRITERION* criterion,	
									int criterion_index, CriterionValue& value)
// Adds a value to PinInfo in the case of a non-rt value, i.e from cache.
// Check if the value is homogenous for the given pin.
// Checks if the property cache is scalar for all pins.
{
    // Get the pin value:
    CriterionValue& existing_value = pininfo->Values[criterion_index];

	// Get the property:
    PropType* property = (PropType*)(criterion->Property);

	// Check if the value is redundant for a constant criteria with no RTV
    // and if so, save the match reference value as the RTV:
    if (criterion->Type == UTL_CRITERION_CONSTANT)
    {
    	const CriterionValue& match_reference = criterion->MatchReference;
        if (!property->IsRedundant(instance, (ValType)match_reference))
   			pininfo->IsRedundant = false;
        existing_value = match_reference;
        return;
    }              

	// Check if the property value is scalar for all pins. 
    // Save it the first time.
	ValType property_value = property->GetCache(instance);
    if (!value.Valid())
    	value = property_value; 
    else if (value != property_value)  
        	AllValuesScalar = false;

	// Bail out if the pin exists and is not homogenous already:
    if (!pininfo->IsHomogenous) return;
    
    // Save the value if it's new, otherwise check if it's homogenous:
    if (!existing_value.Valid())
	    existing_value = property_value;
    else if (existing_value != property_value)
    	pininfo->IsHomogenous = false;
}    

template<class ValType, class PropType> 
void UTL_SERIALIZER::AddPinInfoFromScalarCacheNoRedundancy (
	PER_PIN_INFO* pininfo, int instance, PropType* property, 
    int criterion_index, CriterionValue& value)
// Adds a value to PinInfo in the case of a non-rt value, i.e from cache.
// Checks if the value is homogenous for the given pin.
// Checks if the property cache is scalar for all pins.
// Does not perform a redundancy check.
{
    // Get the pin value:
    CriterionValue& existing_value = pininfo->Values[criterion_index];

	// Check if the property value is scalar for all pins. 
    // Save it the first time.
	ValType property_value = property->GetCache(instance);
    if (!value.Valid())
    	value = property_value; 
    else if (value != property_value)  
        	AllValuesScalar = false;

	// Bail out if the pin exists and is not homogenous already:
    if (!pininfo->IsHomogenous) return;
    
    // Save the value if it's new, otherwise check if it's homogenous:
    if (!existing_value.Valid())
	    existing_value = property_value;
    else if (existing_value != property_value)
    	pininfo->IsHomogenous = false;
}    

template<class ValType, class PropType> 
void UTL_SERIALIZER::AddPinInfoFromCache (PER_PIN_INFO* pininfo, int instance, 
    				const UTL_SERIALIZE_CRITERION* criterion, int criterion_index)
// Adds a value to PinInfo in the case of a non-rt value.                                 
// Check if the value is homogenous for the given pin.
{
	// Bail out if the pin exists and is not homogenous already:
    if (!pininfo->IsHomogenous) return;
    
    // Get the pin value:
    CriterionValue& existing_value = pininfo->Values[criterion_index];

	// Get the property:
    PropType* property = (PropType*)(criterion->Property);

	// Check if the value is redundant for a matching criteria with no RTV
    // and if so, save the match reference value as the RTV:
    if (criterion->Type == UTL_CRITERION_CONSTANT)
    {
    	const CriterionValue& match_reference = criterion->MatchReference;
        if (!property->IsRedundant(instance, (ValType)match_reference))
   			pininfo->IsRedundant = false;
        existing_value = match_reference;
        return;
    }              

    // Save the property value if it's new, otherwise check if it's homogenous:
	ValType property_value = property->GetCache(instance);
    if (!existing_value.Valid())
	    existing_value = property_value;
    else if (existing_value != property_value)
    	pininfo->IsHomogenous = false;
}    

bool UTL_SERIALIZER::ExamineRTVsForScalars (
						std::vector<CriterionValue>& scalar_values)
// Looks for scalar RTVs.                        
{
    int 									criterion_index;
    CriterionValueVector::iterator   		valiter;
    const BasicVar** 						rtvptrptr;
    const BasicVar* 						rtvptr;

    for (criterion_index = 0, 
         rtvptrptr = RunTimeValues, valiter = scalar_values.begin(); 
         criterion_index < NumCriteria; ++criterion_index, ++rtvptrptr, ++valiter)
    {     
        rtvptr = *rtvptrptr;
    	if (rtvptr) // We have a run-time value for this criterion
        {
        	if (!RTVValuesScalar) continue;
        	if (rtvptr->GetDataConfig() == SV_SCALAR_S)  // and it's scalar
        		switch (rtvptr->GetType())
            	{
        			case SV_FLOAT: 
	    				(*valiter) = rtvptr->GetFloatM1D().GetScalarValue();       
                		break;
	        		case SV_ENUM: 
		    			(*valiter) = rtvptr->GetEnumM1D().GetScalarValue();       
        	        	break;
	        		case SV_INT: 
		    			(*valiter) = rtvptr->GetIntM1D().GetScalarValue();       
        	        	break;
        			case SV_UINT: 
	    				(*valiter) = (int)rtvptr->GetUnsignedM1D().GetScalarValue();       
                		break;
        			default: // Bool 
	    				(*valiter) = (int)rtvptr->GetBoolM1D().GetScalarValue();       
        		}
        	else
            {
	        	AllValuesScalar = RTVValuesScalar = false; // Continue anyway for the following error check:
    	}
        }
        else
        {
        	// Get scalar RTVs from constant criteria:
		    const UTL_SERIALIZE_CRITERION& criterion = Criteria.Get(criterion_index);
            if (IsRTVScalar() && criterion.Type == UTL_CRITERION_CONSTANT)
	    		(*valiter) = criterion.MatchReference;
            else if (!criterion.Property)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "A serialization criteria is without a run-time value and a driver property.", 
					NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }    
        }    
    }    
    return true;
}

void UTL_SERIALIZER::ProcessScalarValues (
						std::vector<CriterionValue>& scalar_values)
// This assumes the RTVs are scalar. It looks for scalar non-RTVs.                        
// THIS METHOD IS CRUCIAL FOR THE PARALLEL TEST EFFICIENCY PERFORMANCE.
// BE VERY CAREFUL WITH ANY CHANGES. PLEASE NO UNNECESSARY VARIABLES AND CASES 
// IN THE PIN/SITE LOOPS.
{
    int 							criterion_index, instance;
    CriterionValueVector::iterator  valiter;
    const BasicVar** 				rtvptrptr;
	PER_PIN_INFO* 					pininfo;
	const UTL_SERIALIZE_CRITERION*  criterion;     
    
    // Build the PinInfo array (values for each pin):
	for (utl_IPinMLIter piter = IPins.Begin(); !piter.End(); ++piter)
    {
   		instance = (*piter).GetInstance();

		// If it's a new pin, resize the values and save the Pgid:
        // Note that a pin can be skipped if filtered out for a given site.
    	pininfo = &PinInfo[(*piter).GetPinIndex()];
    	if (pininfo->Pgid < 0)
    	{
    		pininfo->Pgid = (*piter).GetPgid();
	        pininfo->Values.resize(NumCriteria);
        }    
        	
    	for (criterion_index = 0, valiter = scalar_values.begin(),
        	 rtvptrptr = RunTimeValues; criterion_index < NumCriteria;
             ++criterion_index, ++valiter, ++rtvptrptr)
        {     
        	criterion = &(Criteria.Get(criterion_index));
        	switch (criterion->ValueType)
    	    {
        		case UTL_SERIALIZE_CRITERION::DOUBLE_VALUE: 
					if (*rtvptrptr)
	                    AddPinInfoFromScalarRTV<double, UTL_PROPERTY_FLOAT_PM1D> 
                        	(pininfo, instance, criterion, criterion_index, 
                            (*valiter).GetDouble());
                    else        
	                    AddPinInfoFromScalarCache<double, UTL_PROPERTY_FLOAT_PM1D> 
                        	(pininfo, instance, criterion, criterion_index, (*valiter));
                	break;
        		case UTL_SERIALIZE_CRITERION::INT_VALUE: 
					if (*rtvptrptr)
	                    AddPinInfoFromScalarRTV<int, UTL_PROPERTY_INT_PM1D> 
                        	(pininfo, instance, criterion, criterion_index, 
                            (*valiter).GetInt());
                    else        
	                    AddPinInfoFromScalarCache<int, UTL_PROPERTY_INT_PM1D> 
                        	(pininfo, instance, criterion, criterion_index, (*valiter));
                	break;
        		case UTL_SERIALIZE_CRITERION::UNSIGNED_VALUE: 
					if (*rtvptrptr)
	                    AddPinInfoFromScalarRTV<int, UTL_PROPERTY_UNSIGNED_PM1D> 
                        	(pininfo, instance, criterion, criterion_index, 
                            (*valiter).GetInt());
                    else        
	                    AddPinInfoFromScalarCache<int, UTL_PROPERTY_UNSIGNED_PM1D> 
                        	(pininfo, instance, criterion, criterion_index, (*valiter));
                	break;
        		default: // Bool 
					if (*rtvptrptr)
	                    AddPinInfoFromScalarRTV<int, UTL_PROPERTY_BOOL_PM1D> 
                        	(pininfo, instance, criterion, criterion_index, 
                            (*valiter).GetInt());
                    else        
	                    AddPinInfoFromScalarCache<int, UTL_PROPERTY_BOOL_PM1D> 
                        	(pininfo, instance, criterion, criterion_index, (*valiter));
        	}
        }    
    }
}

void UTL_SERIALIZER::ProcessScalarValuesNoRedundancy (std::vector<CriterionValue>& scalar_values)
// This assumes the RTVs are scalar. It looks for scalar non-RTVs.  
// It's for the case when the redundancy check is disabled.
// THIS METHOD IS CRUCIAL FOR THE PARALLEL TEST EFFICIENCY PERFORMANCE.
// BE VERY CAREFUL WITH ANY CHANGES. PLEASE NO UNNECESSARY VARIABLES AND CASES 
// IN THE PIN/SITE LOOPS.
{
    int                             criterion_index, instance;
    CriterionValueVector::iterator  valiter;
    const BasicVar**                rtvptrptr;
    PER_PIN_INFO*                   pininfo;
    PER_PIN_INFO*                   pininfo_end = PinInfo + NumPins;
    utl_IPinMLIter                  piter;
    const UTL_SERIALIZE_CRITERION*  criterion;
    UTL_PROPERTY*                   property;

    // Prime the PinInfo array (values for each pin):
    for (piter = IPins.Begin(); !piter.End(); ++piter)
    {
        pininfo = &PinInfo[(*piter).GetPinIndex()];
        if (pininfo->Pgid >= 0) continue;
        pininfo->IsRedundant = false;
        pininfo->Pgid = (*piter).GetPgid();
        pininfo->Values.resize(NumCriteria);
    }

    for (criterion_index = 0, valiter = scalar_values.begin(), rtvptrptr = RunTimeValues;
         criterion_index < NumCriteria;
         ++criterion_index, ++valiter, ++rtvptrptr)
    {
        criterion = &(Criteria.Get(criterion_index));
        if ((*rtvptrptr) || (criterion->Type == UTL_CRITERION_CONSTANT))
        {
            for (pininfo = PinInfo; pininfo < pininfo_end; ++pininfo)
                if (pininfo->Pgid >= 0)
                    pininfo->Values[criterion_index] = (*valiter);
        }
        else
        {
            property = criterion->Property;
            switch (criterion->ValueType)
            {
            case UTL_SERIALIZE_CRITERION::DOUBLE_VALUE:
                for (piter = IPins.Begin(); !piter.End(); ++piter)
                    AddPinInfoFromScalarCacheNoRedundancy<double, UTL_PROPERTY_FLOAT_PM1D>
                        (&PinInfo[(*piter).GetPinIndex()], (*piter).GetInstance(),
                         (UTL_PROPERTY_FLOAT_PM1D*)property, criterion_index, (*valiter));
                break;
            case UTL_SERIALIZE_CRITERION::INT_VALUE:
                for (piter = IPins.Begin(); !piter.End(); ++piter)
                    AddPinInfoFromScalarCacheNoRedundancy<int, UTL_PROPERTY_INT_PM1D>
                        (&PinInfo[(*piter).GetPinIndex()], (*piter).GetInstance(),
                         (UTL_PROPERTY_INT_PM1D*)property, criterion_index, (*valiter));
                break;
            case UTL_SERIALIZE_CRITERION::UNSIGNED_VALUE:
                for (piter = IPins.Begin(); !piter.End(); ++piter)
                    AddPinInfoFromScalarCacheNoRedundancy<int, UTL_PROPERTY_UNSIGNED_PM1D>
                        (&PinInfo[(*piter).GetPinIndex()], (*piter).GetInstance(),
                         (UTL_PROPERTY_UNSIGNED_PM1D*)property, criterion_index, (*valiter));
                break;
            default: // Bool
                for (piter = IPins.Begin(); !piter.End(); ++piter)
                    AddPinInfoFromScalarCacheNoRedundancy<int, UTL_PROPERTY_BOOL_PM1D>
                        (&PinInfo[(*piter).GetPinIndex()], (*piter).GetInstance(),
                         (UTL_PROPERTY_BOOL_PM1D*)property, criterion_index, (*valiter));
            }
        }
    }
}

void UTL_SERIALIZER::ProcessNonScalarValues ()
// This assumes the RTVs are not scalar.
// THIS METHOD IS CRUCIAL FOR THE PARALLEL TEST EFFICIENCY PERFORMANCE.
// BE VERY CAREFUL WITH ANY CHANGES. PLEASE NO UNNECESSARY VARIABLES AND CASES 
// IN THE PIN/SITE LOOPS.
{
    int              criterion_index, instance, pin_index;
    SITE			site;
	utl_IPinMLIter 	piter;
    const BasicVar** rtvptrptr;
    const BasicVar* rtvptr;
	PER_PIN_INFO* 	pininfo;    
    const UTL_SERIALIZE_CRITERION* criterion;     
#if 1
    SITE max_site = MaxSite = utl_Sites::GetLoadedSites()->GetMaxSite();
#else 
    SITE max_site;
    SetMaxSite(utl_Sites::GetLoadedSites()->GetMaxSite());
    const void** RTVPointersPerCriteriaAndSite(GetRunTimeValuePointers(max_site));
#endif
 
    // Not all values are scalar so we will have to iterate through them
    // using pointers.
    // Will store the variable pointers here. For each criteria there will be
    // an array of pointers for each site. That array will be sparse.
    if (!RTVPointersPerCriteriaAndSite) 
    	RTVPointersPerCriteriaAndSite = 
    		(const void**)calloc (NumCriteria*max_site, sizeof(void*));
    
    const int 		**istart, *iend;
    const double   	**dstart, *dend;
    const unsigned 	**ustart, *uend;
    const bool 		**bstart, *bend;

    // Build the PinInfo array (values for each pin):
	for (piter = IPins.Begin(); !piter.End(); ++piter)
    {
		site 	  = (*piter).GetSite();
   		instance  = (*piter).GetInstance();
    	pin_index = (*piter).GetPinIndex();

		// If it's a new pin, resize the values and save the Pgid.
        // Note that a pin can be skipped if filtered out for a given site.
    	pininfo = &PinInfo[pin_index];
    	if (pininfo->Pgid < 0)
    	{
    		pininfo->Pgid = (*piter).GetPgid();
	        pininfo->Values.resize(NumCriteria);
        }    
        	
    	for (criterion_index = 0, rtvptrptr = RunTimeValues; 
        	criterion_index < NumCriteria; ++criterion_index, ++rtvptrptr)
        {    
            rtvptr = *rtvptrptr;
		    criterion = &(Criteria.Get(criterion_index));
        	switch (criterion->ValueType)
    	    {
        		case UTL_SERIALIZE_CRITERION::DOUBLE_VALUE: 
					if (rtvptr)
                    {
                    	// Get a variable pointer if we don't have one already:
                        dstart = (const double**)RTVPointersPerCriteriaAndSite + 
                        	max_site*criterion_index + site-1;
                        if (!*dstart)
                        {    
                            const FloatM1D& tmpRef = static_cast<FloatM1D&>(const_cast<BasicVar&>(*rtvptr));  
                            UTL_SV_Helpers::GetPointers(tmpRef[site], *dstart, dend);
                        }
	                    AddPinInfoFromRTV<double, UTL_PROPERTY_FLOAT_PM1D> 
                        	(pininfo, instance, criterion, criterion_index, 
                            (*dstart)[pin_index]);
                    }        
                    else        
	                    AddPinInfoFromCache<double, UTL_PROPERTY_FLOAT_PM1D> 
                        	(pininfo, instance, criterion, criterion_index);
                	break;
        		case UTL_SERIALIZE_CRITERION::INT_VALUE: 
					if (rtvptr)
                    {
                    	// Get a variable pointer if we don't have one already:
                        istart = (const int**)RTVPointersPerCriteriaAndSite + 
                        	max_site*criterion_index + site-1;
                        if (!*istart)
                        {    
							if (rtvptr->GetType() == SV_INT)
                            {
                                const IntM1D& tmpRef = static_cast<IntM1D&>(const_cast<BasicVar&>(*rtvptr));  
		 					    UTL_SV_Helpers::GetPointers(tmpRef[site], *istart, iend);
                            }
                            else    
                            {
	                    		      const BasicEnumM1D& tmpRef = static_cast<BasicEnumM1D&>(const_cast<BasicVar&>(*rtvptr)); 
		 					    UTL_SV_Helpers::GetPointers(tmpRef[site], *istart, iend);
                            }
                        }
	                    AddPinInfoFromRTV<int, UTL_PROPERTY_INT_PM1D> 
                        	(pininfo, instance, criterion, criterion_index, 
                            (*istart)[pin_index]);
                    }        
                    else        
	                    AddPinInfoFromCache<int, UTL_PROPERTY_INT_PM1D> 
                        	(pininfo, instance, criterion, criterion_index);
                	break;
        		case UTL_SERIALIZE_CRITERION::UNSIGNED_VALUE: 
					if (rtvptr)
                    {
                    	// Get a variable pointer if we don't have one already:
                        ustart = (const unsigned**)RTVPointersPerCriteriaAndSite +
                        	max_site*criterion_index + site-1;
                        if (!*ustart)
                        {    
                            const UnsignedM1D& tmpRef = static_cast<UnsignedM1D&>(const_cast<BasicVar&>(*rtvptr));  
	 					    UTL_SV_Helpers::GetPointers(tmpRef[site], *ustart, uend);       
                        }
	                    AddPinInfoFromRTV<int, UTL_PROPERTY_UNSIGNED_PM1D> 
                        	(pininfo, instance, criterion, criterion_index, 
                            (*ustart)[pin_index]);
                    }        
                    else        
	                    AddPinInfoFromCache<int, UTL_PROPERTY_UNSIGNED_PM1D> 
                        	(pininfo, instance, criterion, criterion_index);
                	break;
        		default: // Bool
					if (rtvptr)
                    {
                    	// Get a variable pointer if we don't have one already:
                        bstart = (const bool**)RTVPointersPerCriteriaAndSite +
                        	max_site*criterion_index + site-1;
                        if (!*bstart)
                        {    
                            const BoolM1D& tmpRef = static_cast<BoolM1D&>(const_cast<BasicVar&>(*rtvptr));  
	 					    UTL_SV_Helpers::GetPointers(tmpRef[site], *bstart, bend);       
                        }
	                    AddPinInfoFromRTV<int, UTL_PROPERTY_BOOL_PM1D> 
                        	(pininfo, instance, criterion, criterion_index, 
                            (*bstart)[pin_index]);
                    }        
                    else        
	                    AddPinInfoFromCache<int, UTL_PROPERTY_BOOL_PM1D> 
                        	(pininfo, instance, criterion, criterion_index);
        	}
        }    
    }    
}

void UTL_SERIALIZER::SaveRTVPointers ()
// Obtains the RTV pointers for the per site iterator.
{
    const int 			**istart, *iend;
    const double   		**dstart, *dend;
    const unsigned 		**ustart, *uend;
    const bool 			**bstart, *bend;
    SITE				site;
    int 				criterion_index;
    const BasicVar** 	rtvptrptr;
    const BasicVar*  	rtvptr;

#if 1
    SITE max_site = MaxSite = utl_Sites::GetLoadedSites()->GetMaxSite();
#else 
    SITE max_site;
    SetMaxSite(utl_Sites::GetLoadedSites()->GetMaxSite());
    const void** RTVPointersPerCriteriaAndSite(GetRunTimeValuePointers(max_site));
#endif

    if (!RTVPointersPerCriteriaAndSite) 
    	RTVPointersPerCriteriaAndSite = 
    		(const void**)calloc (NumCriteria*max_site, sizeof(void*));
    
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
    	site = *siter;
        for (criterion_index = 0, rtvptrptr = RunTimeValues; 
        	criterion_index < NumCriteria; ++criterion_index, ++rtvptrptr)
        {    
            rtvptr = *rtvptrptr;
			if (rtvptr)
		    	switch (Criteria.Get(criterion_index).ValueType)
        	    {
        			case UTL_SERIALIZE_CRITERION::DOUBLE_VALUE: 
                    {
                        dstart = (const double**)RTVPointersPerCriteriaAndSite + 
                        	max_site*criterion_index + site-1;
                        const FloatM1D& tmpRef = static_cast<FloatM1D&>(const_cast<BasicVar&>(*rtvptr));  
		 				UTL_SV_Helpers::GetPointers(tmpRef[site], *dstart, dend);   
                		break;
                    }
        			case UTL_SERIALIZE_CRITERION::INT_VALUE: 
                        istart = (const int**)RTVPointersPerCriteriaAndSite + 
                        	max_site*criterion_index + site-1;
						if (rtvptr->GetType() == SV_INT)
                        {
		                	   const IntM1D& tmpRef = static_cast<IntM1D&>(const_cast<BasicVar&>(*rtvptr)); 
		 				    UTL_SV_Helpers::GetPointers(tmpRef[site], *istart, iend);
                        }
                        else    
                        {
		                	   const BasicEnumM1D& tmpRef = static_cast<BasicEnumM1D&>(const_cast<BasicVar&>(*rtvptr));
		 				    UTL_SV_Helpers::GetPointers(tmpRef[site], *istart, iend);
                        }
                		break;
	        		case UTL_SERIALIZE_CRITERION::UNSIGNED_VALUE: 
                    {
                        ustart = (const unsigned**)RTVPointersPerCriteriaAndSite +
                        	max_site*criterion_index + site-1;
                    	   const UnsignedM1D& tmpRef = static_cast<UnsignedM1D&>(const_cast<BasicVar&>(*rtvptr));
						UTL_SV_Helpers::GetPointers(tmpRef[site], *ustart, uend);
	                	break;
                    }    
        			default: // Bool
                    {
                        bstart = (const bool**)RTVPointersPerCriteriaAndSite +
                        	max_site*criterion_index + site-1;
                   		   const BoolM1D& tmpRef = static_cast<BoolM1D&>(const_cast<BasicVar&>(*rtvptr));
					    UTL_SV_Helpers::GetPointers(tmpRef[site], *bstart, bend);       
                    }    
        		}
        } 
    }       
}

bool UTL_SERIALIZER::Resolve ()
{
    // Returns if the resolving has occurred already:
    if (IsResolved())
    {
#ifdef DEBUG_SERIALIZER
        std::cout << "Serializer resolved already." << std::endl;
#endif
        return true;
    }

#ifdef DEBUG_SERIALIZER
    start_timer();
#endif

    // Retrieve the values. This process has the three parts.
    // First see if the run-time values are all scalar in order to
    // skip the calls to get the pointers for each site. In the process check if
    // the criteria that don't have rtvalues have a property.
    // The second part is the case when the rtvs are scalar. The objective is to
    // determine if the non-rtvs (those that come from properties) are scalar too
    // while storing the data into the PinInfo array.
    // The third part is when the RTVs are not scalar and we don't care if the
    // non-RTVs are scalar and we just need to store the data into the PinInfo
    // array.

    // This is part 1 - see if the RTVs are all scalar. It updates the
    // AllValuesScalar flag if necessary.
    if (!ExamineRTVsForScalars(ScalarValues))
        return false;

    // Based on whether the RTVs are scalar we do part 2 or part 3:
    bool all_criteria_scalar = Criteria.IsAllScalar();
    if (RTVValuesScalar)
    {
        // We can bail out early if none of the criteria have a property and they
        // are all scalar, i.e. there are no criterion values to compare with:
        if (!Criteria.HasAnyProperty() && all_criteria_scalar)
        {
            PgidAndValuesPairs.push_back(UTL_PGID_AND_VALUES_PAIR (IPins.GetPgid(), CriterionValueVectorRef(ScalarValues)));
            SetResolved(true);

#ifdef DEBUG_SERIALIZER
            std::cout << stop_timer() << "s, RTV scalar, no property: " << *this;
#endif
            return true;
        }
        else
        {
            // There are properties to process for scalar RTVs:
            if (CheckRedundancy && Criteria.IsRedundant())
                ProcessScalarValues (ScalarValues);
            else
                ProcessScalarValuesNoRedundancy (ScalarValues);

            // Bail out if non-scalar properties have not been found and the
            // the criteria are all scalar, i.e. there are no criterion values
            // to compare with:
            if (AllValuesScalar && all_criteria_scalar)
            {
                SetResolved(true);
                // If there is at least one pin that is not redundant, add all pins to
                // the list since the operation is supposed to happen in parallel.
                PER_PIN_INFO* pinfo = PinInfo;
                for (PER_PIN_INFO* pinfo_end = PinInfo + NumPins; pinfo < pinfo_end; ++pinfo)
                    if (!pinfo->IsRedundant)
                    {
                        PgidAndValuesPairs.push_back(UTL_PGID_AND_VALUES_PAIR (IPins.GetPgid(), CriterionValueVectorRef(ScalarValues)));
#ifdef DEBUG_SERIALIZER
                        std::cout << stop_timer() << "s, RTV & criteria scalar, non redundant pins: " << *this;
#endif
                        return true;
                    }
#ifdef DEBUG_SERIALIZER
                std::cout << stop_timer() << "s, RTV & criteria scalar, redundant pins." << std::endl;
#endif
                return true;
            }
        }
    }
    else
        ProcessNonScalarValues();

    // This map will hold the match scalar values per subset of pins that is
    // specified as a vector of Pgids.
    VALUES_AND_PGIDS_MAP match_values_per_pins;

    // The following section builds the match_values_per_pins contents.
    int  criterion_index;
    PER_PIN_INFO* pinfo = PinInfo;
    const UTL_SERIALIZE_CRITERION* criterion;
    UTL_CRITERION_TYPE                     criterion_type;
    CriterionValue*                        criterion_value;
    const CriterionValue*                  match_reference;
    for (int pin_index = 0; pin_index < NumPins; ++pinfo, ++pin_index)
    {
        // By this point we already know if the values are homogenous for a
        // given pin, but for simplicity we are not tracking this on a per
        // criterion basis. As a result we may force serialization for a
        // criterion that we could ignore, but that would be a corner case.
        // The following code looks for other reasons to serialize or ignore a
        // pin based on the criteria types.

        // Skip the pin info if it was not populated or the RTVs are redundant:
        if (pinfo->Pgid < 0 || pinfo->IsRedundant) continue;

        // If the pin is not homogenous, put it on the serialize list
        if (!pinfo->IsHomogenous)
            PinsToSerialize += Pins[pin_index];
        else
        {
            // Check if the match/mismatch criteria can make the pin redundant too.
            // It's not actually redundant, but we are using the same flag to
            // exclude the pin from further processing.
            if (!all_criteria_scalar)
            {
                // See if we need to skip the pin if it doesn't match match/mismatch
                // criteria:
                for (criterion_index = 0; criterion_index < NumCriteria; ++criterion_index)
                {
                    criterion = &(Criteria.Get(criterion_index));
                    criterion_type = criterion->Type;

                    if (criterion_type == UTL_CRITERION_SCALAR ||
                        criterion_type == UTL_CRITERION_CONSTANT)
                        continue;

                    criterion_value = &(pinfo->Values[criterion_index]);
                    match_reference = &(criterion->MatchReference);

                    if (criterion_type == UTL_CRITERION_MATCH)
                    {
                        if (*criterion_value != *match_reference)
                        {
                            pinfo->IsRedundant = true;
                            break;
                        }
                        else continue;
                    }
                    else if (criterion_type == UTL_CRITERION_MISMATCH)
                    {
                        if (*criterion_value == *match_reference)
                        {
                            pinfo->IsRedundant = true;
                            break;
                        }
                        else
                        {
                            *criterion_value = -1; // Same for all pins to not affect grouping
                            continue;
                        }
                    }
                }

                // Skip the pin if it didn't pass the match/mismatch criteria.
                if (pinfo->IsRedundant) continue;
            }

            // Now that we have a vector of the criteria match values, add it to
            // a map along with the pgid. We will be building a vector of pgids
            // with the same list of match values per criteria.
            VALUES_AND_PGIDS_MAP::iterator viter = match_values_per_pins.find(CriterionValueVectorRef(pinfo->Values));
            // If the same values are found in the map, add the pin to the pin
            // list. If not, add a new values-pin pair.
            if (viter != match_values_per_pins.end())
                viter->second.push_back (pinfo->Pgid);
            else
            {
                vector<int> pgid_list;
                pgid_list.reserve (100);
                pgid_list.push_back (pinfo->Pgid);
                match_values_per_pins.insert (make_pair (CriterionValueVectorRef(pinfo->Values), pgid_list));
            }
        }
    }

    // If the RTVs are scalar, but we have non-scalar non-RTVs, we need to grab
    // the RTV data pointers because the per pin/site iterator or the cache
    // update will need them. If the RTVs are not scalar, that has been already
    // taken care of.
    if (RTVValuesScalar && !AllValuesScalar)
        SaveRTVPointers();

    VALUES_AND_PGIDS_MAP::const_iterator mapiter = match_values_per_pins.begin();
    // Handle the special case where the RTVs are not marked as scalars but
    // in reality they are and the non-RTVs are scalars as well:
    if (match_values_per_pins.size() == 1 &&
        mapiter->second.size() == IPins.GetNumPins())
    {
        PgidAndValuesPairs.push_back (UTL_PGID_AND_VALUES_PAIR (IPins.GetPgid(), mapiter->first));
        SetResolved(true);
#ifdef DEBUG_SERIALIZER
        std::cout << stop_timer() << "s, RTV & criteria scalar, discovered after processing." << std::endl;
#endif
        return true;
    }

    // Now generate pgids for each of the pgid lists
    int pgid;
    int temp_pgid_count = 2; // Start with 2 (arbit) to keep those many pgid reserved for other usage
    const vector<int>* pgid_list;
    for (; mapiter != match_values_per_pins.end(); ++mapiter)
    {
        pgid_list = &(mapiter->second);

        // If the number of pgids for these values exceeds the threshold for generating a
        // temporarly list, generate one, otherwise add the individual pins: (limited to GetCacheLimit() size to protect over-writing)
        // NOTE: For cases where unique values are more than GetCacheLimit(), excess unique values will be flattended out and written individually.
        //       This is done since UTLTempPgidCache maintains fixed number (GetCacheLimit()) of pgid and uses them in earliest use fashion, as there is no usage count to avoid performance overhead.
        //       Without the check against the limit for excessing unique values, it used to over-write the temp pgid. with new content before its been used by SERIALIZER.
        if ((AllowTempPinGroups && pgid_list->size() > UTLParallelWriteHelper::MIN_PINLIST) && (temp_pgid_count < UTLTempPgidCache::GetCacheLimit()))
        {
            pgid = UTLTempPgidCache::GetInstance()->GetPgid (*pgid_list);
            ++temp_pgid_count;
            PgidAndValuesPairs.push_back (UTL_PGID_AND_VALUES_PAIR (pgid, mapiter->first));
        }
        else
            for (vector<int>::const_iterator pgiditer = pgid_list->begin(); pgiditer != pgid_list->end(); ++pgiditer)
                PgidAndValuesPairs.push_back (UTL_PGID_AND_VALUES_PAIR (*pgiditer, mapiter->first));
    }

    SetResolved(true);

#ifdef DEBUG_SERIALIZER
    std::cout << stop_timer() << "s, Serializer resolve end: " << *this;
#endif
    return true;
}

//////////////////////////////// Serializer SCALAR ////////////////////////////////////

UTL_SERIALIZER_SCALAR::UTL_SERIALIZER_SCALAR (const utl_IPinML& pins, 
                                const UTL_SERIALIZE_CRITERIA& criteria, bool allow_temp_pingroups)
  : UTL_SERIALIZER_BASE(pins, criteria, allow_temp_pingroups), RunTimeValues(NumCriteria)
{
    IsRedundant = criteria.IsRedundant();
}

UTL_SERIALIZER_SCALAR::~UTL_SERIALIZER_SCALAR ()
{
}

template<class ValType, class PropType> 
void UTL_SERIALIZER_SCALAR::CheckRedundantFromScalarRTV (int instance, 
                                  const UTL_SERIALIZE_CRITERION* criterion,    
                                  ValType value)
// This method is called if the user did provide a run time value.
// Check for redundancy with the property associated with the criterion.                                
// Updates the IsRedundant flag.
{
    // Check if the rt value is redundant with the property cache:
    PropType* property = (PropType*)(criterion->Property);
    if ( !property || !property->IsRedundant(instance, value) ) {
        IsRedundant = false;
    }
}

template<class ValType, class PropType> 
void UTL_SERIALIZER_SCALAR::CheckRedundantFromScalarCache (int instance, 
                                    const UTL_SERIALIZE_CRITERION* criterion,    
                                    CriterionValue& value)
// This method is called if the user did not provide a run time value.
// Beware! This method will crash if the criterion does not have an associated property (a valid but uncommon situation).
// Check if the constant criteria value is redundant.
// Also: Checks if the property cache is scalar for all pins. If not, AllValuesScalar = false.
{
    // Get the property:
    PropType* property = (PropType*)(criterion->Property);

    // Check if the value is redundant for a constant criteria with no RTV
    // and if there is a constant criteria, save the match reference value as the RTV.
    if ( criterion->Type == UTL_CRITERION_CONSTANT ) {
        const CriterionValue& match_reference = criterion->MatchReference;
        if ( IsRedundant && !property->IsRedundant(instance, (ValType)match_reference) )
            IsRedundant = false;
        value = match_reference;
        return;
    }              

    ValType property_value = property->GetCache(instance);

    if ( !value.Valid() )
        value = property_value;  // Save the property value as the RTV.
    else if ( value != property_value )
        AllValuesScalar = false;
}    

template<class ValType, class PropType> 
void UTL_SERIALIZER_SCALAR::CheckScalarCacheNoRedundancy (int instance, 
                                    const UTL_SERIALIZE_CRITERION* criterion,    
                                    CriterionValue& value)
// Checks if the property cache is scalar for all pins.
// Does not perform a redundancy check.
{
    // Get the property:
    PropType* property = (PropType*)(criterion->Property);

    // Check if the property value is scalar for all pins. 
    // Save it the first time.
    ValType property_value = property->GetCache(instance);

    if ( !value.Valid() )
        value = property_value; 
    else if ( value != property_value )  
        AllValuesScalar = false;
}    

bool UTL_SERIALIZER_SCALAR::ExamineRTVsForScalars (
                        std::vector<CriterionValue>& scalar_values)
// Looks for scalar RTVs.                        
{
    int                                   criterion_index;
    CriterionValueVector::const_iterator  rtviter(RunTimeValues.begin());
    CriterionValueVector::iterator        valiter(scalar_values.begin());

    for ( criterion_index = 0;
          criterion_index < NumCriteria; ++criterion_index, ++rtviter, ++valiter ) {
        if ( (*rtviter).Valid() ) {
            (*valiter) = (*rtviter);
        } else { // We do not have a run-time value for this criterion
            // Get scalar RTVs from constant criteria:
            const UTL_SERIALIZE_CRITERION& criterion = Criteria.Get(criterion_index);
            if ( criterion.Type == UTL_CRITERION_CONSTANT ) {
                (*valiter) = criterion.MatchReference;
            } else if ( !criterion.Property ) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "A serialization criteria lacks a run-time value and a driver property.", 
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }    
        }    
    }    
    return true;
}

void UTL_SERIALIZER_SCALAR::ProcessScalarValues (
                        std::vector<CriterionValue>& scalar_values)
// This assumes the RTVs are scalar. It looks for scalar non-RTVs.                        
// THIS METHOD IS CRUCIAL FOR THE PARALLEL TEST EFFICIENCY PERFORMANCE.
// BE VERY CAREFUL WITH ANY CHANGES. PLEASE NO UNNECESSARY VARIABLES AND CASES 
// IN THE PIN/SITE LOOPS.
{
    int                                   criterion_index, instance;
    CriterionValueVector::const_iterator  rtviter;
    CriterionValueVector::iterator        valiter;
    const UTL_SERIALIZE_CRITERION*        criterion;
    
    // Added ALLValuesScalar == true condition to the Pin loop and criteria loop to break out of 
    // the loop as soon as we know ALLValuesScalar is false. This avoids looping through all the 
    // criteria and all pins. We can do this because the scalar_values are initially all NotValid.
    // The first pin will update all the scalar_values for all criteria with there initial values. 
    // If the one of the pins has a different value than the initial value we know ALLValuesScalar
    // is false and thus can end the loops.

    for ( utl_IPinMLIter piter = IPins.Begin(); AllValuesScalar == true && !piter.End(); ++piter ) {
        instance = (*piter).GetInstance();

        for ( criterion_index = 0, rtviter = RunTimeValues.begin(), valiter = scalar_values.begin();
              AllValuesScalar == true && criterion_index < NumCriteria;
              ++criterion_index, ++rtviter, ++valiter ) {
            criterion = &(Criteria.Get(criterion_index));
            switch ( criterion->ValueType ) {
            case UTL_SERIALIZE_CRITERION::DOUBLE_VALUE :
                if ( !(*rtviter).Valid() ) {
                    if (criterion->DuplicateProperty) continue;
                    CheckRedundantFromScalarCache<double, UTL_PROPERTY_FLOAT_PM1D>
                            (instance, criterion, (*valiter));
                } else if ( IsRedundant )
                    CheckRedundantFromScalarRTV<double, UTL_PROPERTY_FLOAT_PM1D>
                            (instance, criterion, (*valiter).GetDouble());
                break;
            case UTL_SERIALIZE_CRITERION::INT_VALUE : 
                if ( !(*rtviter).Valid() ) {
                    if (criterion->DuplicateProperty) continue;                
                    CheckRedundantFromScalarCache<int, UTL_PROPERTY_INT_PM1D>
                            (instance, criterion, (*valiter));
                } else if ( IsRedundant )
                    CheckRedundantFromScalarRTV<int, UTL_PROPERTY_INT_PM1D>
                            (instance, criterion, (*valiter).GetInt());
                break;
            case UTL_SERIALIZE_CRITERION::UNSIGNED_VALUE : 
                if ( !(*rtviter).Valid() ) {
                    if (criterion->DuplicateProperty) continue;
                    CheckRedundantFromScalarCache<int, UTL_PROPERTY_UNSIGNED_PM1D>
                            (instance, criterion, (*valiter));
                } else if ( IsRedundant )
                    CheckRedundantFromScalarRTV<int, UTL_PROPERTY_UNSIGNED_PM1D>
                            (instance, criterion, (*valiter).GetInt());
                break;
            default : // Bool 
                if ( !(*rtviter).Valid() ) {
                    if (criterion->DuplicateProperty) continue;
                    CheckRedundantFromScalarCache<int, UTL_PROPERTY_BOOL_PM1D>
                            (instance, criterion, (*valiter));
                } else if ( IsRedundant )
                    CheckRedundantFromScalarRTV<int, UTL_PROPERTY_BOOL_PM1D>
                            (instance, criterion, (*valiter).GetInt());
            }
        }    
    }
}

void UTL_SERIALIZER_SCALAR::ProcessScalarValuesNoRedundancy (
                        std::vector<CriterionValue>& scalar_values)
// This assumes the RTVs are scalar. It looks for scalar non-RTVs.  
// It's for the case when the redundancy check is disabled.
// THIS METHOD IS CRUCIAL FOR THE PARALLEL TEST EFFICIENCY PERFORMANCE.
// BE VERY CAREFUL WITH ANY CHANGES. PLEASE NO UNNECESSARY VARIABLES AND CASES 
// IN THE PIN/SITE LOOPS.
{
    int                                   criterion_index, instance;
    CriterionValueVector::const_iterator  rtviter;
    CriterionValueVector::iterator        valiter;
    const UTL_SERIALIZE_CRITERION*        criterion;

    IsRedundant = false;

    // Added ALLValuesScalar == true condition to the Pin loop and criteria loop to break out of 
    // the loop as soon as we know ALLValuesScalar is false. This avoids looping through all the 
    // criteria and all pins. We can do this because the scalar_values are initially all NotValid.
    // The first pin will update all the scalar_values for all criteria with there initial values. 
    // If the one of the pins has a different value than the initial value we know ALLValuesScalar
    // is false and thus can end the loops.

    for ( utl_IPinMLIter piter = IPins.Begin(); AllValuesScalar == true && !piter.End(); ++piter ) {
        instance = (*piter).GetInstance();

        for (criterion_index = 0, rtviter = RunTimeValues.begin(), valiter = scalar_values.begin();
             AllValuesScalar == true && criterion_index < NumCriteria;
             ++criterion_index, ++rtviter, ++valiter)
        {
            criterion = &(Criteria.Get(criterion_index));
            if ( !(*rtviter).Valid() && (criterion->Type != UTL_CRITERION_CONSTANT) )
            {
                switch (criterion->ValueType)
                {
                case UTL_SERIALIZE_CRITERION::DOUBLE_VALUE:
                    CheckScalarCacheNoRedundancy<double, UTL_PROPERTY_FLOAT_PM1D>
                            (instance, criterion, (*valiter));
                    break;
                case UTL_SERIALIZE_CRITERION::INT_VALUE:
                    CheckScalarCacheNoRedundancy<int, UTL_PROPERTY_INT_PM1D>
                            (instance, criterion, (*valiter));
                    break;
                case UTL_SERIALIZE_CRITERION::UNSIGNED_VALUE:
                    CheckScalarCacheNoRedundancy<int, UTL_PROPERTY_UNSIGNED_PM1D>
                            (instance, criterion, (*valiter));
                    break;
                default: // Bool
                    CheckScalarCacheNoRedundancy<int, UTL_PROPERTY_BOOL_PM1D>
                            (instance, criterion, (*valiter));
                }
            }
        }
    }
}

bool UTL_SERIALIZER_SCALAR::Resolve ()
{
    // Returns if the resolving has occurred already:
    if ( IsResolved() ) {
#ifdef DEBUG_SERIALIZER
        std::cout << "Serializer SCALAR resolved already." << std::endl;
#endif
        return true;
    }

#ifdef DEBUG_SERIALIZER
    start_timer();
#endif

    // Retrieve the values. This process has two parts.
    // First see if the run-time values are all scalar. In the process check if
    // the criteria that don't have rtvalues have a property.
    // The second part is the case when the rtvs are scalar. The objective is to
    // determine if the non-rtvs (those that come from properties) are scalar too.

    // This is part 1 - see if the RTVs are all scalar.
    if ( !ExamineRTVsForScalars(ScalarValues) )
        return false;

    // Based on whether the RTVs are scalar we do part 2:
    bool all_criteria_scalar = Criteria.IsAllScalar();

    // We can bail out early if none of the criteria have a property and they
    // are all scalar, i.e. there are no criterion values to compare with:
    if ( !Criteria.HasAnyProperty() && all_criteria_scalar ) {
        PgidAndValuesPairs.push_back(UTL_PGID_AND_VALUES_PAIR (IPins.GetPgid(), CriterionValueVectorRef(ScalarValues)));
        SetResolved(true);

#ifdef DEBUG_SERIALIZER
        std::cout << stop_timer() << "s, RTV scalar, no property: " << *this;
#endif
        return true;
    } else {
        // There are properties to process for scalar RTVs:
        // It updates the AllValuesScalar flag if necessary.
        if ( CheckRedundancy && Criteria.IsRedundant() )
            ProcessScalarValues (ScalarValues);
        else
            ProcessScalarValuesNoRedundancy (ScalarValues);

        // Bail out if non-scalar properties have not been found and the
        // the criteria are all scalar, i.e. there are no criterion values
        // to compare with:
        if ( AllValuesScalar && all_criteria_scalar ) {
            SetResolved(true);

            // If not redundant, add all pins to
            // the list since the operation is supposed to happen in parallel.
            if ( !IsRedundant ) {
                PgidAndValuesPairs.push_back(UTL_PGID_AND_VALUES_PAIR (IPins.GetPgid(), CriterionValueVectorRef(ScalarValues)));
#ifdef DEBUG_SERIALIZER
                std::cout << stop_timer() << "s, RTV & criteria scalar, non redundant pins: " << *this;
#endif
                return true;
            }
#ifdef DEBUG_SERIALIZER
            std::cout << stop_timer() << "s, RTV & criteria scalar, redundant pins." << std::endl;
#endif
            return true;
        }
    }
  
    if ( !IsRedundant ) {
        PinsToSerialize = Pins;
    }
    
    SetResolved(true);

#ifdef DEBUG_SERIALIZER
    std::cout << stop_timer() << "s, Serializer SCALAR resolve end: " << *this;
#endif
    return true;
}

void UTL_SERIALIZER_SCALAR::Reset ()
// Resets the serializer structures for a new Resolve.
{
    UTL_SERIALIZER_BASE::Reset();

    IsRedundant = Criteria.IsRedundant();
}

double UTL_SERIALIZER_SCALAR::GetNewDoublePinSiteValue(int criterion_index) const
{
    return (double)ScalarValues[criterion_index];
}

int UTL_SERIALIZER_SCALAR::GetNewIntPinSiteValue(int criterion_index) const
{
    return (int)ScalarValues[criterion_index];
}

///////////////////////////////// Standard Top-Level Iterator /////////////////////////
void UTL_SERIALIZER_ITER::Begin() 
{
	Serializer.Resolve();
	
    if (CurrentIterator) delete CurrentIterator;
    
	if (Serializer.GetPinsToSerialize().GetNumPins() && (Mode & SERIAL_GROUP))
    {
    	CurrentIterator =  new UTL_SERIALIZER_PIN_SITE_ITER (Serializer);
        CurrentMode = SERIAL_GROUP; 
    }
    else if (Serializer.GetPgidAndValuesPairs().size() && 
    	(Mode & PARALLEL_GROUPS))
    {
    	CurrentIterator = new UTL_SERIALIZER_PARALLEL_ITER (Serializer);
        CurrentMode = PARALLEL_GROUPS; 
    }
    else
    {
        CurrentIterator = NULL;
        CurrentMode = ALL_GROUPS;
    }
}

bool UTL_SERIALIZER_ITER::End() 
{
	if (!CurrentIterator) return true;
    
    bool end = CurrentIterator->End();
    if (end)
    {
        // Start a new iterator if we have to do two:    
    	if (CurrentMode == SERIAL_GROUP && (Mode & PARALLEL_GROUPS))
    	{
        	delete CurrentIterator;
	    	CurrentIterator = new UTL_SERIALIZER_PARALLEL_ITER (Serializer);
		    CurrentMode = PARALLEL_GROUPS; 
        	bool pend = CurrentIterator->End();
        	// Update the cache if the parallel iter has nothing to do:
        	if (pend && UpdateCache && Serializer.GetCriteria().HasAnyProperty())
	        	UpdatePropertyCache();
		return pend;
        }    
        else 
        {
        	// Deleted the iterator in case it's the pin/site one that needs to
            // restore the pin filter.
		    if (CurrentIterator) delete CurrentIterator;
            CurrentIterator = NULL;
            
        	// Done iterating, can update the cache now:
        	if (UpdateCache && Serializer.GetCriteria().HasAnyProperty())
	        	UpdatePropertyCache();
        }    
    }
    return end;    
}
    
void UTL_SERIALIZER_ITER::UpdatePropertyCache() const
// THIS METHOD IS CRUCIAL FOR THE PARALLEL TEST EFFICIENCY PERFORMANCE.
// BE VERY CAREFUL WITH ANY CHANGES. PLEASE NO UNNECESSARY VARIABLES AND CASES 
// IN THE PIN/SITE LOOPS.
{
    int             criterion_index, instance;
    int const       num_criteria = Serializer.GetNumCriteria();
	utl_IPinMLIter 	piter;
    UTL_PROPERTY*	property;
    UTL_SERIALIZE_CRITERIA const &criteria(Serializer.GetCriteria());
	const UTL_SERIALIZE_CRITERION* criterion;

    // If the serializer has pointers to the RTVs, use them:
    SITE            max_site;
    const void**    rtv_ptrs = Serializer.IsAllScalar() ? NULL : Serializer.GetRunTimeValuePointers(max_site);

    if ( rtv_ptrs )
    {
    	// The RTVs are not scalars and we have pointers:
        int             site, pin_index, val_offset;
        double          dvalue;
        const double*   pdvalue;
        int             ivalue;
        unsigned        uvalue;
        bool            bvalue;

        for (piter = Serializer.GetIPins().Begin(); !piter.End(); ++piter)
        {
            pin_index    = (*piter).GetPinIndex();

			// Skip redundant pins:
            if (Serializer.IsPinRedundant(pin_index)) continue;

            site         = (*piter).GetSite() - 1; // -1 for performance reasons
            instance     = (*piter).GetInstance();

		    for (criterion_index = 0; 
            	 criterion_index < num_criteria; ++criterion_index)
        	{    
                criterion = &(criteria.Get(criterion_index));
            	property = criterion->Property;    
            	if (!property) continue;   

				// Skip the criterion if it has no RTV. However,
                // if it's a constant criteria use the match reference for the 
                // property cache.
                val_offset = max_site*criterion_index + site;
                pdvalue = *((const double**)rtv_ptrs + val_offset);
            	if (!pdvalue) 
                {
			        if (criterion->Type == UTL_CRITERION_CONSTANT)
                    {
	        			switch (criterion->ValueType)
    			        {
        		        	case UTL_SERIALIZE_CRITERION::DOUBLE_VALUE: 
		        				((UTL_PROPERTY_FLOAT_PM1D*)property)->SetCache(
                                    instance, criterion->MatchReference.GetDouble()); 
                            	break;        
	    					case UTL_SERIALIZE_CRITERION::INT_VALUE: 
		        				((UTL_PROPERTY_INT_PM1D*)property)->SetCache(
                                    instance, criterion->MatchReference.GetInt()); 
                            	break;        
	    					case UTL_SERIALIZE_CRITERION::UNSIGNED_VALUE: 
		        				((UTL_PROPERTY_UNSIGNED_PM1D*)property)->SetCache(
                                    instance, (unsigned)criterion->MatchReference.GetInt()); 
                            	break;        
	    					default: // Bool 
		        				((UTL_PROPERTY_BOOL_PM1D*)property)->SetCache(
                                    instance, (bool)criterion->MatchReference.GetInt());
	    				}
                    }    
                	continue;
                }
	        	switch (criterion->ValueType)
    			{
        			case UTL_SERIALIZE_CRITERION::DOUBLE_VALUE:
		        		((UTL_PROPERTY_FLOAT_PM1D*)property)->SetCache(instance, 
                        	pdvalue[pin_index]);
            	        break;        
		    		case UTL_SERIALIZE_CRITERION::INT_VALUE: 
		        		((UTL_PROPERTY_INT_PM1D*)property)->SetCache(instance, 
                            (*((const int**)rtv_ptrs + val_offset))[pin_index]);
        	            break;        
	    			case UTL_SERIALIZE_CRITERION::UNSIGNED_VALUE: 
		        		((UTL_PROPERTY_UNSIGNED_PM1D*)property)->SetCache(instance,
                            (*((const unsigned**)rtv_ptrs + val_offset))[pin_index]);
                    	break;        
	    			default: //Bool 
		        		((UTL_PROPERTY_BOOL_PM1D*)property)->SetCache(instance, 
                        	(*((const bool**)rtv_ptrs + val_offset))[pin_index]);
	    		}
    		}
        } 
    }      
    else
    {
    	// The RTVs are scalar and we can get the values from the Serializer's
        // scalar values array.
		const CriterionValueVector& rtvs = Serializer.GetScalarValues();
        CriterionValueVector::const_iterator rtviter;
        if ( criteria.HasAnyDuplicateProperties() ) {
            for (criterion_index = 0, rtviter = rtvs.begin(); 
                criterion_index < num_criteria; ++criterion_index, ++rtviter)
            {    
                // Skip the criterion if it has no RTV.
                if (!rtviter->Valid()) continue;

                criterion = &(criteria.Get(criterion_index));
                if ( !Serializer.IsRTVAvailable(criterion_index) && (criterion->Type != UTL_CRITERION_CONSTANT) )
                    continue;

                for (piter = Serializer.GetIPins().Begin(); !piter.End(); ++piter) {
                    // Skip redundant pins:
                    if (Serializer.IsPinRedundant((*piter).GetPinIndex())) continue;
    
                    property = criterion->Property;    
                    if (!property) continue;
    
                    instance = (*piter).GetInstance();
    
                    switch (criterion->ValueType)
                    {
                        case UTL_SERIALIZE_CRITERION::DOUBLE_VALUE: 
                            ((UTL_PROPERTY_FLOAT_PM1D*)property)->SetCache(
                                    instance, rtviter->GetDouble()); 
                            break;        
                        case UTL_SERIALIZE_CRITERION::INT_VALUE: 
                            ((UTL_PROPERTY_INT_PM1D*)property)->SetCache(
                                    instance, rtviter->GetInt()); 
                            break;        
                        case UTL_SERIALIZE_CRITERION::UNSIGNED_VALUE: 
                            ((UTL_PROPERTY_UNSIGNED_PM1D*)property)->SetCache(
                                    instance, (unsigned)rtviter->GetInt()); 
                            break;        
                        default: //Bool 
                            ((UTL_PROPERTY_BOOL_PM1D*)property)->SetCache(
                                    instance, (bool)rtviter->GetInt());
                    }
                }
            }
        } else {
            for (piter = Serializer.GetIPins().Begin(); !piter.End(); ++piter)
            {
                // Skip redundant pins:
                if (Serializer.IsPinRedundant((*piter).GetPinIndex())) continue;
    
                instance = (*piter).GetInstance();
    
                for (criterion_index = 0, rtviter = rtvs.begin(); 
                    criterion_index < num_criteria; ++criterion_index, ++rtviter)
                {    
                    // Skip the criterion if it has no RTV.
                    if (!rtviter->Valid()) continue;
    
                    criterion = &(criteria.Get(criterion_index));
                    property = criterion->Property;    
                    if (!property) continue;
    
                    switch (criterion->ValueType)
                    {
                        case UTL_SERIALIZE_CRITERION::DOUBLE_VALUE: 
                            ((UTL_PROPERTY_FLOAT_PM1D*)property)->SetCache(
                                    instance, rtviter->GetDouble()); 
                            break;        
                        case UTL_SERIALIZE_CRITERION::INT_VALUE: 
                            ((UTL_PROPERTY_INT_PM1D*)property)->SetCache(
                                    instance, rtviter->GetInt()); 
                            break;        
                        case UTL_SERIALIZE_CRITERION::UNSIGNED_VALUE: 
                            ((UTL_PROPERTY_UNSIGNED_PM1D*)property)->SetCache(
                                    instance, (unsigned)rtviter->GetInt()); 
                            break;        
                        default: //Bool 
                            ((UTL_PROPERTY_BOOL_PM1D*)property)->SetCache(
                                    instance, (bool)rtviter->GetInt());
                    }
	    		}
    		}
        }
    }
}

///////////////////////////////// Iterator Base ////////////////////////////////
double UTL_SERIALIZER_ITER_BASE::GetOldDoubleValue(int criterion_index)
{
    if (Serializer.IsRTVAvailable(criterion_index)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "Internal Error: GetOldDoubleValue: Unless the pins and sites are serialized, this call may not execute as expected."
            " The instrument driver needs to be updated to add a duplicate resource serialization criteria that is not given the user values"
            " to ensure the resources are grouped correctly based on scalar values from the driver cache.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return 0;
    }

	return ((UTL_PROPERTY_FLOAT_PM1D*)
    	(Serializer.GetCriteria().Get(criterion_index).Property))->
        GetCache(GetInstance());
}

int UTL_SERIALIZER_ITER_BASE::GetOldIntValue(int criterion_index)
{
    if (Serializer.IsRTVAvailable(criterion_index)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "Internal Error: GetOldIntValue: Unless the pins and sites are serialized, this call may not execute as expected."
            " The instrument driver needs to be updated to add a duplicate resource serialization criteria that is not given the user values"
            " to ensure the resources are grouped correctly based on scalar values from the driver cache.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return 0;
    }

    const UTL_SERIALIZE_CRITERION& criterion = 
    	Serializer.GetCriteria().Get(criterion_index);

	switch (criterion.ValueType)
    {
		case UTL_SERIALIZE_CRITERION::INT_VALUE: 
			return ((UTL_PROPERTY_INT_PM1D*)
		    	criterion.Property)->GetCache(GetInstance());
		case UTL_SERIALIZE_CRITERION::UNSIGNED_VALUE: 
			return (int)(((UTL_PROPERTY_UNSIGNED_PM1D*)
		    	criterion.Property)->GetCache(GetInstance()));
		default: // Bool 
			return (int)(((UTL_PROPERTY_BOOL_PM1D*)
		    	criterion.Property)->GetCache(GetInstance()));
	}
    return 0;
}

////////////////////////////// PIN_SITE Iterator Base /////////////////////////
double UTL_SERIALIZER_PIN_SITE_ITER_BASE::GetNewDoubleValue(int criterion_index)
{
    if ( RTVPtrs ) {
    const double* ptr = *((const double**)RTVPtrs + 
    	MaxSite*criterion_index + GetSite()-1);
    
    // If the pointer is NULL, the RTV is missing and we should return the 
    // criterion match reference value instead:
    return (ptr) ? ptr[GetPinIndex()]:
    	Serializer.GetCriteria().Get(criterion_index).MatchReference.GetDouble();
    } else {
        return Serializer.GetNewDoublePinSiteValue(criterion_index);
    }
}

int UTL_SERIALIZER_PIN_SITE_ITER_BASE::GetNewIntValue(int criterion_index)
{
    if ( RTVPtrs ) {
    const UTL_SERIALIZE_CRITERION& criterion = 
    	Serializer.GetCriteria().Get(criterion_index);

	switch (criterion.ValueType)
    {
		case UTL_SERIALIZE_CRITERION::INT_VALUE:
        { 
		    const int* iptr = *((const int**)RTVPtrs + 
    			MaxSite*criterion_index + GetSite()-1);
		    return (iptr) ? iptr[GetPinIndex()]:
		    	criterion.MatchReference.GetInt();
        }        
		case UTL_SERIALIZE_CRITERION::UNSIGNED_VALUE: 
        {
		    const unsigned* uptr = *((const unsigned**)RTVPtrs + 
    			MaxSite*criterion_index + GetSite()-1);
		    return (uptr) ? (int)(uptr[GetPinIndex()]):
		    	criterion.MatchReference.GetInt();
		}
        default:  // Bool
		{
            const bool* bptr = *((const bool**)RTVPtrs + 
    			MaxSite*criterion_index + GetSite()-1);
		    return (bptr) ? (int)(bptr[GetPinIndex()]):
		    	criterion.MatchReference.GetInt();
		}
	}
    return 0;
    } else {
        return Serializer.GetNewIntPinSiteValue(criterion_index);
    }
}

void UTL_SERIALIZER_PIN_SITE_ITER::SkipParallelPins()
{
    int last_skipped_pgid = -1;
    while (!PinIterator.End())
    {
    	int pgid = (*PinIterator).GetPgid();
        if (pgid == last_skipped_pgid)
        	++PinIterator;
        else if (Serializer.GetPinsToSerialize() >= 
        		 Serializer.GetPins()[(*PinIterator).GetPinIndex()])
        {
            break;
        }
        else
        { 
        	last_skipped_pgid = pgid;    
        	++PinIterator;
        }    
    }
}

//////////////////////////////// PHX Serializer Iterators /////////////////////////
void UTL_SERIALIZER_PHX_ITER::Begin() 
{
	Serializer.Resolve();
	
    if (CurrentIterator) delete CurrentIterator;
    
	if (Serializer.GetPinsToSerialize().GetNumPins() && (Mode & SERIAL_GROUP))
    {
    	CurrentIterator =  new UTL_SERIALIZER_PHX_PIN_SITE_ITER (Serializer, HWSync);
        CurrentMode = SERIAL_GROUP; 
    }
    else if (Serializer.GetPgidAndValuesPairs().size() && 
    	(Mode & PARALLEL_GROUPS))
    {
    	CurrentIterator = new UTL_SERIALIZER_PHX_PARALLEL_ITER (Serializer, HWSync);
        CurrentMode = PARALLEL_GROUPS; 
    }
    else
    {
        CurrentIterator = NULL;
        CurrentMode = ALL_GROUPS;
    }
}

bool UTL_SERIALIZER_PHX_ITER::End() 
{
	if (!CurrentIterator) return true;
    
    bool end = CurrentIterator->End();
    if (end)
    {
        // Start a new iterator if we have to do two:    
    	if (CurrentMode == SERIAL_GROUP && (Mode & PARALLEL_GROUPS))
    	{
        	delete CurrentIterator;
	    	CurrentIterator = new UTL_SERIALIZER_PHX_PARALLEL_ITER (Serializer, HWSync);
		    CurrentMode = PARALLEL_GROUPS; 
        	bool pend = CurrentIterator->End();
        	// Update the cache if the parallel iter has nothing to do:
        	if (pend && UpdateCache && Serializer.GetCriteria().HasAnyProperty())
	        	UpdatePropertyCache();
		return pend;
        }    
        else 
        {
        	// Deleted the iterator in case it's the pin/site one that needs to
            // restore the pin filter.
		    if (CurrentIterator) delete CurrentIterator;
            CurrentIterator = NULL;
            
        	// Done iterating, can update the cache now:
        	if (UpdateCache && Serializer.GetCriteria().HasAnyProperty())
	        	UpdatePropertyCache();
        }    
    }
    return end;    
}

bool UTL_SERIALIZER_PHX_PARALLEL_ITER::NextSegment()
{
    UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
	if (!IsSegmentValid) return false;
	
    // Generate sync event:
    if (HWSync && !ssm->IsSequenceRecording())
		LTXC::Core::HWContext::getCurrentThreadHWContext().usDelay() |=
    		Reg.getTag(0).get();

	// Go to the next segment:
    while (true) {
        ++(*SegmentIter); 
        if (SegmentIter->atEnd()) 
            break;

        IPins.FilterToTesterBusRsrc(**SegmentIter);
        if (IPins.Begin()->Valid()) {
            Reg.setResource(**SegmentIter);
            IsSegmentValid = true;
            return true;
        }
    }
    IsSegmentValid = false;    
    return false;
}    

bool UTL_SERIALIZER_PHX_PIN_SITE_ITER::End()
{
    UTL_STORED_STATES_MANAGER* ssm = UTL_STORED_STATES_MANAGER::GetStoredStatesManager();
	if (UTL_SERIALIZER_PIN_SITE_ITER::End())
    {
    	// Post a sync event at the end. Note that this is not entirely correct
        // since it will sync the last segment, but in reality it will be OK
        // when each segment runs in a separate thread and if not, in all likelyhood
        // the other segments will be done earlier. We are doing this sync for
        // the physical driver to post a settling delay, which would be 10us-acurate
        // at best. We don't want to sync upon each resource for performance reasons.
    	if (HWSync && IsSegmentValid && !ssm->IsSequenceRecording())
        {
			LTXC::Core::HWContext::getCurrentThreadHWContext().usDelay() |=
    			Reg.getTag(0).get();
        	IsSegmentValid = false;
        }
    	return true;
    }
    return false;
}
    
std::ostream &operator<< (std::ostream &out, const CriterionValueVector &val)
{
    out << "(";
    for (CriterionValueVector::const_iterator valIter = val.begin(); valIter != val.end(); ++valIter)
        out << ((valIter != val.begin()) ? "," : "") << ((double)*valIter);
    out << ")";
    return out;
}

std::ostream& operator<< (std::ostream &out, const UTL_SERIALIZE_CRITERION& val)
{
    out << "Type=" << (int)val.Type << ", Property=" << hex << (uintptr_t)val.Property << dec
        << ", ValueType=" << (int)val.ValueType << ", MatchReference=" << (int)val.MatchReference;
    return out;
}

std::ostream& operator<< (std::ostream &out, const UTL_SERIALIZE_CRITERIA& val)
{
    int idx = 0;
    for (std::vector<UTL_SERIALIZE_CRITERION>::const_iterator CriteriaIter = val.Criteria.begin();
        CriteriaIter != val.Criteria.end(); ++CriteriaIter, ++idx)
    {
        out << "[" << idx << "]=" << *CriteriaIter << std::endl;
    }
    return out;
}
#if 0
std::ostream &operator<< (std::ostream& out, const UTL_SERIALIZER& val)
{
    out << "UTL_SERIALIZER pins to serialize: " << val.GetPinsToSerialize().GetText() << ", ";
    out << " Pgid,Value pairs: " << std::endl;
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pvPairs = val.GetPgidAndValuesPairs();
    for (std::vector<UTL_PGID_AND_VALUES_PAIR>::const_iterator pvPairIter = pvPairs.begin(); pvPairIter != pvPairs.end(); ++pvPairIter)
        out << "Pin: " << pvPairIter->first << " values:" << ((CriterionValueVector)(pvPairIter->second)) << std::endl;
    out << std::endl;
    return out;
}
std::ostream &operator<< (std::ostream& out, const UTL_SERIALIZER_SCALAR& val)
{
    out << "UTL_SERIALIZER_SCALAR pins to serialize: " << val.GetPinsToSerialize().GetText() << ", ";
    out << " Pgid,Value pairs: " << std::endl;
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pvPairs = val.GetPgidAndValuesPairs();
    for (std::vector<UTL_PGID_AND_VALUES_PAIR>::const_iterator pvPairIter = pvPairs.begin(); pvPairIter != pvPairs.end(); ++pvPairIter)
        out << "Pin: " << pvPairIter->first << " values:" << ((CriterionValueVector)(pvPairIter->second)) << std::endl;
    out << std::endl;
    return out;
}
#endif
std::ostream &operator<< (std::ostream& out, const UTL_SERIALIZER_BASE& val)
{
    int num_pins = val.GetPinsToSerialize().GetNumPins();
    out << "\nUTL_SERIALIZER [" << num_pins << "] pins to serialize: ";
    if ( !val.GetPinsToSerialize().Valid() ) {
        out << "is invalid." << std::endl;
    } else {
        out << val.GetPinsToSerialize().GetText() << "." << std::endl;
    }
    out << "Pgid,Value pairs:";
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pvPairs = val.GetPgidAndValuesPairs();
    if ( pvPairs.empty() ) {
        out << " None." << std::endl;
    } else {
        out << " [" << pvPairs.size() << "] pairs." << std::endl;
        for (std::vector<UTL_PGID_AND_VALUES_PAIR>::const_iterator pvPairIter = pvPairs.begin(); pvPairIter != pvPairs.end(); ++pvPairIter)
            out << "Pgid: " << pvPairIter->first << " Values:" << ((CriterionValueVector)(pvPairIter->second)) << std::endl;
        out << std::endl;
    }
    return out;
}
