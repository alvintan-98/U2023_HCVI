////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jim Mosley (JRM)
// Module:      PerPinAliasMap.cxx
// Created:     Thursday, August 16, 2012
//
// Description:
//
// History:     Date        Author  Comments
//              ----------  ------  ------------------------------------------------
//              08/16/2012  JRM     Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <PerPinAliasMap.h>

#if !defined(STAND_ALONE)

//#include <StatusData.hxx>
#include "EV_Attr.hxx"
#include "TestProg.hxx"
#include "WFDescription.hxx"
#include "PrimitiveArrays.hxx"
#include "FlatArray.hxx"
#include "array_typedefs.hxx"
#include "HSIO_MemoryManager.hxx"
#include "VirtualSegmentAllocator.hxx"

#define GET_ALIAS_MAP_BY_ID(aliasMapId) \
                (EV_CURTP->GetAliasMap(aliasMapId))

#else // defined(STAND_ALONE)


#define GET_ALIAS_MAP_BY_ID(aliasMapId) \
                (SAC_TestProg::GetAliasMap(aliasMapId))

#endif // defined(STAND_ALONE)
#include <sstream>

//****************************************************************************
//  PerPinAliasMap Default Constructor.
//****************************************************************************
PerPinAliasMap::PerPinAliasMap( ):
    BaseSharedObject(),
    m_DefaultAliasMapId(-1),
    m_DomainDefaltAliasMapId(BASE_SHARED_SHMINFO, -1, 1, 0),
    m_PerPinAliasMapIds(BASE_SHARED_SHMINFO, -2, 1, 0),
    m_AliasMapIndexToAliasMapIds(BASE_SHARED_SHMINFO, -1, 1, 0),
    m_AliasToAliasGroupIds(),
    m_AliasToAliasIds(),
    m_AliasToScanAliasIds(),
    m_AliasToPatDir(),
    m_AliasToScanPatDir(),
    m_CacheDefined(false),
    LargestAliasId(0)
{
}

//****************************************************************************
//  PerPinAliasMap Destructor.
//****************************************************************************
PerPinAliasMap::~PerPinAliasMap()
{
}



//****************************************************************************
//  PerPinAliasMap Copy Constructor..
//****************************************************************************
PerPinAliasMap::PerPinAliasMap(const PerPinAliasMap& other):
    BaseSharedObject(other),
    m_DefaultAliasMapId(other.m_DefaultAliasMapId),
    m_DomainDefaltAliasMapId(other.m_DomainDefaltAliasMapId, BASE_SHARED_SHMINFO),
    m_PerPinAliasMapIds(other.m_PerPinAliasMapIds, BASE_SHARED_SHMINFO),
    m_AliasMapIndexToAliasMapIds(BASE_SHARED_SHMINFO, -1),
    m_AliasToAliasGroupIds(other.m_AliasToAliasGroupIds),
    m_AliasToAliasIds(other.m_AliasToAliasIds),
    m_AliasToScanAliasIds(other.m_AliasToScanAliasIds),
    m_AliasToPatDir(other.m_AliasToPatDir),
    m_AliasToScanPatDir(other.m_AliasToScanPatDir),
    m_CacheDefined(other.m_CacheDefined),
    LargestAliasId(other.LargestAliasId)
{
}

//****************************************************************************
//  PerPinAliasMap equal operator.
//****************************************************************************
bool PerPinAliasMap::operator==(const PerPinAliasMap& other) const
{
    return ((m_DefaultAliasMapId == other.m_DefaultAliasMapId) &&
            (m_PerPinAliasMapIds == other.m_PerPinAliasMapIds) &&
            (m_AliasMapIndexToAliasMapIds == other.m_AliasMapIndexToAliasMapIds) &&
            (m_AliasToAliasGroupIds == other.m_AliasToAliasGroupIds) &&
            (m_AliasToAliasIds == other.m_AliasToAliasIds) &&
            (m_AliasToPatDir == other.m_AliasToPatDir) &&
            (m_AliasToScanPatDir == other.m_AliasToScanPatDir) &&
            (m_AliasToScanAliasIds == other.m_AliasToScanAliasIds) &&
            (m_CacheDefined == other.m_CacheDefined));

}


//****************************************************************************
//  PerPinAliasMap not equal operator.
//****************************************************************************
bool PerPinAliasMap::operator!=(const PerPinAliasMap& other) const {
  return !(*this == other);
}


//****************************************************************************
//  PerPinAliasMap assignment operator.
//****************************************************************************
PerPinAliasMap& PerPinAliasMap::operator=(const PerPinAliasMap& other)
{
    BaseSharedObject::operator=(other);
    m_DefaultAliasMapId = other.m_DefaultAliasMapId;
    m_PerPinAliasMapIds = other.m_PerPinAliasMapIds;
    m_AliasMapIndexToAliasMapIds = other.m_AliasMapIndexToAliasMapIds;
    m_AliasToAliasGroupIds = other.m_AliasToAliasGroupIds;
    m_AliasToAliasIds = other.m_AliasToAliasIds;
    m_AliasToScanAliasIds = other.m_AliasToScanAliasIds;
    m_CacheDefined = other.m_CacheDefined;
    m_AliasToPatDir = other.m_AliasToPatDir;
    m_AliasToScanPatDir = other.m_AliasToScanPatDir;
    return *this;
}



//****************************************************************************
//  Merges the contents of the other PerPinAliasMap into this PerPinAliasMap. 
//  The domain_index is used to tell where to copy the default AliasMapId to.
//  This merged alias map is used by the PatternGroup and contains the combined
//  AliasMaps from all domains. There is a DefaultAliasMap per Domain. Returns true
//  if the merge was done correctly.
//****************************************************************************
bool PerPinAliasMap::
MergeAliasMaps(const PerPinAliasMap& other, int domain_index, std::string namespaceName)
{
    if (domain_index < 0) return false;

    // merge the contents of the PerPinAliasMapIds

    int num_pins = other.GetNumPins();
    m_PerPinAliasMapIds.PreSize(num_pins-1);
    int * other_rawids = other.GetPerPinRawIds();
    int * rawids = GetPerPinRawIds();
    for (int pin = 0; pin<num_pins; pin++) {
	if (other_rawids[pin] > -2)
        {
            if (rawids[pin] == -2)
                rawids[pin] = other_rawids[pin];
            else if (rawids[pin] != other_rawids[pin])
            {
                std::ostringstream errMsg;
                errMsg << " pin " << EV_NS(EV_Pgid(pin).GetName()) 
                       << " has conflicting AliasMap settings in namespace " << namespaceName;
                return false;
            }
        }
    }
    

    if ((m_DomainDefaltAliasMapId[domain_index] >= 0) && (m_DomainDefaltAliasMapId[domain_index] != other.GetDefaultAliasMapId()))
        return false;			// Conflict in Default AliasMaps

    // merge default AliasMapId data
    m_DomainDefaltAliasMapId[domain_index] = other.GetDefaultAliasMapId();

    // merge the alias map ids used 
    int num_alias_maps_other = other.GetNumAliasMaps();
    for (int alias_map_index = 0; alias_map_index < num_alias_maps_other; alias_map_index++) {
	int other_alismapid = other.GetAliasMapIdByIndex(alias_map_index);
	if (m_AliasMapIndexToAliasMapIds.FindValue(other_alismapid) == -1) 
	    m_AliasMapIndexToAliasMapIds[m_AliasMapIndexToAliasMapIds.LargestDefined() + 1] = other_alismapid;
    }

    return true;
}


//****************************************************************************
//  PerPinAliasMap::DefinePins
//
//  PerSize the PerPinAliasMapIds and Defined the pins that are used by
//  this PerPinAliasMap.  The defined pins will be defaulted to -1 which
//  that says the pin is to use the default aliasmapid.
//  lost.
//
//****************************************************************************
void PerPinAliasMap::DefinePins(EV_Pgid pins)
{
    int maxPgid = (int)pins.Largest();
    m_PerPinAliasMapIds.PreSize(maxPgid);
    int num_pins = 0;
    int* pin_list = pins.GetPinList(num_pins);

    int* perPinAliasMapIds = m_PerPinAliasMapIds.GetArray();
    for (int pin_index=0; pin_index < num_pins; pin_index++) {
	// define all pins to default aliasmapid to start
	perPinAliasMapIds[pin_list[pin_index]] = -1;
    }
}

//****************************************************************************
//  PerPinAliasMap::Zap
//
//  Reset the AliasMapObject to its original state (No Pins)
//
//****************************************************************************
void PerPinAliasMap::Zap(void)
{
    m_DefaultAliasMapId = -1;
    m_PerPinAliasMapIds.Zap();               // Remove all PerPin Alias Map info
    m_AliasMapIndexToAliasMapIds.Zap();      // Remove all AliasMapIds by Index info
    m_AliasToPatDir.clear();
    m_AliasToScanPatDir.clear();
    LargestAliasId = 0;
    ClearCache();                       // Clear all caches (if necessary)
}



//****************************************************************************
//  Returns the ID of the AliasMap associated with the pin specified. If no per-pin
//  AliasMap has been set, the default AliasMap for the specified domain_index will 
//  be returned. -1 if neither the default or per-pin AliasMap has been specified.
//  If domain_index == -1, the non-mtd version will be returned.
//****************************************************************************
int PerPinAliasMap::
GetAliasMapId(int pgid, int domain_index) const
{
    int defAliasMapId = -1;
    int aliasMapId = -1;
    if (domain_index == -1)
	defAliasMapId = m_DefaultAliasMapId;
    else if (domain_index <= m_DomainDefaltAliasMapId.LargestDefined())
	defAliasMapId = m_DomainDefaltAliasMapId[domain_index]; 

    if ((pgid >= 0) && (pgid < GetNumPins()))
    {
        aliasMapId = m_PerPinAliasMapIds[pgid];

        if (aliasMapId == -1)
            aliasMapId = defAliasMapId;    // Use the default AliasMap when Per-pin map as not been set
    }

    return aliasMapId;
}


//****************************************************************************
//  Returns the ID of the default AliasMap for the specified domain_index. 
// -1 will be  returned if no default Alias Map has been specified.
//  If domain_index == -1, the non-mtd version will be returned.
//****************************************************************************
int PerPinAliasMap::
GetDefaultAliasMapId(int domain_index) const
{
    int aliasmapid  = -1;
    if (domain_index < 0) 
	aliasmapid  = m_DefaultAliasMapId;
    else
	aliasmapid = m_DomainDefaltAliasMapId[domain_index];
    return aliasmapid;
}


//****************************************************************************
//  Returns the pointer to the AliasMap associated with the pin specified ad
//  domain_index. A pointer to the default Alias Map will be returned if no per-pin AliasMap
//  has been specified. NULL will be returned when neither a per-pin AliasMap
//  nor the default AliasMap have been specified.
//****************************************************************************
const UNO_AliasMap* PerPinAliasMap::
GetAliasMap(int pgid, int domain_index) const
{
    UNO_AliasMap* aliasMap = NULL;
    int aliasMapId = GetAliasMapId(pgid, domain_index);

    if (aliasMapId >= 0)   // Alias Map Exists
        aliasMap = GET_ALIAS_MAP_BY_ID(aliasMapId);

    return aliasMap;
}


//****************************************************************************
//  Returns the pointer to the default AliasMap for the specified domain_idnex.
//  NULL will be returned when the default AliasMap has not been specified.
//****************************************************************************
const UNO_AliasMap* PerPinAliasMap::
GetDefaultAliasMap(int domain_index) const
{
    UNO_AliasMap* aliasMap = NULL;
    int aliasmapid = -1;
    if (domain_index == -1)
	aliasmapid = m_DefaultAliasMapId;
    else
	aliasmapid =  m_DomainDefaltAliasMapId[domain_index];
    if (aliasmapid >= 0)    // Default Alias Map Exists
        aliasMap = GET_ALIAS_MAP_BY_ID(m_DefaultAliasMapId);
    
    return aliasMap;
}



//****************************************************************************
//  PerPinAliasMap::GetAliasMapIdByIndex
//
//  Returns the Id of the AliasMap associated with the AliasMap Index specified.
//  Index 0 always returns the default AliasMap by convention. The unset id
//  value of -1 will be returned as for Indexes that are not used (out of range).
//
//****************************************************************************
int PerPinAliasMap::GetAliasMapIdByIndex(int aliasMapIdx) const
{
    int aliasMapId = -1;        // Unset setting.

    if ((aliasMapIdx >= 0) && (aliasMapIdx <= m_AliasMapIndexToAliasMapIds.LargestDefined() + 1)) // LargestDefined + 1 is size
        aliasMapId = m_AliasMapIndexToAliasMapIds[aliasMapIdx]; 

    return aliasMapId;
}


//****************************************************************************
//  PerPinAliasMap::GetAliasMapByIndex
//
//  Returns the pointer to the AliasMap associated with the AliasMap Index
//  specified. Index 0 always returns the default AliasMap by convention.
//  NULL will be returned for Indexes that are not used (out of range).
//
//****************************************************************************
const UNO_AliasMap* PerPinAliasMap::GetAliasMapByIndex(int aliasMapIdx) const
{
    UNO_AliasMap* aliasMap = NULL;
    int aliasMapId = GetAliasMapIdByIndex(aliasMapIdx);

    if (aliasMapId >= 0)   // Alias Map Exists
        aliasMap = GET_ALIAS_MAP_BY_ID(aliasMapId);

    return aliasMap;
}

//**************************************************************************** 
//  Set the AliasMap that will be used as the default AliasMap for the specified
//  domain_index (used for the PatternGroup version of the PerPinAliasMap.
//****************************************************************************
bool PerPinAliasMap::
SetDefaultAliasMap(int aliasMapId, int domain_index)
{
    if (aliasMapId < 0 )   // Return false if no AliasMap.
        return false;

    if (domain_index == -1) {
	if (aliasMapId == m_DefaultAliasMapId)
	    return true;
	
        // Remove all occurrences of the old Default AliasMap from PerPinAliasMap
	int idx = m_AliasMapIndexToAliasMapIds.FindValue(m_DefaultAliasMapId);

	if (idx >= 0) {
	    // Default AliasMap has been used as PerPin AliasMap - Clean up redundancies
	    
	    m_AliasMapIndexToAliasMapIds.Squeeze(idx); // Remove the from list the duplicate of the default AliasMap.
	    
	    // Remove all occurrences of Default AliasMap from PerPinAliasMap
	    
	    for (int pgid = 0; pgid < GetNumPins(); pgid++) {
		if (m_PerPinAliasMapIds[pgid] == aliasMapId)
		    m_PerPinAliasMapIds[pgid] = -1;
	    }
	}
	m_DefaultAliasMapId = aliasMapId;
	//	m_AliasMapIndexToAliasMapIds[0] = aliasMapId;
    }
    else {
	if (aliasMapId == m_DomainDefaltAliasMapId[domain_index])
	    return true;
	m_DomainDefaltAliasMapId[domain_index] = aliasMapId;
    }
	
    if (m_AliasMapIndexToAliasMapIds.FindValue(aliasMapId) == -1) // First use of AliasMap -- Append to list
        m_AliasMapIndexToAliasMapIds[m_AliasMapIndexToAliasMapIds.LargestDefined() + 1] = aliasMapId;
    
    return true;
}


//****************************************************************************
//  Set the AliasMap for the specified pin.
//****************************************************************************
bool PerPinAliasMap::
SetPinAliasMap(int pgid, int aliasMapId, int domain_index)
{
    int alias_map_id = -1;
    if ((aliasMapId < 0) || (pgid < 0) ||  (m_PerPinAliasMapIds[pgid] >= 0))
        return false;           // Return false if no AliasMap or setting same pgid again.

    alias_map_id = aliasMapId;
    if (domain_index == -1) {
	if (aliasMapId == m_DefaultAliasMapId) 
	    alias_map_id = -1;
    }
    else {
	if (aliasMapId == m_DomainDefaltAliasMapId[domain_index])
	    alias_map_id = -1;
    }

    m_PerPinAliasMapIds[pgid] = alias_map_id;

    if (m_AliasMapIndexToAliasMapIds.FindValue(aliasMapId) == -1) // First use of AliasMap -- Append to list
        m_AliasMapIndexToAliasMapIds[m_AliasMapIndexToAliasMapIds.LargestDefined() + 1] = aliasMapId;

    return true;
}

//****************************************************************************
//  PerPinAliasMap::GetAliasGroupId
//
//  Returns the AliasGroupId for the pin and alias specified.
//
//****************************************************************************
int PerPinAliasMap::GetAliasGroupId(int pgid, char aliasChar, int domain_index) const
{
    int aliasGroupId = -1;

    if (pgid >= 0)
    {
        if (m_CacheDefined)
        {
            // Cache exists for pgid -- Use it to get GroupID for speed.

            const AliasToIntList& aliasToGroupIdList =  m_AliasToAliasGroupIds[pgid];

            if ((aliasChar >= 0) && (aliasChar < aliasToGroupIdList.size()))
            {
                aliasGroupId = aliasToGroupIdList[aliasChar];
            }
        }
        else
        {
            // No cache exists for pgid -- Get GroupId from AliasMap object (Call from testprogram in non-Standalone mode)

            const UNO_AliasMap* aliasMap = GetAliasMap(pgid, domain_index);

            if (aliasMap != NULL)
                aliasGroupId = aliasMap->AliasToAliasGroupId(aliasChar);
        }
    }

    return aliasGroupId;
}


//****************************************************************************
//  PerPinAliasMap::GetAliasId
//
//  Returns the AliasId for the pin and alias specified and domain_index.
//
//****************************************************************************
int PerPinAliasMap::GetAliasId(int pgid, char aliasChar, int domain_index) const
{
    int aliasId = -1;

    if (pgid >= 0)
    {
        if (m_CacheDefined)
        {
            // Cache exists  -- Use it to get AliasIds for speed

            const AliasToIntList& aliasToAliasIdList = m_AliasToAliasIds[pgid];

            if ((aliasChar >= 0) && (aliasChar < aliasToAliasIdList.size()))
            {
                aliasId = aliasToAliasIdList[aliasChar];
            }
        }
        else
        {
            // No cache not setup -- Get AliasId from AliasMap object

            const UNO_AliasMap* aliasMap = GetAliasMap(pgid, domain_index);

            if (aliasMap != NULL)
                aliasId = aliasMap->AliasToAliasId(aliasChar);
        }
    }

    return aliasId;
}


//****************************************************************************
//  Returns the Alias for the pin and alias specified.
//****************************************************************************
char PerPinAliasMap::GetAlias(int pgid, int aliasId) const
{
    char alias = static_cast<char>(0);
    const UNO_AliasMap* aliasMap = GetAliasMap(pgid);

    if (aliasMap)
        alias = aliasMap->AliasIdToAlias(aliasId);

    return alias;
}

//****************************************************************************
//  Returns the ScanAliasId for the pin and alias specified.
//****************************************************************************
int PerPinAliasMap::
GetScanAliasId(int pgid, char aliasChar) const
{
   int scanAliasId = -1;

    if (pgid >= 0)
    {
        if (m_CacheDefined)
        {
            // Cache exists  -- Use it to get AliasIds for speed

            const AliasToIntList& aliasToScanAliasIdList = m_AliasToScanAliasIds[pgid];

            if ((aliasChar >= 0) && (aliasChar < aliasToScanAliasIdList.size()))
            {
                scanAliasId = aliasToScanAliasIdList[aliasChar];
            }
        }
        else
        {
            // No cache not setup -- Get AliasId from AliasMap object

            const UNO_AliasMap* aliasMap = GetAliasMap(pgid);

            if (aliasMap != NULL)
                scanAliasId = aliasMap->GetScanAliasId(aliasChar);
        }
    }

    return scanAliasId;
}

//****************************************************************************
// Returns the parnter alias that has the same direction as the specified alias but the data
// value that is specified.
//****************************************************************************
int PerPinAliasMap::GetPartnerAliasId(int pgid, int targetAliasId, int targetData, int domain_index) const
{
    int partnerAliasId = -1;
    const UNO_AliasMap* aliasMap = GetAliasMap(pgid, domain_index);

    if (aliasMap)
        partnerAliasId = aliasMap->GetPartnerAliasId(targetAliasId, targetData);

    return partnerAliasId;
}

//****************************************************************************
// Returns the data value for the specified alias char. If the alias is not valid,
// -1 will be returned.
//****************************************************************************
int PerPinAliasMap::GetAliasData(int pgid, char alias, int domain_index) const
{
    int aliasData = -1;
    const UNO_AliasMap* aliasMap = GetAliasMap(pgid, domain_index);

    if (aliasMap)
        aliasData = aliasMap->GetAliasData(alias);

    return aliasData; // call GetDataValue in UNO_AliasMap
}



//-----------------------------------------------------------------------------
// Returns Alias information for the specified alias. The information for this
// alias is returned through reference parameters. If the alias
// is not a RefAlias, the refalias will be returned as char(0). If
// alias is a RefAlias, the source, dir and data of the referenced alias
// will be returend.  The return value will be false if the alias is not
// in the AliasMap.
//-----------------------------------------------------------------------------
bool PerPinAliasMap::
GetAliasData(int pgid, char alias, UNAM_SOURCE& source, UNAM_DIR& dir, int& data, char& refalias) const
{
    source = UNAM_SOURCE_UNDEF;
    dir = UNAM_DIR_UNDEF;
    data = -1;
    refalias = UNAM_EMPTY_ALIAS;
    bool status = false;

    const UNO_AliasMap* aliasMap = GetAliasMap(pgid);

    if (aliasMap)
        status =  aliasMap->GetAliasData(alias, source, dir, data, refalias);

    return status;
}

//****************************************************************************
// returns the num_data bits for the specified alias
//****************************************************************************
int PerPinAliasMap::GetNumDataBits(int pgid, char alias, int domain_index) const
{
    int numDataBits = -1;
    const UNO_AliasMap* aliasMap = GetAliasMap(pgid, domain_index);

    if (aliasMap)
        numDataBits = aliasMap->GetNumDataBits(alias);

    return numDataBits;
}


//****************************************************************************
//  Returns the number of AliasMaps used. Minimum value is 1 for the default
//  AliasMap (whether specified or not.)
//****************************************************************************
int PerPinAliasMap::
GetNumAliasMaps() const
{
    // if the AliasMap is being used as merged PerPinAliasMap, the All the ids are stored in the m_AliasMapIndexToAliasMapIds
    // list, otherwize the DefaultAliasMap is stored seperately.
    return (m_AliasMapIndexToAliasMapIds.LargestDefined() + 1); // Num of per-pin AliasMaps used + 1 for default AliasMap
}



//****************************************************************************
//  PerPinAliasMap::createCache(void)
//
//  Create the cache using the Default and Per-Pin AliasMaps
//
//****************************************************************************
void PerPinAliasMap::CreateCache(void)
{
	const UNO_AliasMap* aliasMap = NULL;
	int numPins = GetNumPins();
	int size = 0;
	const char* aliases = NULL;
	char alias = -1;
	int numAliases = 0;
	unsigned int maxNumAliasPerPin = 0;

	ClearCache();                                 // Ensure that were starting from cleared caches.

	m_AliasToAliasGroupIds.resize(numPins);   // Resize to num pins.
	m_AliasToAliasIds.resize(numPins);        // Resize to num pins.
	m_AliasToScanAliasIds.resize(numPins);    // Resize to num pins.

	m_AliasToPatSel.resize(numPins);
	m_AliasToScanPatSel.resize(numPins);
        m_AliasToPatDir.resize(numPins);
        m_AliasToScanPatDir.resize(numPins);

	for (int pgid = 0; pgid < numPins; pgid++) {
		//maxNumAliasPerPin = 0;

		aliasMap = GetAliasMap(pgid);   // Get the resolved AliasMap object

		if (aliasMap != NULL) {
			// Get the size of the per-pin alias cache for pgid

			for (int groupIdx = 0; groupIdx < aliasMap->GetNumberOfGroups(); groupIdx++) {
				aliases = aliasMap->GetGroupAliases(groupIdx);

				if (aliases != NULL) {
					numAliases = strlen(aliases);

					//maxNumAliasPerPin = std::max((int)maxNumAliasPerPin, numAliases);

					for (int ii = 0; ii < numAliases; ii++) {
						size = std::max(size, static_cast<int>(aliases[ii]+1));
					}
				}
			}

			// Initialize the caches to the correct size

			AliasToIntList& aliasToGroupIdList =  m_AliasToAliasGroupIds[pgid];
			AliasToIntList& aliasToAliasIdList = m_AliasToAliasIds[pgid];
			AliasToIntList& aliasToScanIdList = m_AliasToScanAliasIds[pgid];
                        AliasToIntList& aliasToPatDirList = m_AliasToPatDir[pgid];
                        AliasToIntList& aliasToScanPatDirList = m_AliasToScanPatDir[pgid];

			aliasToGroupIdList.resize(size);
			aliasToAliasIdList.resize(size);
			aliasToScanIdList.resize(size);

			std::vector<UTL::PatSelField>& aliasToPatSelList = m_AliasToPatSel[pgid];
			std::vector<UTL::PatSelField>& aliasToScanPatSelList = m_AliasToScanPatSel[pgid];

/*			aliasToPatSelList indexed by alias id
 			unsigned numPatSelPerPin = maxNumAliasPerPin*aliasMap->GetNumberOfGroups();
			aliasToPatSelList.resize(numPatSelPerPin);
			aliasToScanPatSelList.resize(numPatSelPerPin);*/
			aliasToPatSelList.resize(size);	// indexed by alias
			aliasToScanPatSelList.resize(size);
                        aliasToPatDirList.resize(size);
                        aliasToScanPatDirList.resize(size);

			// Initialize both caches to default (unset) values.

			for (int idx = 0; idx < aliasToGroupIdList.size(); idx++) {
				aliasToGroupIdList[idx] = -1;    // Default to unset ID value (-1)
				aliasToAliasIdList[idx] = -1;    // Default to unset ID value (-1)
			}

			for (int idx = 0; idx < aliasToPatSelList.size(); idx++) {
				aliasToPatSelList[idx] = UTL::InvalidPatSel;
				aliasToScanPatSelList[idx] = UTL::InvalidPatSel;
			}

                        for (int idx = 0; idx < aliasToPatDirList.size(); idx++) {
                                aliasToPatDirList[idx] = UNAM_DIR_UNDEF;
                                aliasToScanPatDirList[idx] = UNAM_DIR_UNDEF;
                        }  

			// Add in the groupId and aliasId per alias data from the resolved AliasMap object.

			for (int groupIdx = 0; groupIdx < aliasMap->GetNumberOfGroups(); groupIdx++) {
				aliases = aliasMap->GetGroupAliases(groupIdx);

				if (aliases != NULL) {
					numAliases = strlen(aliases);

					if (numAliases > 0) {
						int groupId = aliasMap->AliasToAliasGroupId(aliases[0]);

						for (int ii = 0; ii < numAliases; ii++) {
							alias = aliases[ii];
							aliasToGroupIdList[alias] = groupId;
							aliasToAliasIdList[alias] = aliasMap->AliasToAliasId(alias);
							aliasToScanIdList[alias] = aliasMap->GetScanAliasId(alias);

                                                        aliasToPatDirList[alias] = aliasMap->GetAliasDirection(alias);
                                                        aliasToScanPatDirList[alias] = aliasMap->GetAliasScanDirection(alias);

							m_AliasToPatSel[pgid][alias] = aliasMap->GetPatSelect(alias, false);
							m_AliasToScanPatSel[pgid][alias] = aliasMap->GetPatSelect(alias, true);
						}
					}
				}
			}
		}
	}

	m_CacheDefined = true;
}

//****************************************************************************
//  PerPinAliasMap::ClearCache(void)
//
//  Clear out the cache out
//
//****************************************************************************
void PerPinAliasMap::ClearCache(void)
{
	if (m_CacheDefined) {
		m_AliasToAliasGroupIds.clear();		// Clear up the Group IDs cache
		m_AliasToAliasIds.clear();			// Clear up the Group IDs cache
		m_AliasToPatSel.clear();			// clear AliasToPatSel cache for normal vector
		m_AliasToScanPatSel.clear();		// clear AliasToScanPatSel cache for scan vector
                m_AliasToPatDir.clear();
                m_AliasToScanPatDir.clear();
		m_CacheDefined = false;
	}
}


UNAM_DIR PerPinAliasMap::
GetPatDir(int pgid, char aliasChar, bool isScan) const
{
    int patDir = UNAM_DIR_UNDEF;
    if (pgid >= 0) {
        if (m_CacheDefined ) {
            if (isScan ) 
                patDir = m_AliasToScanPatDir[pgid][aliasChar];
            else
                patDir = m_AliasToPatDir[pgid][aliasChar];
        } else {
            const UNO_AliasMap* aliasMap = GetAliasMap(pgid);
            if (aliasMap != NULL) {    
                if (isScan)  
                    patDir = aliasMap->GetAliasScanDirection(aliasChar);
                else 
                    patDir = aliasMap->GetAliasDirection(aliasChar);
            }
        }
    }
    return (UNAM_DIR)patDir;
}


//****************************************************************************
// Returns the source for the aliasChar for given pin pgid.
// Returns UNAM_SOURCE_UNDEF as invalid value.
//****************************************************************************
UNAM_SOURCE PerPinAliasMap::
GetAliasSrc(int pgid, char aliasChar, int domain_index) const
{
    UNAM_SOURCE aliasSrc = UNAM_SOURCE_UNDEF;
    if (pgid >= 0) {
        const UNO_AliasMap* aliasMap = GetAliasMap(pgid, domain_index);
        if (aliasMap != NULL) {
            aliasSrc = aliasMap->GetAliasSource(aliasChar);
        }
    }
    return (aliasSrc);
}

//****************************************************************************
// Print out debug information about the PerPinAliasMap class
//****************************************************************************
void PerPinAliasMap::
DebugDump(FILE *file, unsigned int indent, const char* selector) const
{
	fprintf (file, "Dump of PerPinAliasMap object \n");
	const UNO_AliasMap* default_alias_map = GetDefaultAliasMap();
	if (default_alias_map != NULL)
		fprintf (file, "%sDefault AliasMap = %s (id = %d)\n", EV_NS(Indent(indent+1)), EV_NS(default_alias_map->GetName()), m_DefaultAliasMapId);
	else
		fprintf (file, "%sDefault AliasMap Invalid (id = %d)\n", EV_NS(Indent(indent+1)), m_DefaultAliasMapId);  //SPR 161389 

	int num_per_pin_maps = GetNumPins();
	fprintf (file, "%sNum Pins = %d,\n", EV_NS(Indent(indent+1)), num_per_pin_maps);
	for (int pin = 0; pin < num_per_pin_maps; pin++) {
		const UNO_AliasMap* pin_alias_map = GetAliasMap(pin);
		if (pin_alias_map != NULL)
			fprintf (file, "%sAliasMapId[%d] = %d, RevolvedAliasMap[%d] = %s (id = %d)\n", EV_NS(Indent(indent+1)), pin,
						m_PerPinAliasMapIds[pin], pin, EV_NS(pin_alias_map->GetName()), pin_alias_map->GetId());
		else
			fprintf (file, "%sAliasMap[%d] = %d,  ResolvedAliasMap  Invalid\n", EV_NS(Indent(indent+1)), pin,
						m_PerPinAliasMapIds[pin]);  //SPR 161389 
	}
	fprintf (file, "End Dump of PerPinAliasMap object \n\n");

}

//****************************************************************************
//  Get the pattern select from caches
//****************************************************************************
UTL::PatSelField PerPinAliasMap::GetPatSel(int pgid, char aliasChar, bool isScan) const
{
	UTL::PatSelField pSelValue = UTL::InvalidPatSel;

	if ( pgid >= 0) {
		if ( m_CacheDefined ) {
			// Cache exists for pgid -- Use it to get PSelId for speed.

			const AliasToIntList& aliasToGroupIdList =  m_AliasToAliasGroupIds[pgid];

			if ( (aliasChar >= 0) && (aliasChar < aliasToGroupIdList.size()) ) {
				if ( isScan )
					pSelValue =  m_AliasToScanPatSel[pgid][aliasChar];
				else
					pSelValue =  m_AliasToPatSel[pgid][aliasChar];
			}
		} else {
			// No cache exists for pgid -- Get PSelId from AliasMap object (Call from testprogram in non-Standalone mode)

			const UNO_AliasMap* aliasMap = GetAliasMap(pgid);
			if ( aliasMap != NULL )
				pSelValue = aliasMap->GetPatSelect(aliasChar, isScan);
		}
	}
	return pSelValue;
}

























