#pragma once
/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      PerPinAliasMap.h

   Created:
      3/11/93

   Purpose:
      Definition of the Per-Pin Alias Map object.

   History:


 ***************************************************************************/

#include <stdio.h>
#include <vector>

#include <EVO_AliasMap.hxx>

typedef std::vector<int> AliasToIntList;
typedef std::vector<AliasToIntList > AliasListVector;
typedef std::vector<std::vector<UTL::PatSelField > > AliasPatSelVector; // indexed by pgid and alias
/****************************************************************************
                               PerPinAliasMap Class
****************************************************************************/
class PerPinAliasMap : public BaseSharedObject {
public:
        PerPinAliasMap();
        virtual ~PerPinAliasMap();
        PerPinAliasMap(const PerPinAliasMap& other);

        bool operator==(const PerPinAliasMap& other) const;
        bool operator!=(const PerPinAliasMap& other) const;
        PerPinAliasMap& operator=(const PerPinAliasMap& other);

        //****************************************************************************
        //  Merges the contents of the other PerPinAliasMap into this PerPinAliasMap. 
        //  The domain_index is used to tell where to copy the default AliasMapId to.
        //  This merged alias map is used by the PatternGroup and contains the combined
        //  AliasMaps from all domains. There is a DefaultAliasMap per Domain. Returns
        //  true if the merge was done correctly.
        //****************************************************************************
        bool MergeAliasMaps(const PerPinAliasMap& other, int domain_index, std::string namespaceName);
	

	//****************************************************************************
        //  PerPinAliasMap::DefinePins
	//
	//  PerSize the PerPinAliasMapIds and Defined the pins that are used by
	//  this PerPinAliasMap.  The defined pins will be defaulted to -1 which
	//  that says the pin is to use the default aliasmapid.
	//  lost.
	//
	//****************************************************************************
        void DefinePins(EV_Pgid pins);

        //****************************************************************************
        //  Reset the AliasMapObject to its original state (No Pins)
        //****************************************************************************
        void Zap(void);

        //****************************************************************************
        //  Returns the ID of the AliasMap associated with the pin specified. If no per-pin
        //  AliasMap has been set, the default AliasMap for the specified domain_index will 
        //  be returned. -1 if neither the default or per-pin AliasMap has been specified.
        //  If domain_index == -1, the non-mtd version will be returned.
        //****************************************************************************
        int GetAliasMapId(int pgid, int domain_index = -1) const;


        //****************************************************************************
        //  Returns the ID of the default AliasMap for the specified domain_index. 
        // -1 will be  returned if no default Alias Map has been specified.
        //  If domain_index == -1, the non-mtd version will be returned.
        //****************************************************************************
        int GetDefaultAliasMapId(int domain_index = -1) const;
        

        //****************************************************************************
        //  Returns the pointer to the AliasMap associated with the pin specified ad
        //  domain_index. A pointer to the default Alias Map will be returned if no per-pin AliasMap
        //  has been specified. NULL will be returned when neither a per-pin AliasMap
        //  nor the default AliasMap have been specified.
        //  If domain_index == -1, the non-mtd version will be returned.
        //****************************************************************************
        const UNO_AliasMap* GetAliasMap(int pgid, int domain_index = -1) const;


        //****************************************************************************
        //  Returns the pointer to the default AliasMap for the specified domain_idnex.
        //  NULL will be returned when the default AliasMap has not been specified.
        //  If domain_index == -1, the non-mtd version will be returned.
        //****************************************************************************
        const UNO_AliasMap* GetDefaultAliasMap(int domain_index = -1) const;
        
        //****************************************************************************
        //  Returns the Id of the AliasMap associated with the AliasMap Index specified.
        //  Index 0 always returns the default AliasMap by convention. The unset id
        //  value of -1 will be returned as for Indexes that are not used (out of range).
        //****************************************************************************
        int GetAliasMapIdByIndex(int aliasMapIndex) const;

        //****************************************************************************
        //  Returns the pointer to the AliasMap associated with the AliasMap Index
        //  specified. Index 0 always returns the default AliasMap by convention.
        //  NULL will be returned for Indexes that are not used (out of range).
        //****************************************************************************
        const UNO_AliasMap* GetAliasMapByIndex(int aliasMapIdx) const;

        //****************************************************************************
        //  Set the AliasMap that will be used as the default AliasMap for the specified
        //  domain_index (used for the PatternGroup version of the PerPinAliasMap.
        //  If domain_index == -1, the non-mtd version will be returned.
        //****************************************************************************
        bool SetDefaultAliasMap(int aliasMapId, int domain_index = -1);


        //****************************************************************************
        //  Set the AliasMap for the specified pin.
        //  If domain_index == -1, the non-mtd version will be returned.
        //****************************************************************************
        bool SetPinAliasMap(int pgid, int aliasMapId, int domain_index = -1);
        
        //****************************************************************************
        //  Returns the AliasGroupId for the pin, alias, and domain_index specified.
        //  If domain_index == -1, the non-mtd version will be returned.
        //****************************************************************************
        int GetAliasGroupId(int pgid, char aliasChar, int domain_index = -1) const;

        //****************************************************************************
        //  Returns the AliasId for the pin and alias specified and domain_index
        //  If domain_index == -1, the non-mtd version will be returned.
        //****************************************************************************
        int GetAliasId(int pgid, char aliasChar, int domain_index = -1) const;

        //****************************************************************************
        //  Returns the Alias for the pin and alias specified.
        //****************************************************************************
        char GetAlias(int pgid, int aliasId) const; //  calls AliasIdToAlias on UNO_AliasMap

        //****************************************************************************
        //  Returns the ScanAliasId for the pin and alias specified.
        //****************************************************************************
        int GetScanAliasId(int pgid, char aliasChar) const;

        //****************************************************************************
        // Returns the parnter alias that has the same direction as the specified alias but the data
        // value that is specified.
        //  If domain_index == -1, the non-mtd version will be returned.
        //****************************************************************************
        int GetPartnerAliasId(int pgid, int targetAliasId, int targetData, int domain_index = -1) const;

        //****************************************************************************
        // Returns the data value for the specified alias char and domain_index. If the 
	// alias is not valid, -1 will be returned.
        //  If domain_index == -1, the non-mtd version will be returned.
        //****************************************************************************
        int GetAliasData(int pgid, char alias, int domain_index = -1) const;

        //-----------------------------------------------------------------------------
        // Returns Alias information for the specified alias. The information for this
        // alias is returned through reference parameters. If the alias
        // is not a RefAlias, the refalias will be returned as char(0). If
        // alias is a RefAlias, the source, dir and data of the referenced alias
        // will be returend.  The return value will be false if the alias is not
        // in the AliasMap.
        //-----------------------------------------------------------------------------
        bool GetAliasData(int pin, char alias, UNAM_SOURCE& source, UNAM_DIR& dir, int& data, char& refalias) const;



        //****************************************************************************
        // returns the num_data bits for the specified alias
        //  If domain_index == -1, the non-mtd version will be returned.
        //****************************************************************************
        int GetNumDataBits(int pgid, char alias, int domain_index = -1) const;

        //****************************************************************************
        //  Returns the number of pins specified for the PerPinAliasMap object.
        //****************************************************************************
        int GetNumPins() const
        {
            return m_PerPinAliasMapIds.GetSize();   // NumPins is the size of the m_PerPinAliasMapIds vector.
        }

        //****************************************************************************
        //  Returns the number of AliasMaps used. Minimum value is 1 for the default
        //  AliasMap (whether specified or not.)
        //****************************************************************************
        int GetNumAliasMaps() const;

        //****************************************************************************
        //  Create the cache using the Default and Per-Pin AliasMaps
        //****************************************************************************
        void CreateCache(void);

        //****************************************************************************
        //  Clear out the caches
        //****************************************************************************
        void ClearCache(void);

        UNAM_DIR GetPatDir(int pgid, char aliasChar, bool is_scan) const;


        //****************************************************************************
        // Returns the source for the aliasChar for given pin pgid and domain_index.
        // Returns UNAM_SOURCE_UNDEF as invalid value.
        //  If domain_index == -1, the non-mtd version will be returned.
        //****************************************************************************
        UNAM_SOURCE GetAliasSrc(int pgid, char aliasChar, int domain_index = -1) const;

        //****************************************************************************
	// Print out debug information about the PerPinAliasMap class
        //****************************************************************************
	void DebugDump(FILE *file = stderr, unsigned int indent =0, const char* selector = NULL) const;

	//****************************************************************************
	//  Get the pattern select from caches
	//****************************************************************************
        UTL::PatSelField GetPatSel(int pgid, char aliasChar, bool isScan) const;

	//****************************************************************************
        // Returns the Raw AliasMapIds (-2 not user, -1 default, > 0 AliasMapIds. Used
        // by the MergeAliasMaps method.
	//****************************************************************************
	int* GetPerPinRawIds() const  { return m_PerPinAliasMapIds.GetArray(); }
	
private:
        int m_DefaultAliasMapId;                 // Contains the default AliasMapId.
	IntArray m_DomainDefaltAliasMapId;      // default AliasMapId per domain (used in PatternGroup)
        IntArray m_PerPinAliasMapIds;            // Stores AliasMapIds per pgid. Defaults back to Default Alias Map when unset.
        IntArray m_AliasMapIndexToAliasMapIds;   // Stores AliasMapIds to be looked up by AliasMap Index (Default is always 0).
        AliasListVector m_AliasToAliasGroupIds;  // Cache to store GroupIDs per-pin per AliasChar (Unset values are -1)
        AliasListVector m_AliasToAliasIds;       // Cache to store AliasIDs per-pin per AliasChar (Unset values are -1)
        AliasListVector m_AliasToScanAliasIds;   // Cache to store AliasScanIDs per-pin per AliasChar (Unset values are -1)
        bool m_CacheDefined;                     // Indicates whether caches have been built and ready to use.
	int LargestAliasId;

	// caching pattern select for both parallel and scan vectors per alias, indexed by pgid and alias
	AliasPatSelVector m_AliasToPatSel;
	AliasPatSelVector m_AliasToScanPatSel;
        AliasListVector m_AliasToPatDir;         // reference pat dir by alias
        AliasListVector m_AliasToScanPatDir;     // reference pat dir by alias
};



