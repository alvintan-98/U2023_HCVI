////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren (tel)
// Module:      EVO_AliasMap.cxx
// Created:     Friday February 02, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/02/07       Initial implementation, tel_PMOS_111603
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <tr_error_handler.h>
#include <EVO_AliasMap.hxx>
#include <EVP_IdLookup.hxx>



#if !defined(STAND_ALONE)

#include <sstream>
#include "EV_Attr.hxx"
#include "TestProg.hxx"
#include "WFDescription.hxx"
#include "PrimitiveArrays.hxx"
#include "FlatArray.hxx"
#include "array_typedefs.hxx"
#include "HSIO_MemoryManager.hxx"
#include "VirtualSegmentAllocator.hxx"

extern int ev_i_am_object_mgr;

#define ALLOCATE_ALIAS_MAP_ID(aliasMap) \
                (EV_CURTP->AllocateAliasMapID(aliasMap))

#else // defined(STAND_ALONE)


#define ALLOCATE_ALIAS_MAP_ID(aliasMap) \
                (SAC_TestProg::AllocateAliasMapID(aliasMap))

#endif // defined(STAND_ALONE)

//SPR 161365 -dshahnaz - Temporary added #ifdef PHASE_EV_COM construction, since this file compiled in different phases.Approved by seti(Ruben Gh) 
//When the issue with multiple compilations will be solved this check will be removed.
#ifdef PHASE_EV_COM
// DevelopmentTool (for SendChangedEvent)
#include "EventsAPI.h"
#endif

// CONSTANT DECLARATION ********************************************************

static const char* EVAM_EventTypeNames[] = {
  "Invalid Event",
  "__DriveDataLow",
  "__DriveDataHigh",
  "__CompareDataLow",
  "__CompareDataHigh",
  "__CompareDataMidBand",
  "__CompareDataValid",
  "__CompareMask",
  "__RepeatLastDataState",
  "__DSPSend",
  "__DSPCompare",
  "__RegSend",
  "__RegSendInvert",
  "__RegCompare",
  "__RegCompareInvert",
};


static const char* EVAM_EventDescriptions[] = {
  "Invalid Event",
  "Drive Data Low / Compare Mask",
  "Drive Data High / Compare Mask",
  "Drive Off / Compare Data Low",
  "Drive Off / Compare Data High",
  "Drive Off / Compare Data Midband",
  "Drive Off / Compare Data Valid",
  "Drive Off / Compare Mask",
  "Repeat Last Data State",
  "DSP Send",
  "DSP Compare",
  "Register Send",
  "Register Send Invert",
  "Register Compare",
  "Register Compare Invert",
};

std::vector<std::string> initAliasMapNames()
{
  std::vector<std::string> v;
  v.reserve(4);
  v.push_back("Data0");
  v.push_back("Data1");
  v.push_back("DriveOn");
  v.push_back("MidBand");
  v.push_back("Valid");

  return v;
};

std::vector<std::string> UNO_AliasMap::m_aliasMapNames = initAliasMapNames();

// CLASS DECLARATION ***********************************************************


//////////////////////////////////////////////////////////////////////////////////////
//
// NEW ALIAS MAP FOR UNISON DIGITAL
//
//////////////////////////////////////////////////////////////////////////////////////

static const int defaultNumData = 1;

static const char* UNAM_SourceNamesAscii[] =
{
    "",
    "Pat",
    "Apg",
    "RegSend",
    "RegSendI",
    "DspSend",
    "Prev"
};

static const char* UNAM_SourceNamesGui[] =
{
    "",
    "Pattern",
    "",
    "RegSend",
    "",
    "DspSend",
    "Previous"
};

static const char* UNAM_DirNames[] =
{
    "",
    "Input",
    "Output",
    "Mask",
    "Both"
};

static const char* UNAM_ScanDirNames[] =
{
    "",
    "Input",
    "Output"
};

static const char* UNAM_ParameterHelpInfo[] =
{
    // UNAM_PARAM_TYPE_UNDEF
    "",
    
    // UNAM_PARAM_TYPE_NUMDATA
    "This field is used to define the number of data bits (and thus its unique data combinations) for an alias group. \
This number will be zero (for dataless alias, i.e. a clock pin), one (for typical single data alias), \
two or more (for multiple data bit per cycle). Valid values for this field is 0 to 8.\
\n\
\n\
Note: Alias group states that they will share common attributes on a per WFTRef bases.",

    // UNAM_PARAM_TYPE_AVAILABLE
    "The field lists the comma separated digital instrument type for which the alias group definition is supported.\
\n\
i.e., D96 for DPIN96 digital.\
\n\
      FX  for FX1, FX2, FX-HS and FX-HV digital.\
\n\
      MP  for MPT digital.\
\n\
      GX  for Stinger digital.",

    // UNAM_PARAM_TYPE_ALIAS
    "This field lists an unique alias character per AliasMap.",

    // UNAM_PARAM_TYPE_SOURCE
    "This field lists the source of the data behind the alias. Valid values for source is Pattern (for most common usage), \
DSP Send, Register Send, Previous (dash).",

    // UNAM_PARAM_TYPE_REFERENCE
    "This field lists an optional alias to compress the waveform definition into. \
Thisis a form of inheritance or reuse to allow alternative data definitions to be simplified.\
\n\
\n\
Note: That the alias data and direction from this alias will be ignored \
and the information from the reference alias will be used.",

    // UNAM_PARAM_TYPE_DIRECTION
    "This field identifies the direction of the alias character. Valid direction setting is input, \
output, mask, or both input and output (single cycle IO).\
\n\
\n\
Note: This field becomes optional when the reference alias clause is used.",

    // UNAM_PARAM_TYPE_SCAN
    "This is an optional clause to explicitly identify the sub-group of alias characters \
that will be used on the Scan pins.\
\n\
\n\
Note: Failure to identify alias characters used in scan chain will result in pattern compilation error.",

    // UNAM_PARAM_TYPE_DATA
    "This field is used to define the data bit value for an alias.\
\n\
i.e., -1 for N/A (dataless),\
\n\
       0 for data low,\
\n\
   and 1 for data high.\
\n\
\n\
Note: This field becomes optional when the Reference Alias clause is used.\
      The Compare Float and Valid are encoded into this field starting at bit 8.\
\n\
\nCompare Low:  Data is 0 (0x00). The Data is used to convey multiple \
data bits with a mask of 0xFF which supports up to eight data bits.\
\n\
\nCompare High:  Data is 1 (0x01). The Data is used to convey multiple \
data bits with a mask of 0xFF which supports up to eight data bits. \
\n\
\nCompare Float (MidBand):  Data is 256 (0x100). The Data has two bits to convey \
Float/Valid and can be used to convey multiple data bits with a mask of 0xFFFF \
(0xFF00 to select Float/Valid versus Compare Low/High) which supports up to eight \
data bits.\
\n\
\nCompare Valid:  Data is 257 (0x101). The Data has two bits to convey \
Float/Valid and can be used to convey multiple data bits with a mask of 0xFFFF \
(0xFF00 to select Float/Valid versus Compare Low/High) which supports up to eight \
data bits."
};


static unsigned int UNAM_MaskNumDataBits[8+1] = { // the index is numdata
                      0x0000,
                      0x0101,
                      0x0303,
                      0x0707,
                      0x0F0F,
                      0x1F1F,
                      0x3F3F,
                      0x7F7F,
                      0xFFFF };


static const int error_buff_size = 256;
static const int error_buff_large_size = 1024;


//=============================================================================
// Constructors/Destructors
//=============================================================================

#if !defined(STAND_ALONE)      
//-----------------------------------------------------------------------------
// Default constuctor
//-----------------------------------------------------------------------------
UNO_AliasMap::UNO_AliasMap() :
                    BaseSymbol( EV_ALIAS_MAP ),
                    m_aliasMapID(ALLOCATE_ALIAS_MAP_ID(this)),
                    m_lastAlias(0),
                    m_aliasToAliasID(BASE_SHARED_SHMINFO, -1),
                    m_aliasIDToAlias(BASE_SHARED_SHMINFO, -1),
                    m_aliasIDToSource(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToDir(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToData(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToRefAlias(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToGroupIndex(BASE_SHARED_SHMINFO, -1),
                    m_numGroups(0),
                    m_aliasToGroupID(BASE_SHARED_SHMINFO, -1),
                    m_groupAliasNum(BASE_SHARED_SHMINFO, 0),
                    m_groupAliasesStr(BASE_SHMINFO),
                    m_groupNumData(BASE_SHARED_SHMINFO, defaultNumData),
                    m_groupAvailability(BASE_SHMINFO),
                    availabilityUpdated(false),
                    m_groupScanInputAliasesStr(BASE_SHMINFO),
                    m_groupScanOutputAliasesStr(BASE_SHMINFO)
{
}
#endif // !defined(STAND_ALONE)      

//-----------------------------------------------------------------------------
// Constuctor with AliasMap name
//-----------------------------------------------------------------------------
UNO_AliasMap::UNO_AliasMap( const char* name) :
                    BaseSymbol( name, EV_ALIAS_MAP ),
                    m_aliasMapID(ALLOCATE_ALIAS_MAP_ID(this)),
                    m_lastAlias(0),
                    m_aliasToAliasID(BASE_SHARED_SHMINFO, -1),
                    m_aliasIDToAlias(BASE_SHARED_SHMINFO, -1),
                    m_aliasIDToSource(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToDir(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToData(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToRefAlias(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToGroupIndex(BASE_SHARED_SHMINFO, -1),
                    m_numGroups(0),
                    m_aliasToGroupID(BASE_SHARED_SHMINFO, -1),
                    m_groupAliasNum(BASE_SHARED_SHMINFO, 0),
                    m_groupAliasesStr(BASE_SHMINFO),
                    m_groupNumData(BASE_SHARED_SHMINFO, defaultNumData),
                    m_groupAvailability(BASE_SHMINFO),
                    availabilityUpdated(false),
                    m_groupScanInputAliasesStr(BASE_SHMINFO),
                    m_groupScanOutputAliasesStr(BASE_SHMINFO)
{
}

//-----------------------------------------------------------------------------
// Copy constructor
//-----------------------------------------------------------------------------
UNO_AliasMap::UNO_AliasMap( const char* name, const UNO_AliasMap& source_aliasmap) :
                    BaseSymbol( name, EV_ALIAS_MAP ),
                    m_aliasMapID(ALLOCATE_ALIAS_MAP_ID(this)),
                    m_lastAlias(0),
                    m_aliasToAliasID(BASE_SHARED_SHMINFO, -1),
                    m_aliasIDToAlias(BASE_SHARED_SHMINFO, -1),
                    m_aliasIDToSource(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToDir(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToData(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToRefAlias(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToGroupIndex(BASE_SHARED_SHMINFO, -1),
                    m_numGroups(0),
                    m_aliasToGroupID(BASE_SHARED_SHMINFO, -1),
                    m_groupAliasNum(BASE_SHARED_SHMINFO, 0),
                    m_groupAliasesStr(BASE_SHMINFO),
                    m_groupNumData(BASE_SHARED_SHMINFO, defaultNumData),
                    m_groupAvailability(BASE_SHMINFO),
                    availabilityUpdated(false),
                    m_groupScanInputAliasesStr(BASE_SHMINFO),
                    m_groupScanOutputAliasesStr(BASE_SHMINFO)
{
    Clone( source_aliasmap );
}

UNO_AliasMap::UNO_AliasMap( const UNO_AliasMap& source_aliasmap) :
                    BaseSymbol( "", EV_ALIAS_MAP ),
                    m_aliasMapID(ALLOCATE_ALIAS_MAP_ID(this)),
                    m_lastAlias(0),
                    m_aliasToAliasID(BASE_SHARED_SHMINFO, -1),
                    m_aliasIDToAlias(BASE_SHARED_SHMINFO, -1),
                    m_aliasIDToSource(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToDir(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToData(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToRefAlias(BASE_SHARED_SHMINFO, 0),
                    m_aliasIDToGroupIndex(BASE_SHARED_SHMINFO, -1),
                    m_numGroups(0),
                    m_aliasToGroupID(BASE_SHARED_SHMINFO, -1),
                    m_groupAliasNum(BASE_SHARED_SHMINFO, 0),
                    m_groupAliasesStr(BASE_SHMINFO),
                    m_groupNumData(BASE_SHARED_SHMINFO, defaultNumData),
                    m_groupAvailability(BASE_SHMINFO),
                    availabilityUpdated(false),
                    m_groupScanInputAliasesStr(BASE_SHMINFO),
                    m_groupScanOutputAliasesStr(BASE_SHMINFO)
{
    Clone( source_aliasmap );
}

//-----------------------------------------------------------------------------
// Destructor
//-----------------------------------------------------------------------------
UNO_AliasMap::~UNO_AliasMap( void )
{
#if !defined(STAND_ALONE)
    EV_CURTP -> DeallocateAliasMapID(m_aliasMapID);
#else
    for (int group_index = 0; group_index < m_numGroups; group_index++) 
    {
        delete[] m_groupAliasesStr[group_index];
        delete[] m_groupAvailability[group_index];
        delete[] m_groupScanInputAliasesStr[group_index];
        delete[] m_groupScanOutputAliasesStr[group_index];
    }
#endif // !defined(STAND_ALONE)

}

bool UNO_AliasMap::
ClearActive(int group_index)
{
  return GetGroupNumData(group_index) == 1;
}

//--------------------------------------------------------------------------
// Returns the number Alias characters that can be defined/used
// in the alias map for the specifed type of alias.
//--------------------------------------------------------------------------
int UNO_AliasMap::
GetId(void) const
{
    return m_aliasMapID;
}

//=============================================================================
// Alias ID and group ID lookup. Group ID here is not same as group index used elsewhere
// These methods simply return the values by using a lookup table. The lookup table
// will be updated when changes are made to the Alias information.
//=============================================================================

//-----------------------------------------------------------------------------
// Convert alias char to alias ID
//-----------------------------------------------------------------------------
int UNO_AliasMap::AliasToAliasId(char alias_char) const
{
    if (alias_char < static_cast<char>(0))
        return -1;

    return m_aliasToAliasID[alias_char];
}

//-----------------------------------------------------------------------------
// Convert alias ID to alias char
//-----------------------------------------------------------------------------
char UNO_AliasMap::AliasIdToAlias(int alias_id) const
{
    if (alias_id < 0)
        return -1;

    return m_aliasIDToAlias[alias_id];
}

//-----------------------------------------------------------------------------
// Convert alias char to alias group ID (not same as alias group index)
//-----------------------------------------------------------------------------
int UNO_AliasMap::AliasToAliasGroupId(char alias_char) const
{
    if (alias_char < static_cast<char>(0))
        return -1;

    return m_aliasToGroupID[alias_char];
}



//-----------------------------------------------------------------------------
// Return an id based on the ScanGroup for the specified alias. The Id will be
// -1 if the alias is not in a ScanGroup. Return values for vaild ScanAliasIds
// are 0..3 (there are a maximum or 4 scan alias per direction).
//-----------------------------------------------------------------------------
int UNO_AliasMap::GetScanAliasId(char alias_char) const 
{
    int scanid = -1;
    int aliasid = m_aliasToAliasID[alias_char];
    if (aliasid < 0) return -1;

    int group_index = m_aliasIDToGroupIndex[aliasid];
    if (group_index < 0) return -1;
    
    const char* scan_inputs = GetGroupScanGroups(group_index, UNAM_SCAN_DIR_INPUT);
    if (scan_inputs != NULL) {
	int scan_inputs_len = strlen(scan_inputs);
	for (int index = 0; index < scan_inputs_len && scanid == -1; index++) {
	    if (scan_inputs[index] == alias_char)
		scanid = index;
	}
    }
    if (scanid == -1) {
	const char* scan_outputs = GetGroupScanGroups(group_index, UNAM_SCAN_DIR_OUTPUT);
	if (scan_outputs != NULL) {
	    int scan_outputs_len = strlen(scan_outputs);
	    for (int index = 0; index < scan_outputs_len && scanid == -1; index++) {
		if (scan_outputs[index] == alias_char)
		    scanid = index;
	    }
	}
    }
    
    return scanid;
}

//-------------------------------------------------------------------------------------------
// Returns the parnter alias that has the same direction as the specified alias but the data
// value that is specified.
//-------------------------------------------------------------------------------------------
int UNO_AliasMap::GetPartnerAliasId(int targetAliasId, int targetData) const
{
    const int DSP_DATA_BIT = 0x100;
    int partnerAliasId = -1;

    if(targetAliasId < 0)
        return -1;


    UNAM_DIR targetDir = static_cast<UNAM_DIR>(m_aliasIDToDir[targetAliasId]);
    int data = m_aliasIDToData[targetAliasId];

    if (data & DSP_DATA_BIT)
        targetData |= DSP_DATA_BIT; // Add DSP_DATA_BIT to target data when data of targetAlias contains the bit

    if ((data == targetData) || (targetDir == UNAM_DIR_MASK)) // Return targetAliasId if it matches the target direction is masked
        return targetAliasId;

    UNAM_SOURCE targetSource = static_cast<UNAM_SOURCE>(m_aliasIDToSource[targetAliasId]);

    int group_index = m_aliasIDToGroupIndex[targetAliasId];
    int num_alias = m_groupAliasNum[group_index];
    const char* alias_list = GetGroupAliases(group_index);

    for (int alias_row = 0; alias_row < num_alias; alias_row++)
    {
        char alias = alias_list[alias_row];

        if (alias >= 0)
        {
            int aliasId = m_aliasToAliasID[alias];

            if (aliasId >= 0)
            {
                if ((targetSource == static_cast<UNAM_SOURCE>(m_aliasIDToSource[aliasId])) &&
                    (targetDir == static_cast<UNAM_DIR>(m_aliasIDToDir[aliasId])) &&
                    (targetData == m_aliasIDToData[aliasId]))
                {
                    partnerAliasId = aliasId; // Parner alias map must match targets for direction, data, and source.
                    break;
                }
            }
        }
    }

    return partnerAliasId;
}

//****************************************************************************
// returns the num_data bits for the specified alias
//****************************************************************************
int UNO_AliasMap::GetNumDataBits(char alias) const
{
    if(alias < 0)
        return -1;

    int aliasId = m_aliasToAliasID[alias];

    if (aliasId < 0)
        return -1;

    int group_index = m_aliasIDToGroupIndex[aliasId];
    int numDataBits = GetGroupNumData(group_index);
    return numDataBits;
}

//=============================================================================
// Group access. Group index here is not same as group ID
//=============================================================================

//-----------------------------------------------------------------------------
// Returns number of groups
//-----------------------------------------------------------------------------
int UNO_AliasMap::GetNumberOfGroups() const
{
    return m_numGroups;
}

//-----------------------------------------------------------------------------
// Get num data by group index
//-----------------------------------------------------------------------------
int UNO_AliasMap::GetGroupNumData(int group_index) const
{
    int return_value = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
	return_value = m_groupNumData[group_index];
    }
    return return_value;
}

//-----------------------------------------------------------------------------
// Get instrument availability string
//-----------------------------------------------------------------------------
const char* UNO_AliasMap::GetGroupAvailability(int group_index)
{
    const char *return_value = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        if (!availabilityUpdated) 
        {
            // We need to update all groups, because have one flag for all groups.
            // Setting flags per group will slow down main functionality,
            // because many methods don't need and don't have group index now. 
            // They work fast with alias chars directly.
            for (int ii = 0; ii < m_numGroups; ii++) 
            {
                UpdateAliasGroupAvailablity(ii);
            }
        }
        return_value = GetChrptr1dArray( m_groupAvailability, group_index);
    }
    return return_value;
}

//-----------------------------------------------------------------------------
// Get group scan group aliases by group index and direction
//-----------------------------------------------------------------------------
const char* UNO_AliasMap::GetGroupScanGroups(int group_index, UNAM_SCAN_DIR direction) const
{
    const char *return_value = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        if( direction == UNAM_SCAN_DIR_INPUT )
        {
            return_value = GetChrptr1dArray( m_groupScanInputAliasesStr, group_index);
        }
        else if( direction == UNAM_SCAN_DIR_OUTPUT )
        {
            return_value = GetChrptr1dArray( m_groupScanOutputAliasesStr, group_index);
        }
    }
    return return_value;
}


//=============================================================================
// Row based access
//=============================================================================

//-----------------------------------------------------------------------------
// Returns number of aliases in the specified group.
//-----------------------------------------------------------------------------
int UNO_AliasMap::GetNumAliases(int group_index) const
{
    int return_value = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        return_value = m_groupAliasNum[group_index];
    }
    return return_value;
}

//-----------------------------------------------------------------------------
// Get group aliases by group index
//-----------------------------------------------------------------------------
const char* UNO_AliasMap::GetGroupAliases(int group_index) const
{
    const char *return_value = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        return_value = GetChrptr1dArray( m_groupAliasesStr, group_index);
    }
    return return_value;
}

//-----------------------------------------------------------------------------
// Get group aliases by group Id
//-----------------------------------------------------------------------------
const char*  UNO_AliasMap::GetAliasesByGroupId(int group_id) const
{
    //bool found = false;
    const char* group_aliases = NULL;
    for (int group = 0; group < m_numGroups; group++) {
	const char* grp_aliases = GetGroupAliases(group);
	if (grp_aliases != NULL) {
	    int grpid = AliasToAliasGroupId(grp_aliases[0]);
	    if (grpid == group_id) {
		//found = true;
		group_aliases = grp_aliases;
	    }
	}
    }
    return group_aliases;
}


//-----------------------------------------------------------------------------
// Get aliases by group index and alias row.
// Returns char(0), if parameters are out of index.
//-----------------------------------------------------------------------------
char UNO_AliasMap::GetAlias(int group_index, int alias_row) const
{
    char alias = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        int num_alias = m_groupAliasNum[group_index];
        if((alias_row >= 0) && (alias_row < num_alias)) 
        {
            const char* alias_list = GetChrptr1dArray( m_groupAliasesStr, group_index);
            alias = alias_list[alias_row];
        }
    }

    return alias;
}

//-----------------------------------------------------------------------------
// Returns Alias information for the specified group, and alias based on
// the index of the group and alias.  The returned value is the alias,
// other information is returned through refrerence parameters. If the alias
// row does not use RefAlias, the refalias will be returned as char(0). If
// row is a RefAlias, the source, dir and data of the referenced alias
// will be returend.
//-----------------------------------------------------------------------------
char UNO_AliasMap::GetAliasData(int group_index, int alias_row, UNAM_SOURCE& source, UNAM_DIR& dir, int& data, char& refalias) const
{
    char alias = GetAlias(group_index, alias_row);
    if(alias != 0) 
    {
        GetAliasData(alias, source, dir, data, refalias);
    }

    return alias;
}

//-----------------------------------------------------------------------------
// Returns Alias information for the specified alias. The information for this
// alias is returned through refrerence parameters. If the alias
// is not a RefAlias, the refalias will be returned as char(0). If
// alias is a RefAlias, the source, dir and data of the referenced alias
// will be returend.  The return value will be false if the alias is not
// in the AliasMap.
//-----------------------------------------------------------------------------
bool UNO_AliasMap::GetAliasData(char alias, UNAM_SOURCE& source, UNAM_DIR& dir, int& data, char& refalias) const
{
    if(alias < 0) return false;

    int aliasID = m_aliasToAliasID[alias];

    if(aliasID < 0) return false;

    source = (UNAM_SOURCE)m_aliasIDToSource[aliasID];
    dir = (UNAM_DIR)m_aliasIDToDir[aliasID];
    data = m_aliasIDToData[aliasID];
    refalias = m_aliasIDToRefAlias[aliasID];


    return true;
}


//=============================================================================
// Alias access
//=============================================================================

//-----------------------------------------------------------------------------
// Get alias defined data by alias char or group and alias row
// If the alias is a reference alias, the Data for the referenced alias is returned.
// If the alias is not in the alias map, the data will be -1;
//-----------------------------------------------------------------------------
int UNO_AliasMap::GetAliasData(char alias_char) const
{
    if(alias_char < 0) return -1;

    alias_char = ResolveReferenceAlias(alias_char);

    int aliasID = m_aliasToAliasID[alias_char];

    if(aliasID < 0) return -1;

    return m_aliasIDToData[aliasID];
}

int UNO_AliasMap::GetAliasData(int group_index, int alias_row) const
{
    int return_value = -1;
    char alias = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        int num_alias = m_groupAliasNum[group_index];
        if((alias_row >= 0) && (alias_row < num_alias)) 
        {
            const char* alias_list = GetChrptr1dArray( m_groupAliasesStr, group_index);
            alias = alias_list[alias_row];

            return_value = GetAliasData(alias);
        }
    }

    return return_value;
}

//-----------------------------------------------------------------------------
// Get alias defined direction by alias char or group and alias row
// If the alias is a reference alias, the direction for the referenced alias is returned.
// If the alias is not in the alias map, the direction will be UNAM_DIR_UNDEF.
//-----------------------------------------------------------------------------
UNAM_DIR UNO_AliasMap::GetAliasDirection(char alias_char) const
{
    if(alias_char < 0) return UNAM_DIR_UNDEF;

    alias_char = ResolveReferenceAlias(alias_char);

    int aliasID = m_aliasToAliasID[alias_char];

    if(aliasID < 0) return UNAM_DIR_UNDEF;

    return (UNAM_DIR)m_aliasIDToDir[aliasID];
}

UNAM_DIR UNO_AliasMap::GetAliasDirection(int group_index, int alias_row) const
{
    UNAM_DIR return_value = UNAM_DIR_UNDEF;
    char alias = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        int num_alias = m_groupAliasNum[group_index];
        if((alias_row >= 0) && (alias_row < num_alias)) 
        {
            const char* alias_list = GetChrptr1dArray( m_groupAliasesStr, group_index);
            alias = alias_list[alias_row];

            return_value = GetAliasDirection(alias);
        }
    }

    return return_value;
}
//-----------------------------------------------------------------------------
// Get alias defined source by alias char or group and alias row
// If the alias is not in the alias map, the direction will be UNAM_SOURCE_UNDEF.
//-----------------------------------------------------------------------------
UNAM_SOURCE UNO_AliasMap::GetAliasSource(char alias_char) const
{
    if(alias_char < 0) return UNAM_SOURCE_UNDEF;

    int aliasID = m_aliasToAliasID[alias_char];

    if(aliasID < 0) return UNAM_SOURCE_UNDEF;

    return (UNAM_SOURCE)m_aliasIDToSource[aliasID];
}

UNAM_SOURCE UNO_AliasMap::GetAliasSource(int group_index, int alias_row) const
{
    UNAM_SOURCE return_value = UNAM_SOURCE_UNDEF;
    char alias = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        int num_alias = m_groupAliasNum[group_index];
        if((alias_row >= 0) && (alias_row < num_alias)) 
        {
            const char* alias_list = GetChrptr1dArray( m_groupAliasesStr, group_index);
            alias = alias_list[alias_row];

            return_value = GetAliasSource(alias);
        }
    }

    return return_value;
}

//-----------------------------------------------------------------------------
// Get alias defined reference alias by alias char or group and alias row
// If the alias is not a reference alias, the return value is char(0)
//-----------------------------------------------------------------------------
char UNO_AliasMap::GetReferenceAlias(char alias_char) const
{
    if(alias_char < 0) return char(0);

    int aliasID = m_aliasToAliasID[alias_char];

    if(aliasID < 0) return char(0);

    return m_aliasIDToRefAlias[aliasID];
}

char UNO_AliasMap::GetReferenceAlias(int group_index, int alias_row) const
{
    char return_value = 0;
    char alias = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        int num_alias = m_groupAliasNum[group_index];
        if((alias_row >= 0) && (alias_row < num_alias)) 
        {
            const char* alias_list = GetChrptr1dArray( m_groupAliasesStr, group_index);
            alias = alias_list[alias_row];

            return_value = GetReferenceAlias(alias);
        }
    }

    return return_value;
}

//-----------------------------------------------------------------------------
// Get alias defined scan direction by alias char or group and alias row (slower than GetGroupScanGroups())
// If the alias is not in the alias map or not scan alias, the direction will be UNAM_SCAN_DIR_UNDEF.
//-----------------------------------------------------------------------------
UNAM_SCAN_DIR UNO_AliasMap::GetAliasScanDirection(char alias_char) const
{
    if(alias_char < 0) return UNAM_SCAN_DIR_UNDEF;

    int aliasID = m_aliasToAliasID[alias_char];

    if(aliasID < 0) return UNAM_SCAN_DIR_UNDEF;

    UNAM_SCAN_DIR return_value = UNAM_SCAN_DIR_UNDEF;
    for (int group_index = 0; group_index < m_numGroups; group_index++) 
    {
        int pos = FindInChrptr1dArray(m_groupScanInputAliasesStr, group_index, alias_char);
        if(pos != -1)
        {
            return_value = UNAM_SCAN_DIR_INPUT;
            break;
        }

        pos = FindInChrptr1dArray(m_groupScanOutputAliasesStr, group_index, alias_char);
        if(pos != -1)
        {
            return_value = UNAM_SCAN_DIR_OUTPUT;
            break;
        }
    }

    return return_value;
}

UNAM_SCAN_DIR UNO_AliasMap::GetAliasScanDirection(int group_index, int alias_row) const
{
    UNAM_SCAN_DIR return_value = UNAM_SCAN_DIR_UNDEF;
    char alias = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        int num_alias = m_groupAliasNum[group_index];
        if((alias_row >= 0) && (alias_row < num_alias)) 
        {
            const char* alias_list = GetChrptr1dArray( m_groupAliasesStr, group_index);
            alias = alias_list[alias_row];

            return_value = GetAliasScanDirection(alias);
        }
    }

    return return_value;
}





//=============================================================================
// Group adding. Group index here is not same as group ID
//=============================================================================

//-----------------------------------------------------------------------------
// Add a group to the alias map and return the group index of the new group.
// Will insert to specified not negative position.
//-----------------------------------------------------------------------------
#if !defined(STAND_ALONE)      
int UNO_AliasMap::AddGroup(int insert_index)
{
    availabilityUpdated = false;
                    
    if((insert_index >= 0) && (insert_index <= m_numGroups)) 
    {
        m_groupAliasNum.Skootch(insert_index);
        m_groupAliasesStr.Skootch(insert_index);
        m_groupNumData.Skootch(insert_index);
        m_groupAvailability.Skootch(insert_index);
        m_groupScanInputAliasesStr.Skootch(insert_index);
        m_groupScanOutputAliasesStr.Skootch(insert_index);
    }
    else
    {
        insert_index = m_numGroups;
    }

    m_numGroups++;

#if !defined(STAND_ALONE)      
    ChangeNotify();
#endif // !defined(STAND_ALONE)      
    
//SPR 161365
#ifdef PHASE_EV_COM
    LTXC::UBI::Events::SendChangedEvent(this);
#endif

    return insert_index;
}

#else

int UNO_AliasMap::AddGroup()
{
    availabilityUpdated = false;
                    
    m_numGroups++;

#if !defined(STAND_ALONE)      
    ChangeNotify();
#endif // !defined(STAND_ALONE)      
    
//SPR 161365
#ifdef PHASE_EV_COM
    LTXC::UBI::Events::SendChangedEvent(this);
#endif

    return m_numGroups - 1;
}
#endif // !defined(STAND_ALONE)      


//-----------------------------------------------------------------------------
// Add Alias information to define one row of the group. Returns false
// if group_index is not valid, or alias already exists.
// Will insert to specified not negative position.
//-----------------------------------------------------------------------------
bool UNO_AliasMap::AddAlias(int group_index, char alias, int data, UNAM_DIR direction, UNAM_SOURCE source, int insert_index)
{
    availabilityUpdated = false;
                    
    if(alias < 0)
    {
        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': Cannot add invalid Alias '%c' to Group '%d'.", EV_NS(GetName()),  alias, group_index);
        tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
        return false;
    }

    if((group_index >= 0) && (group_index < m_numGroups))
    {
        int aliasID = m_aliasToAliasID[alias];
        if(aliasID == -1)
        {
            aliasID = m_lastAlias;
            m_aliasToAliasID[alias] = aliasID;
            m_groupAliasNum[group_index]++;
            m_lastAlias++;

            const char* alias_list = GetChrptr1dArray( m_groupAliasesStr, group_index );
            std::string new_alias_list;
            if(alias_list)
            {
                new_alias_list = alias_list;    
            }
            
            if((insert_index >= 0) && (insert_index < new_alias_list.size())) 
            {
               new_alias_list.insert(insert_index, 1, alias); 
            }
            else
            {
                new_alias_list += alias;
            }

            SetChrptr1dArray( m_groupAliasesStr, group_index, new_alias_list.c_str() );
            UpdateAliasToGroupID( new_alias_list.c_str() );
        }
        else
        {
	    char buff[error_buff_size];

            if(alias == UNAM_EMPTY_ALIAS)
	        snprintf (buff, error_buff_size, "Alias Map '%s': Cannot add duplicate empty Alias to Group '%d'.", EV_NS(GetName()),  group_index);
            else
	        snprintf (buff, error_buff_size, "Alias Map '%s': Cannot add duplicate Alias '%c' to Group '%d'.", EV_NS(GetName()),  alias, group_index);

	    tr_error_handler(EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
	    return false;
        }

        m_aliasIDToAlias[aliasID] = alias;
        m_aliasIDToSource[aliasID] = source;
        m_aliasIDToDir[aliasID] = direction;
        m_aliasIDToData[aliasID] = data;
        m_aliasIDToRefAlias[aliasID] = 0;
	m_aliasIDToGroupIndex[aliasID] = group_index;

        SetAliasScanDirection(alias, UNAM_SCAN_DIR_UNDEF);

#if !defined(STAND_ALONE)      
        ChangeNotify();
#endif // !defined(STAND_ALONE)      

//SPR 161365
#ifdef PHASE_EV_COM
    LTXC::UBI::Events::SendChangedEvent(this);
#endif

    }
    
    return true;
}

//-----------------------------------------------------------------------------
// Add Alias information for a Reference Alias row. Returns false
// if group_index is not valid, or alias already exists.
// Will insert to specified not negative position.
//-----------------------------------------------------------------------------
bool UNO_AliasMap::AddRefAliasData(int group_index, char alias, char refalias, UNAM_SOURCE source, int insert_index)
{
    availabilityUpdated = false;
                    
    if(alias < 0)
    { 
        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': Cannot add invalid alias '%c' to reference Alias '%c' in group '%d'.", EV_NS(GetName()), alias, refalias, group_index);
        tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);		  
        return false;
    }

    if((group_index >= 0) && (group_index < m_numGroups))
    {
        int aliasID = m_aliasToAliasID[alias];

        if(aliasID < 0)
        {
            aliasID = m_lastAlias;
            m_aliasToAliasID[alias] = aliasID;
            m_groupAliasNum[group_index]++;
            m_lastAlias++;

            const char* alias_list = GetChrptr1dArray( m_groupAliasesStr, group_index );
            std::string new_alias_list;
            if(alias_list)
            {
                new_alias_list = alias_list;    
            }
            
            if((insert_index >= 0) && (insert_index < new_alias_list.size())) 
            {
               new_alias_list.insert(insert_index, 1, alias); 
            }
            else
            {
                new_alias_list += alias;
            }

            SetChrptr1dArray( m_groupAliasesStr, group_index, new_alias_list.c_str() );
            UpdateAliasToGroupID( new_alias_list.c_str() );
        }
	else
	{
	    char buff[error_buff_size];
	    snprintf (buff, error_buff_size, "Alias Map '%s': Cannot add duplicate Alias '%c' to reference Alias '%c' in group '%d'.", EV_NS(GetName()), alias, refalias, group_index);
	    tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);			  
	    return false;
	}

        m_aliasIDToAlias[aliasID] = alias;
        m_aliasIDToSource[aliasID] = source;
        m_aliasIDToDir[aliasID] = 0;
        m_aliasIDToData[aliasID] = 0;
        m_aliasIDToRefAlias[aliasID] = refalias;
	m_aliasIDToGroupIndex[aliasID] = group_index;

#if !defined(STAND_ALONE)      
        ChangeNotify();
#endif // !defined(STAND_ALONE)      
    }
    else 
    {
	return false;
    }
    
    return true;
}


//-----------------------------------------------------------------------------
// Set num data by group index
// if group_index is not valid, or num_data is invalid
//-----------------------------------------------------------------------------
bool UNO_AliasMap::SetGroupNumData(int group_index, int num_data)
{
    availabilityUpdated = false;
                    
    bool return_value = false;
    if((group_index >= 0) && (group_index < m_numGroups))
    {
        m_groupNumData[group_index] = num_data;
        return_value = true;
        
        const char* alias_list = GetGroupAliases( group_index );
        for (int j = 0; j < m_groupAliasNum[group_index]; j++)
        {
            int aliasID = m_aliasToAliasID[alias_list[j]];
            MaskNumDataBits(num_data, m_aliasIDToData[aliasID]); 
        }

#if !defined(STAND_ALONE)      
        ChangeNotify();
#endif // !defined(STAND_ALONE)      
    }
    
//SPR 161365
#ifdef PHASE_EV_COM
    LTXC::UBI::Events::SendChangedEvent(this);
#endif

    return return_value;
}

bool UNO_AliasMap::SetGroupNumData(int group_index, const char* num_data_str)
{
    availabilityUpdated = false;
                    
    bool return_value = false;
    if(num_data_str!=0 && num_data_str[0]>='0' && num_data_str[0]<='8' && num_data_str[1]==0) // if str is single char in '0'-'8' range
    {
        int num_data = atoi(num_data_str);

        return_value = SetGroupNumData(group_index, num_data);
    }
    else if(num_data_str==0 || num_data_str[0]==0) // if str is empty
    {
        return_value = SetGroupNumData( group_index, defaultNumData );
    }
    else
    {
        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': '%s' is not a valid Num Data value in Group '%d'. Valid values are '0' to '8'.", EV_NS(GetName()), num_data_str, group_index);
	tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
        return_value = false;
    }

    return return_value;
}

//-----------------------------------------------------------------------------
// Set instrument availability mask by group index.
//-----------------------------------------------------------------------------
bool UNO_AliasMap::SetGroupAvailability(int group_index, const char* digital_type_names)
{
    availabilityUpdated = true;
                    
    bool return_value = false;
    if((group_index >= 0) && (group_index < m_numGroups))
    {
        SetChrptr1dArray( m_groupAvailability, group_index, digital_type_names);
        return_value = true;
    }

#if !defined(STAND_ALONE)      
    ChangeNotify();
#endif // !defined(STAND_ALONE)      

    return return_value;
}

//-----------------------------------------------------------------------------
// Set group scan group aliases by group index and direction
//-----------------------------------------------------------------------------
bool UNO_AliasMap::SetGroupScanGroup(int group_index, UNAM_SCAN_DIR direction, const char* scan_aliases)
{
    availabilityUpdated = false;

    bool return_value = false;
    if((group_index >= 0) && (group_index < m_numGroups))
    {
        if( direction == UNAM_SCAN_DIR_INPUT )
        {
            SetChrptr1dArray( m_groupScanInputAliasesStr, group_index, scan_aliases);
        }
        else if( direction == UNAM_SCAN_DIR_OUTPUT )
        {
            SetChrptr1dArray( m_groupScanOutputAliasesStr, group_index, scan_aliases);
        }
        return_value = true;
    }

#if !defined(STAND_ALONE)      
    ChangeNotify();
#endif // !defined(STAND_ALONE)      

    return return_value;
}


bool UNO_AliasMap::SetGroupScanGroup(int group_index, const char* direction, const char* scan_aliases)
{
    availabilityUpdated = false;

    UNAM_SCAN_DIR scanDirType = GetScanDirType(direction);

    if(scanDirType == UNAM_SCAN_DIR_LAST)
    {
	   char buff[error_buff_size];
	   snprintf (buff, error_buff_size, "Alias Map '%s': '%s' is not a valid Scan Direction value for Scan Aliases '%s' in group '%d'.", EV_NS(GetName()), EV_NS(direction), EV_NS(scan_aliases), group_index);
 	   tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
	   return false;
    }

    return SetGroupScanGroup(group_index, scanDirType, scan_aliases);
}

//=============================================================================
// Alias adding. Group index here is not same as group ID
//=============================================================================

#if !defined(STAND_ALONE)      
//-----------------------------------------------------------------------------
// Set Alias char. Returns false
// if group_index is not valid, or alias already exists.
// Will not alias change other parameters.
//-----------------------------------------------------------------------------
bool UNO_AliasMap::SetAlias(int group_index, int alias_row, char alias_char)
{
    availabilityUpdated = false;

    if((alias_char < 0) || 
       !(isalnum(alias_char) || alias_char=='-' || alias_char=='.'
	 || alias_char=='%' || alias_char==';' || alias_char==':' || alias_char=='=' || alias_char=='+'
	 || alias_char=='<' || alias_char=='>' || alias_char=='(' || alias_char==')' ))
    {

        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': Cannot add invalid Alias '%c' to Group '%d'. Valid characters are an alphanumeric, '-', '.', '%%', ';', ':', '=', '+', '<', '>', '(', or ')'.", EV_NS(GetName()), alias_char, group_index); //SPR 161389
	tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
        return false;
    }

    int aliasID = m_aliasToAliasID[alias_char];

    if(aliasID >= 0) // char alias exists!
    {
        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': Cannot add duplicate Alias '%c' in Group '%d'.", EV_NS(GetName()), alias_char, group_index);
 	tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
        return false;
    }

    bool return_value = false;

    UNAM_SOURCE source(UNAM_SOURCE_UNDEF);
    UNAM_DIR dir(UNAM_DIR_UNDEF);
    int data(0);
    char refalias(0);

    char old_alias = GetAliasData(group_index, alias_row, source, dir, data, refalias);    
    UNAM_SCAN_DIR scanDir = GetAliasScanDirection(old_alias);

    if(old_alias != 0)
    {
        int insert_index = FindInChrptr1dArray(m_groupAliasesStr, group_index, old_alias);

        return_value = RemoveAliasRow(group_index, alias_row);

        if(return_value)
        {
            if(refalias == 0)
            {
                return_value = AddAlias(group_index, alias_char, data, dir, source, insert_index);
                SetAliasScanDirection(alias_char, scanDir);
            }
            else
            {
                return_value = AddRefAliasData(group_index, alias_char, refalias, source, insert_index);
            }
        }
    }

//SPR 161365
#ifdef PHASE_EV_COM
    LTXC::UBI::Events::SendChangedEvent(this);
#endif

    return return_value;
}
#endif // !defined(STAND_ALONE)      

//-----------------------------------------------------------------------------
// Set alias defined data by alias char or group and alias row
// Returns false if the alias is not in the AliasMap or the data is invalid
//-----------------------------------------------------------------------------
bool UNO_AliasMap::SetAliasData(char alias_char, int data)
{
    availabilityUpdated = false;

    if (alias_char < 0)
    {
        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': Cannot set Data value '%d' for invalid Alias '%c'.", EV_NS(GetName()), data, alias_char);
	tr_error_handler(EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
        return false;
    }

    int aliasID = m_aliasToAliasID[alias_char];

    if(aliasID < 0)
    {
        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': Cannot set Data value '%d' for non-existent Alias '%c'.", EV_NS(GetName()), data, alias_char);
 	tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
        return false;
    }

    m_aliasIDToData[aliasID] = data;

#if !defined(STAND_ALONE)      
    ChangeNotify();
#endif // !defined(STAND_ALONE)      
    
//SPR 161365
#ifdef PHASE_EV_COM
    LTXC::UBI::Events::SendChangedEvent(this);
#endif

    return true;
}

bool UNO_AliasMap::SetAliasData(int group_index, int alias_row, int data)
{
    availabilityUpdated = false;

    bool return_value = false;
    char alias = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        int num_alias = m_groupAliasNum[group_index];
        if((alias_row >= 0) && (alias_row < num_alias)) 
        {
            const char* alias_list = GetChrptr1dArray( m_groupAliasesStr, group_index);
            alias = alias_list[alias_row];

            return_value = SetAliasData(alias, data);
        }
    }

    return return_value;
}

// Set alias defined direction by alias char or group and alias row
// Returns false if the alias is not in the AliasMap.
//-----------------------------------------------------------------------------
bool UNO_AliasMap::SetAliasDirection(char alias_char, UNAM_DIR direction)
{
    availabilityUpdated = false;

    if(alias_char < 0)
    {
        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': Cannot set Direction value '%s' for invalid Alias '%c'.", EV_NS(GetName()),  EV_NS(GetDirString(direction)), alias_char);
	tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
        return false;
    }

    int aliasID = m_aliasToAliasID[alias_char];

    if (aliasID < 0)
    { 
        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': Cannot set Direction value '%s' for non-existent Alias '%c'.", EV_NS(GetName()),  EV_NS(GetDirString(direction)), alias_char);
	tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
        return false;
    }

    m_aliasIDToDir[aliasID] = direction;

#if !defined(STAND_ALONE)      
    ChangeNotify();
#endif // !defined(STAND_ALONE)      
    
//SPR 161365
#ifdef PHASE_EV_COM
    LTXC::UBI::Events::SendChangedEvent(this);
#endif

    return true;
}

bool UNO_AliasMap::SetAliasDirection(char alias_char, const char* direction)
{
    availabilityUpdated = false;

    UNAM_DIR dirType = GetDirType(direction);

    if(dirType == UNAM_DIR_LAST)
    {
            int group_index = -1;

            if (alias_char >= 0)
	    {
	        alias_char = ResolveReferenceAlias(alias_char);
		int aliasID = m_aliasToAliasID[alias_char];

		if (aliasID >= 0)
		    group_index =  m_aliasIDToGroupIndex[aliasID];
	    }

	    char buff[error_buff_size];
	    snprintf (buff, error_buff_size, "Alias Map '%s': %s is not a valid Direction value for Alias '%c' in group '%d'.", EV_NS(GetName()),  EV_NS(direction), alias_char, group_index);
	    tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
	    return false;
    }

    return SetAliasDirection(alias_char, dirType);
}

//-----------------------------------------------------------------------------
// Set alias defined source by alias char or group and alias row
// Returns false if the alias is not in the AliasMap.
// Char interface is different for GUI.
//-----------------------------------------------------------------------------
bool UNO_AliasMap::SetAliasSource(char alias_char, UNAM_SOURCE source)
{
    availabilityUpdated = false;

    if(alias_char < 0)
    {
        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': Cannot set Source value '%s' for invalid Alias '%c'.", EV_NS(GetName()),  EV_NS(GetSourceString(source)), alias_char);
	tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
	return false;
    }

    int aliasID = m_aliasToAliasID[alias_char];

    if(aliasID < 0)
    {
        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': Cannot set Source value '%s' for non-existent Alias '%c'.", EV_NS(GetName()),  EV_NS(GetSourceString(source)), alias_char);
	tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
	return false;
    }

    m_aliasIDToSource[aliasID] = source;

#if !defined(STAND_ALONE)      
    ChangeNotify();
#endif // !defined(STAND_ALONE)      
    
//SPR 161365
#ifdef PHASE_EV_COM
    LTXC::UBI::Events::SendChangedEvent(this);
#endif

    return true;
}

bool UNO_AliasMap::SetAliasSource(char alias_char, const char* source, bool guiMode)
{
    availabilityUpdated = false;

    UNAM_SOURCE sourceType = GetSourceType(source, guiMode);



    if(sourceType == UNAM_SOURCE_LAST)
    {
            int group_index = -1;

            if (alias_char >= 0)
	    {
	        alias_char = ResolveReferenceAlias(alias_char);
		int aliasID = m_aliasToAliasID[alias_char];

		if (aliasID >= 0)
		    group_index =  m_aliasIDToGroupIndex[aliasID];
	    }

	    char buff[error_buff_size];
	    snprintf (buff, error_buff_size, "Alias Map '%s': %s is not a valid Source value for Alias '%c' in Group '%d'.", EV_NS(GetName()), EV_NS(source), alias_char, group_index);
	    tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
	    return false;
    }

    return SetAliasSource(alias_char, sourceType);
}

//-----------------------------------------------------------------------------
// Set alias defined reference alias by alias char or group and alias row
// Returns false if the ref_alias is not in the AliasMap or the alias_char is
// already defined in the AliasMap
//-----------------------------------------------------------------------------
bool UNO_AliasMap::SetReferenceAlias(char alias_char, char ref_alias)
{
    availabilityUpdated = false;

    if(alias_char < 0)
    {
        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': Cannot set reference from invalid Alias '%c' to Alias '%c'.", EV_NS(GetName()),  alias_char, ref_alias);
	tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
	return false;
    }

    int aliasID = m_aliasToAliasID[alias_char];

    if(aliasID < 0)
    {
        char buff[error_buff_size];
	snprintf (buff, error_buff_size, "Alias Map '%s': Cannot set reference from non existent Alias '%c' to Alias '%c'.", EV_NS(GetName()),  alias_char, ref_alias);
	tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
	return false;
    }

    m_aliasIDToRefAlias[aliasID] = ref_alias;

#if !defined(STAND_ALONE)      
    ChangeNotify();
#endif // !defined(STAND_ALONE)      
    
//SPR 161365
#ifdef PHASE_EV_COM
    LTXC::UBI::Events::SendChangedEvent(this);
#endif

    return true;
}

bool UNO_AliasMap::SetReferenceAlias(int group_index, int alias_row, char ref_alias)
{
    availabilityUpdated = false;

    bool return_value = false;
    char alias = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        int num_alias = m_groupAliasNum[group_index];
        if((alias_row >= 0) && (alias_row < num_alias)) 
        {
            const char* alias_list = GetChrptr1dArray( m_groupAliasesStr, group_index);

            if(alias_list)
            {
                std::string aliasesStr(alias_list);
                alias = alias_list[alias_row];

                if(ref_alias == alias) // self reference
                {
		    char buff[error_buff_size];
		    snprintf (buff, error_buff_size, "Alias Map '%s': Cannot self reference Alias '%c' in Group '%d'.", EV_NS(GetName()),  ref_alias, group_index);
		    tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
		    return false;
                }
                else if(aliasesStr.find(ref_alias) == std::string::npos && ref_alias!=0)// referenced alias does not exists
                {
		    char buff[error_buff_size];
		    snprintf (buff, error_buff_size, "Alias Map '%s': Cannot set reference to non-existent Alias '%c' in Group '%d'.", EV_NS(GetName()),  ref_alias, group_index);
		    tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
                }
                else if(GetReferenceAlias(ref_alias) != 0)
                {
		    char buff[error_buff_size];
		    snprintf (buff, error_buff_size, "Alias Map '%s': Cannot recersively set reference to Alias '%c' that referneces another alias in Group '%d'.", EV_NS(GetName()),  ref_alias, group_index);
		    tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
		    return false;
                }
                else
                {
                    return_value = SetReferenceAlias(alias, ref_alias);
                }
            }
        }
    }

    return return_value;
}        

//-----------------------------------------------------------------------------
// Set alias defined scan direction by alias char or group and alias row (slower than SetGroupScanGroup())
// Returns false if the alias is not in the AliasMap.
//-----------------------------------------------------------------------------
bool UNO_AliasMap::SetAliasScanDirection(char alias_char, UNAM_SCAN_DIR direction)
{
    availabilityUpdated = false;

    if(alias_char < 0)
    {
        char buff[error_buff_size];
        snprintf (buff, error_buff_size, "Alias Map '%s': Cannot set Scan Direction value '%s' for invalid Alias '%c'.", EV_NS(GetName()), EV_NS(GetScanDirString(direction)), alias_char);
	tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
        return false;
    }

    int aliasID = m_aliasToAliasID[alias_char];

    if(aliasID < 0)
    {
        char buff[error_buff_size];
        snprintf (buff, error_buff_size, "Alias Map '%s': Cannot set Scan Direction value '%s' for non-existent Alias '%c'.", EV_NS(GetName()), EV_NS(GetScanDirString(direction)), alias_char);
	tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
	return false;
    }

    bool return_value = false;
    for (int group_index = 0; group_index < m_numGroups; group_index++) 
    {
        int pos = FindInChrptr1dArray(m_groupAliasesStr , group_index, alias_char);
        if(pos != -1)
        {
            CleanInChrptr1dArray(m_groupScanOutputAliasesStr, group_index, alias_char);
            CleanInChrptr1dArray(m_groupScanInputAliasesStr, group_index, alias_char);

            if( direction == UNAM_SCAN_DIR_INPUT )
            {
                AddInChrptr1dArray(m_groupScanInputAliasesStr, group_index, alias_char);
            }
            else if( direction == UNAM_SCAN_DIR_OUTPUT )
            {
                AddInChrptr1dArray(m_groupScanOutputAliasesStr, group_index, alias_char);
            }

            return_value = true;
            break;
        }
    }

#if !defined(STAND_ALONE)      
    ChangeNotify();
#endif // !defined(STAND_ALONE)      

//SPR 161365
#ifdef PHASE_EV_COM
    LTXC::UBI::Events::SendChangedEvent(this);
#endif

    return return_value;
}

bool UNO_AliasMap::SetAliasScanDirection(char alias_char, const char* direction)
{
    availabilityUpdated = false;

    UNAM_SCAN_DIR scanDirType = GetScanDirType(direction);

    if(scanDirType == UNAM_SCAN_DIR_LAST)
    {
            int group_index = -1;

            if (alias_char >= 0)
	    {
	        alias_char = ResolveReferenceAlias(alias_char);
		int aliasID = m_aliasToAliasID[alias_char];

		if (aliasID >= 0)
		    group_index =  m_aliasIDToGroupIndex[aliasID];
	    }

	    char buff[error_buff_size];
	    snprintf (buff, error_buff_size, "Alias Map '%s': '%s' is not a valid Scan Direction value for Alias '%c' in Group '%d'.", EV_NS(GetName()), EV_NS(direction), alias_char, group_index);
	    tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
	    return false;
    }

    return SetAliasScanDirection(alias_char, scanDirType);
}

#if !defined(STAND_ALONE)      
//=============================================================================
// Group and alias removing. Group index here is not same as group ID
//=============================================================================

//-----------------------------------------------------------------------------
// Remove specified group
// This operation will invalidate all group indexes after removed one.
// Returns false if the group_index is not valid.
//-----------------------------------------------------------------------------
bool UNO_AliasMap::RemoveGroup(int group_index)
{
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        for (int i = m_groupAliasNum[group_index]-1; i>=0; i--)
        {
            RemoveAliasRow(group_index, i);
        }

        m_groupAliasNum.Squeeze(group_index);
        m_groupAliasesStr.Squeeze(group_index);
        m_groupNumData.Squeeze(group_index);
        m_groupAvailability.Squeeze(group_index);
        m_groupScanInputAliasesStr.Squeeze(group_index);
        m_groupScanOutputAliasesStr.Squeeze(group_index);
        
        m_numGroups--;
        
#if !defined(STAND_ALONE)      
        ChangeNotify();
#endif // !defined(STAND_ALONE)      

//SPR 161365
#ifdef PHASE_EV_COM
        LTXC::UBI::Events::SendChangedEvent(this);
#endif

        return true;
    }

    return false;
}

//-----------------------------------------------------------------------------
// Remove specified alias
// Returns false if the group_index or alias_row is not valid.
//-----------------------------------------------------------------------------
bool UNO_AliasMap::RemoveAliasRow(int group_index, int alias_row)
{
    availabilityUpdated = false;

    char alias = 0;
    if((group_index >= 0) && (group_index < m_numGroups)) 
    {
        int num_alias = m_groupAliasNum[group_index];
        if((alias_row >= 0) && (alias_row < num_alias)) 
        {
            std::string alias_list( GetChrptr1dArray( m_groupAliasesStr, group_index) );
            alias = alias_list[alias_row];
            alias_list.erase(alias_row, 1);
            SetChrptr1dArray( m_groupAliasesStr, group_index, alias_list.c_str() );
            UpdateAliasToGroupID( alias_list.c_str() );

            CleanInChrptr1dArray(m_groupScanOutputAliasesStr, group_index, alias);
            CleanInChrptr1dArray(m_groupScanInputAliasesStr, group_index, alias);

            int aliasID = m_aliasToAliasID[alias];
            if(aliasID != -1)
                m_aliasIDToAlias[aliasID] = -1; 
            m_aliasToAliasID[alias] = -1;

            m_groupAliasNum[group_index]--;

#if !defined(STAND_ALONE)      
            ChangeNotify();
#endif // !defined(STAND_ALONE)      

//SPR 161365
#ifdef PHASE_EV_COM
            LTXC::UBI::Events::SendChangedEvent(this);
#endif

            return true;
        }
    }


    return false;
}
#endif // !defined(STAND_ALONE)      

//=============================================================================
// Support methods
//=============================================================================

// ------------------------------------------------------------------
// Returns help string for each paramenter.
// ------------------------------------------------------------------
const char* UNO_AliasMap::GetParameterHelpInfo(UNAM_PARAM_TYPE param)
{
    if(param < UNAM_PARAM_TYPE_UNDEF || param >= UNAM_PARAM_TYPE_LAST)
        return 0;
        
    return UNAM_ParameterHelpInfo[param];
}

// ------------------------------------------------------------------
// Returns a string for each source type. 
// Char interface is different for GUI.
// ------------------------------------------------------------------
const char* UNO_AliasMap::GetSourceString(UNAM_SOURCE source, bool guiMode)
{
    if(source < UNAM_SOURCE_UNDEF || source >= UNAM_SOURCE_LAST)
        return 0;
        
    return guiMode ? UNAM_SourceNamesGui[source] : UNAM_SourceNamesAscii[source];
}

// ------------------------------------------------------------------
// Returns a string for each dir type.
// ------------------------------------------------------------------
const char* UNO_AliasMap::GetDirString(UNAM_DIR dir)
{
    if(dir < UNAM_DIR_UNDEF || dir >= UNAM_DIR_LAST)
        return 0;
        
    return UNAM_DirNames[dir];
}

// ------------------------------------------------------------------
// Returns a string for each scan dir type.
// ------------------------------------------------------------------
const char* UNO_AliasMap::GetScanDirString(UNAM_SCAN_DIR dir)
{
    if(dir < UNAM_SCAN_DIR_UNDEF || dir >= UNAM_SCAN_DIR_LAST)
        return 0;
        
    return UNAM_ScanDirNames[dir];
}

// ------------------------------------------------------------------
// Returns source type from string.
// Return value is UNAM_SOURCE_LAST, if string type is not found.
// Char interface is different for GUI.
// ------------------------------------------------------------------
UNAM_SOURCE UNO_AliasMap::GetSourceType(const char* source, bool guiMode)
{
    UNAM_SOURCE ret_val = UNAM_SOURCE_LAST;
    
    if(source == 0)
        return ret_val;

    const char** pUNAM_SourceNames = guiMode ? UNAM_SourceNamesGui : UNAM_SourceNamesAscii;
        
    for(int i=UNAM_SOURCE_UNDEF; i<UNAM_SOURCE_LAST; i++)
    {
        if(strcmp(pUNAM_SourceNames[i], source) == 0)
        {
            ret_val = (UNAM_SOURCE)i;
            break;
        }
    }
    
    return ret_val;
}

// ------------------------------------------------------------------
// Returns dir type from string.
// Return value is UNAM_DIR_LAST, if string type is not found.
// ------------------------------------------------------------------
UNAM_DIR UNO_AliasMap::GetDirType(const char* dir)
{
    UNAM_DIR ret_val = UNAM_DIR_LAST;
    
    if(dir == 0)
        return ret_val;
        
    for(int i=UNAM_DIR_UNDEF; i<UNAM_DIR_LAST; i++)
    {
        if(strcmp(UNAM_DirNames[i], dir) == 0)
        {
            ret_val = (UNAM_DIR)i;
            break;
        }
    }
    
    return ret_val;
}

// ------------------------------------------------------------------
// Returns scan dir type from string.
// Return value is UNAM_SCAN_DIR_LAST, if string type is not found.
// ------------------------------------------------------------------
UNAM_SCAN_DIR UNO_AliasMap::GetScanDirType(const char* dir)
{
    UNAM_SCAN_DIR ret_val = UNAM_SCAN_DIR_LAST;
    
    if(dir == 0)
        return ret_val;
        
    for(int i=UNAM_SCAN_DIR_UNDEF; i<UNAM_SCAN_DIR_LAST; i++)
    {
        if(strcmp(UNAM_ScanDirNames[i], dir) == 0)
        {
            ret_val = (UNAM_SCAN_DIR)i;
            break;
        }
    }
    
    return ret_val;
}

// ------------------------------------------------------------------
// If any alias specified in ScanGroup or RefAlias is not valid, give an error and return false.
// If Data or Direction is defined with RefAlias, give a warning and return true.
// ------------------------------------------------------------------
bool UNO_AliasMap::Validate() const
{
    bool ret_val = true;

    for (int i = 0; i < m_numGroups; i++)
    {
        const char* alias_list = GetChrptr1dArray( m_groupAliasesStr, i);

        if(!alias_list) 
            continue;

        std::string aliasesStr(alias_list);

        // Check ScanGroup
        const char* inputScans = GetChrptr1dArray( m_groupScanInputAliasesStr, i);
        const char* outputScans = GetChrptr1dArray( m_groupScanOutputAliasesStr, i);

        int is = 0;
        while(inputScans && inputScans[is])
        {
            char scanalias = inputScans[is];
            
            if(aliasesStr.find(scanalias) == std::string::npos)
            {
	        char buff[error_buff_size];
		snprintf (buff, error_buff_size, "Alias Map '%s': Input Scan Alias '%c' does not exist in in Group '%d'.", EV_NS(GetName()),  scanalias, i);
		tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
                ret_val = false;
            }

            is++;
        }

        int os = 0;
        while(outputScans && outputScans[os])
        {
            char scanalias = outputScans[os];
            
            if(aliasesStr.find(scanalias) == std::string::npos)
            {

	        char buff[error_buff_size];
		snprintf (buff, error_buff_size, "Alias Map '%s': Output Scan Alias '%c' does not exist in in Group '%d'.", EV_NS(GetName()),  scanalias, i);
		tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
                ret_val = false;
            }

            os++;
        }

        // Check RefAlias
        int groupNumData = GetGroupNumData( i );
        int groupAliasNum = GetNumAliases( i );
        for (int j = 0; j < groupAliasNum; j++)
        {
            UNAM_SOURCE source = UNAM_SOURCE_UNDEF; 
            UNAM_DIR dir = UNAM_DIR_UNDEF;
            int data = 0;
            char refalias = 0;

            char alias = GetAliasData( i, j, source, dir, data, refalias);

            if(refalias != 0)
            {		
                if(refalias == alias)
                {
		    char buff[error_buff_size];
		    snprintf (buff, error_buff_size, "Alias Map '%s': Cannot self reference Alias '%c' in Group '%d'.", EV_NS(GetName()),  refalias, i);
		    tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
		    ret_val = false;
                }

                if(aliasesStr.find(refalias) == std::string::npos)
                {
	  	    char buff[error_buff_size];
		    snprintf (buff, error_buff_size, "Alias Map '%s': Cannot reference to non-existent Alias '%c' in Group '%d'.", EV_NS(GetName()),  refalias, i);
		    tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);  
                    ret_val = false;
                }
                    
                if(dir!=UNAM_DIR_UNDEF || data!=0)
                {
		    char buff[error_buff_size];
		    snprintf (buff, error_buff_size, "Alias Map '%s': Direction and/or Data are not defined for referenced Alias '%c' in Group '%d'.", EV_NS(GetName()),  refalias, i);
		    tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
		    ret_val = false;
                }
            }
        }
    }

    return ret_val;
}


//-----------------------------------------------------------------------------
// Resolves reference if needed. Returns actual alias directly or through reference
char UNO_AliasMap::ResolveReferenceAlias(char alias_char) const
{
    char ref_alias_char = GetReferenceAlias(alias_char);
    if(ref_alias_char)
    {
        alias_char = ref_alias_char;
    }

    return alias_char;
}
//-----------------------------------------------------------------------------
// UNO_AliasMap::Serialize
//
// Serialize the UNO_AliasMap object in preparation for storage in a binary file.
//
//-----------------------------------------------------------------------------
ByteVector* UNO_AliasMap::Serialize(void) const
{
    int numRows = 0;

    for (int groupIdx = 0; groupIdx < m_numGroups; groupIdx++)
    {
        numRows += m_groupAliasNum[groupIdx];
    }

    int size = sizeof(AliasMapRec::MapRec) + (m_numGroups * sizeof(AliasMapRec::GroupRec)) + (numRows * sizeof(AliasMapRec::RowRec));

    if (size <= 0)
        return NULL;

    ByteVector* dataVector = new ByteVector(size, 0);

    if (dataVector == NULL)
        return NULL;

    unsigned char* dataPtr = &((*dataVector)[0]);

    AliasMapRec::MapRec* mapRec = reinterpret_cast<AliasMapRec::MapRec*>(dataPtr);
    mapRec->type = AliasMapRec::TYPE_MAP_REC;
    mapRec->size = sizeof(AliasMapRec::MapRec);
    mapRec->numGroups = m_numGroups;
    dataPtr += mapRec->size;

    for (int groupIdx = 0; groupIdx < m_numGroups; groupIdx++)
    {
        AliasMapRec::GroupRec* groupRec = reinterpret_cast<AliasMapRec::GroupRec*>(dataPtr);
        groupRec->type = AliasMapRec::TYPE_GROUP_REC;
        groupRec->size = sizeof(AliasMapRec::GroupRec);
        groupRec->numData = m_groupNumData[groupIdx];
        groupRec->numRows = m_groupAliasNum[groupIdx];
        dataPtr += groupRec->size;
        const char* aliasList = GetChrptr1dArray( m_groupAliasesStr, groupIdx);

        for (int rowIdx = 0; rowIdx < m_groupAliasNum[groupIdx]; rowIdx++)
        {
            AliasMapRec::RowRec* rowRec = reinterpret_cast<AliasMapRec::RowRec*>(dataPtr);
            rowRec->type = AliasMapRec::TYPE_ROW_REC;
            rowRec->size = sizeof(AliasMapRec::RowRec);

            rowRec->alias = aliasList[rowIdx];
            int aliasID = m_aliasToAliasID[rowRec->alias];
            rowRec->data = m_aliasIDToData[aliasID];
            rowRec->source = static_cast<UNAM_SOURCE>(m_aliasIDToSource[aliasID]);
            rowRec->direction = static_cast<UNAM_DIR>(m_aliasIDToDir[aliasID]);
            rowRec->scanDirection = GetAliasScanDirection(rowRec->alias);
            rowRec->refAlias = m_aliasIDToRefAlias[aliasID];
            dataPtr += rowRec->size;
        }
    }

    return dataVector;
}

//-----------------------------------------------------------------------------
// UNO_AliasMap::Deserialize
//
// Take the Serialized UNO_AliasMap object information and setup the UNO_AliasMap object
//
//-----------------------------------------------------------------------------
bool UNO_AliasMap::Deserialize(const ByteVector* dataVector)
{
    Zap();

    const unsigned char* dataPtr = &((*dataVector)[0]);

    const AliasMapRec::MapRec* mapRec = reinterpret_cast<const AliasMapRec::MapRec*>(dataPtr);

    if (mapRec->type != AliasMapRec::TYPE_MAP_REC)
        return false;

    dataPtr += mapRec->size;

    for (int groupIdx = 0; groupIdx < mapRec->numGroups; groupIdx++)
    {
        const AliasMapRec::GroupRec* groupRec = reinterpret_cast<const AliasMapRec::GroupRec*>(dataPtr);

        if (groupRec->type != AliasMapRec::TYPE_GROUP_REC)
            return false;

        AddGroup();
        SetGroupNumData(groupIdx, groupRec->numData);
        dataPtr += groupRec->size;

        for (int rowIdx = 0; rowIdx < groupRec->numRows; rowIdx++)
        {
            const AliasMapRec::RowRec* rowRec = reinterpret_cast<const AliasMapRec::RowRec*>(dataPtr);

            if (rowRec->type != AliasMapRec::TYPE_ROW_REC)
                return false;

            if (rowRec->refAlias > 0)
                AddRefAliasData(groupIdx, rowRec->alias, rowRec->refAlias, rowRec->source);
            else if (rowRec->alias > 0)
                AddAlias(groupIdx, rowRec->alias, rowRec->data, rowRec->direction, rowRec->source);
            else
                return false;

            SetAliasScanDirection(rowRec->alias, rowRec->scanDirection);
            dataPtr += rowRec->size;
        }
    }

    return true;
}

//-----------------------------------------------------------------------------
// UNO_AliasMap::Deserialize
//
// Clear out all data in the UNO_Alias object.
//
//-----------------------------------------------------------------------------
void UNO_AliasMap::Zap(void)
{
    m_lastAlias = 0;
    m_aliasToAliasID.Zap();
    m_aliasIDToAlias.Zap();
    m_aliasIDToSource.Zap();
    m_aliasIDToDir.Zap();
    m_aliasIDToData.Zap();
    m_aliasIDToRefAlias.Zap();
    m_numGroups = 0;
    m_aliasToGroupID.Zap();
    m_groupAliasNum.Zap();
    m_groupAliasesStr.Zap();
    m_groupNumData.Zap(),
    m_groupAvailability.Zap();
    m_groupScanInputAliasesStr.Zap();
    m_groupScanOutputAliasesStr.Zap();
}

#if !defined(STAND_ALONE)      

//-----------------------------------------------------------------------------
// Display the contents of the object.
//-----------------------------------------------------------------------------
void UNO_AliasMap::DebugDump__vtl( FILE*        the_file,
                                       unsigned int the_indent,
                                       const char*  the_select ) const
{
    fprintf( the_file, "%sDebugDump of %s, %s:\n",
            EV_NS( Indent( the_indent )),
            EV_NS( ev_GetTypeStr( GetType() )),
            EV_NS( GetName() ));

    BaseSymbol::DebugDump__vtl( the_file, the_indent + 1 );


    // Print the alias data in a row
    fprintf (the_file, "Alias Lookup\n");
    for (int i = 0; i < m_numGroups; i++)
    {
        fprintf(the_file, "%s---------------------------------------------\n", EV_NS(Indent( the_indent+1)));
        fprintf(the_file, "%sGroup:     %d \n", EV_NS(Indent( the_indent+1)), i);
        fprintf(the_file, "%sNum Data:  %d \n", EV_NS(Indent( the_indent+1)), m_groupNumData[i]);
        const char* avail = GetChrptr1dArray( m_groupAvailability, i);
        fprintf(the_file, "%sAvailable: %s \n", EV_NS(Indent( the_indent+1)), avail!=0 ? avail : "");

        const char* alias_list = GetGroupAliases( i );
        fprintf(the_file, "%sAliases:   %s \n", EV_NS(Indent( the_indent+1)), alias_list );
        for (int j = 0; j < m_groupAliasNum[i]; j++)
        {
            int aliasID = m_aliasToAliasID[alias_list[j]];
            int groupID = m_aliasToGroupID[alias_list[j]];
            fprintf(the_file, "%s%c (%3d|%3d) %10s %1c %10s %10d  \n", EV_NS(Indent( the_indent+2)), 
                    (char)m_aliasIDToAlias[aliasID], 
                    aliasID,
                    groupID,
                    GetSourceString( (UNAM_SOURCE)m_aliasIDToSource[aliasID] ), 
                    m_aliasIDToRefAlias[aliasID] != 0 ? (char)m_aliasIDToRefAlias[aliasID] : ' ', 
                    GetDirString( (UNAM_DIR)m_aliasIDToDir[aliasID] ), 
                    m_aliasIDToData[aliasID] );
        }

        const char* scan_input = GetChrptr1dArray(m_groupScanInputAliasesStr,i);
        fprintf(the_file, "%sScanGroup Input:  %s \n", EV_NS(Indent( the_indent+1)), scan_input!=0 ? scan_input : "");
        const char* scan_output = GetChrptr1dArray(m_groupScanOutputAliasesStr,i);
        fprintf(the_file, "%sScanGroup Output: %s \n", EV_NS(Indent( the_indent+1)), scan_output!=0 ? scan_output : "");
    }
    fprintf(the_file, "%s---------------------------------------------\n", EV_NS(Indent( the_indent+1)));

    fprintf( the_file, "%sEnd of DebugDump of %s, %s\n",
            EV_NS( Indent( the_indent )),
            EV_NS( ev_GetTypeStr( GetType() )),
            EV_NS( GetName() ));
    fprintf (the_file, "\n");
}

//-----------------------------------------------------------------------------
// Send change status to ancestors.
//-----------------------------------------------------------------------------
void UNO_AliasMap::ChangeNotify()
{
    if (ev_i_am_object_mgr) return;


    EVO_Status status(EVO_Status::ChangedSubObj);
    //set up data packet
    AliasMapStatusData status_data;

    int num_ancs = NumAncestors();
    BaseStatusObj *ancestor = NULL;
    // Allocate the memory for storing unique ancestor threads
    BaseStatusObj **UniquePatterns = new BaseStatusObj *[num_ancs];

    int num_unique_pats = GetUniqueAncestorObjects (this, num_ancs, UniquePatterns, EV_PATTERN_GROUP);
    for (int ii = 0; ii < num_unique_pats; ii++) {
        ancestor = UniquePatterns[ii];
        ancestor->SetAncChange(this, status, &status_data);
    }

    // Deallocate the memory of storing unique ancestor Patterns
    delete[] UniquePatterns;

    // Allocate the memory for storing unique ancestor PatSetup
    BaseStatusObj **UniquePatSetup = new BaseStatusObj *[num_ancs];

    int num_unique_patsetup = GetUniqueAncestorObjects (this, num_ancs, UniquePatSetup, EV_PAT_SETUP);
    for (int ii = 0; ii < num_unique_patsetup; ii++) {
        ancestor = UniquePatSetup[ii];
        ancestor->SetAncChange(this, status, &status_data);
    }

    // Deallocate the memory of storing unique ancestor Patterns
    delete[] UniquePatSetup;
}
#endif // !defined(STAND_ALONE)      

//-----------------------------------------------------------------------------
// Helpers to incapsulate the work with Chrptr1dArray for shared and stand alone versions.
//-----------------------------------------------------------------------------

inline bool UNO_AliasMap::SetChrptr1dArray( Chrptr1dArray& array, int index, const char* str)
{
#if !defined(STAND_ALONE)      
    array[index].strcpy( str, array.GetDebugInfo());
    return true;
#else
    if(array[index] != 0)
    {
        delete[] array[index];
        array[index] = 0;
    }

    if(str == 0)
        return false;

    char* buff = new char[strlen(str)+1];
    strcpy(buff, str);
    array[index] = buff;

    return true;
#endif // !defined(STAND_ALONE)      
}

inline const char* UNO_AliasMap::GetChrptr1dArray( const Chrptr1dArray& array, int index) const
{
#if !defined(STAND_ALONE)      
    return array[index].dref();
#else
    return array[index];
#endif // !defined(STAND_ALONE)      
}

inline int UNO_AliasMap::FindInChrptr1dArray(const Chrptr1dArray& array, int index, char alias_char) const
{
    const char* str = GetChrptr1dArray( array, index);
    int pos = -1;

    if(str)
    {
        int i = 0;
        while(str[i]!=0 && str[i]!=alias_char)
        {
            i++;
        }
        if(str[i]==alias_char)
        {
            pos = i;
        }
    }

    return pos;
}

inline bool UNO_AliasMap::CleanInChrptr1dArray(Chrptr1dArray& array, int index, char alias_char)
{
    int pos = FindInChrptr1dArray(array, index, alias_char);
    if(pos != -1)
    {
        std::string alias_list( GetChrptr1dArray( array, index) );
        alias_list.erase(pos, 1);
        SetChrptr1dArray( array, index, alias_list.c_str() );
        return true;
    }
    return false;
}

inline bool UNO_AliasMap::AddInChrptr1dArray(Chrptr1dArray& array, int index, char alias_char)
{
    int pos = FindInChrptr1dArray(array, index, alias_char);
    if(pos == -1)
    {
        const char* alias_list = GetChrptr1dArray( array, index );
        std::string new_alias_list;
        if(alias_list)
        {
            new_alias_list = alias_list;    
        }
        
        new_alias_list += alias_char;
        
        SetChrptr1dArray( array, index, new_alias_list.c_str() );
        return true;
    }

    return false;
}
//-----------------------------------------------------------------------------
// Update of group IDs.
//-----------------------------------------------------------------------------

bool UNO_AliasMap::UpdateAliasToGroupID(const char *aliasStr) 
{
    if(aliasStr == 0)
        return false;

    int id = GetAliasGrpId( aliasStr );

    int size = strlen( aliasStr );
    for(int i=0; i<size; i++)
    {
        char alias = aliasStr[i];    
        m_aliasToGroupID[alias] = id;
    }

    return true;
}

int UNO_AliasMap::GetAliasGrpId(const char *aliasStr) 
{
    EVP_AliasGroupID aliasId(aliasStr);

    return aliasId.GetIdIndex();
}

//-----------------------------------------------------------------------------
// Clone containers for use in multiple copy constructors
//-----------------------------------------------------------------------------

void UNO_AliasMap::Clone( const UNO_AliasMap& source_aliasmap)
{
    m_numGroups = source_aliasmap.GetNumberOfGroups();
    for (int i = 0; i < m_numGroups; i++)
    {
        m_groupNumData[i] = source_aliasmap.GetGroupNumData( i );
        availabilityUpdated = false;

        int groupAliasNum = source_aliasmap.GetNumAliases( i );
        std::string alias_list;
        for (int j = 0; j < groupAliasNum; j++)
        {
            UNAM_SOURCE source = UNAM_SOURCE_UNDEF; 
            UNAM_DIR dir = UNAM_DIR_UNDEF;
            int data = 0;
            char refalias = 0;
            
            char alias = source_aliasmap.GetAliasData( i, j, source, dir, data, refalias);

            m_aliasToAliasID[alias] = m_lastAlias;
            m_aliasIDToAlias[m_lastAlias] = alias; 
            m_aliasIDToSource[m_lastAlias] = source; 
            m_aliasIDToRefAlias[m_lastAlias] = refalias; 
            m_aliasIDToDir[m_lastAlias] = dir; 
            m_aliasIDToData[m_lastAlias] = data;

            alias_list += alias;

            m_groupAliasNum[i]++;
            m_lastAlias++;
        }
        SetChrptr1dArray( m_groupAliasesStr, i, alias_list.c_str() );
        UpdateAliasToGroupID( alias_list.c_str() );

        SetChrptr1dArray( m_groupScanInputAliasesStr, i, source_aliasmap.GetGroupScanGroups( i, UNAM_SCAN_DIR_INPUT) );
        SetChrptr1dArray( m_groupScanOutputAliasesStr, i, source_aliasmap.GetGroupScanGroups( i, UNAM_SCAN_DIR_OUTPUT) );
    }
}


//-----------------------------------------------------------------------------
// Returns the Largest AliasId used in this AliasMap
//-----------------------------------------------------------------------------
int UNO_AliasMap::
GetLargestAliasId() const

{
    return m_aliasIDToAlias.LargestDefined();
}

bool UNO_AliasMap::GetBit(int field, int bitIndex)
{
    return (field & (1 << bitIndex));
}

void UNO_AliasMap::SetBits(int& field, int mask, int shift, int bits)
{
    field &= ~(mask << shift);
    field |= (bits << shift);
}

const char* UNO_AliasMap::UnpackData(int data, int data_index, UNAM_DIR unamDir)
{
    static char buf[256];

    sprintf(buf, "%s", "\0");

    if(data != -1 && data_index >= 1 && data_index <= 8)
    {
        int uBit_index = data_index + 7;
        int lBit_index = data_index - 1;
        bool bubit = GetBit(data, uBit_index);
        bool blbit = GetBit(data, lBit_index);

        //sprintf(buf, "%d", ( bubit ? 256 : 0 ) + int(blbit) );
        int data_ind = (bubit ? 256 : 0) + int(blbit);

        switch (data_ind)
        {
        case 0:
            strcpy(buf, "Data0");
            break;
        case 1:
            strcpy(buf, "Data1");
            break;
        case 256:
            if(unamDir == UNAM_DIR_INPUT)
        	    strcpy(buf, "DriveOn");
            else
                strcpy(buf, "MidBand");
            break;
        case 257:
            strcpy(buf, "Valid");
            break;
        }
    }

    return buf;
}
    
bool UNO_AliasMap::PackData(int& data, int data_index, const char* str, int group_index, int sub_row)
{
    if(str != 0 && data_index >= 1 && data_index <= 8)
    {
        UNAM_DIR unamDir = GetAliasDirection(group_index, sub_row);

        // To assert that the MidBand and Valid values can only exist in the OUTPUT and BOTH direction
        if((strcmp(str,"MidBand")==0 || strcmp(str,"Valid")==0) && (unamDir != UNAM_DIR_OUTPUT && unamDir != UNAM_DIR_BOTH))
        {
            char buff[error_buff_size];
            snprintf (buff, error_buff_size, "Alias Map '%s': '%s' is not a valid data value. This value can only exist in the 'Output' and 'Both' direction.", EV_NS(GetName()),  EV_NS(str));
            tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
            return false;
        }

        // To assert that DriveOn value can only exist in the INPUT direction
        if(strcmp(str,"DriveOn")==0 && unamDir != UNAM_DIR_INPUT)
        {
            char buff[error_buff_size];
            snprintf (buff, error_buff_size, "Alias Map '%s': '%s' is not a valid data value. This value can only exist in the 'Input' direction.", EV_NS(GetName()),  EV_NS(str));
            tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
            return false;
        }

        // To assert a single data bit value for Mask
        if(unamDir == UNAM_DIR_MASK && (strcmp(str,"Data0")!=0 && strcmp(str,"Data1")!=0))
        {
            char buff[error_buff_size];
            snprintf (buff, error_buff_size, "Alias Map '%s': '%s' is not a valid data value. The correct data values for 'Mask' direction are 'Data0' and 'Data1'.", EV_NS(GetName()),  EV_NS(str));
            //snprintf (buff, error_buff_size, "Alias Map '%s': '%s' is not a valid data value. This value can only exist in the 'Mask' direction.", EV_NS(GetName()),  EV_NS(str));
            tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
            return false;
        }

        int setVal = 0;
        if(strcmp(str,"Data0")==0)
            setVal = 0;
        else if(strcmp(str,"Data1")==0)
            setVal = 1;
        else if(strcmp(str,"MidBand")==0 || strcmp(str,"DriveOn")==0)
            setVal = 256;
        else if(strcmp(str,"Valid")==0)
            setVal = 257;
        else if(strcmp(str,"")==0)
        {
            data = -1;
            return true;// defaulted data
        }
        else
        {
            char buff[error_buff_size];
            snprintf (buff, error_buff_size, "Alias Map '%s': '%s' is not a valid data value. Valid value are 'Data0', 'Data1', 'MidBand', or 'Valid'.", EV_NS(GetName()),  EV_NS(str));
            tr_error_handler (EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
            return false;
        }

        if (data == -1)
            data = 0;
            
        SetBits(data, 257, data_index-1, setVal);
        
        return true;
    }

    return false;
}

void UNO_AliasMap::MaskNumDataBits(int numdata, int& data)
{
    if(data != -1)
    {
        data &= UNAM_MaskNumDataBits[numdata];
    }
}

UTL::PatSelField UNO_AliasMap::GetPatSelect(unsigned char alias_char, bool is_scan) const
{
	if ( is_scan ) {
		UNAM_SCAN_DIR scan_dir = GetAliasScanDirection(alias_char);
		switch ( scan_dir ) {
		case UNAM_SCAN_DIR_INPUT:
			return UTL::PatSelSCANI;
		case UNAM_SCAN_DIR_OUTPUT:
			return UTL::PatSelSCANO;
		default:
			return UTL::InvalidPatSel;
		}
	} else {
		UNAM_SOURCE source = GetAliasSource(alias_char);
		switch ( source ) {
		case UNAM_SOURCE_PAT:
                case UNAM_SOURCE_PREV:
			return UTL::PatSelPAT;
		case UNAM_SOURCE_APG:       // not valid for GUI
			return UTL::PatSelAPG;
		case UNAM_SOURCE_REGSEND:
		case UNAM_SOURCE_REGSEND_I: // not valid for GUI
			return UTL::PatSelREG;
		case UNAM_SOURCE_DSPSEND:
			return UTL::PatSelDSP;
		default:
			return UTL::InvalidPatSel;
		}
	}
}

#ifndef STAND_ALONE
//-----------------------------------------------------------------------------
bool UNO_AliasMap::DestroyAliasMap()
{
    if (Destructible()) {
        Destruct(); // destruct myself
        return true;
    }

    return false;
}

//-----------------------------------------------------------------------------
bool UNO_AliasMap::Destructible() const
{
    // find all pattern ancestors
    std::string patterns;
    int numAncestors = NumAncestors();
    for (int idx = 0; idx < numAncestors; ++idx) {
        BaseStatusObj *obj = GetAncestor(idx);
        if (obj && obj->GetType() == EV_TI_PATTERN) {
            patterns += "  ";
            patterns += static_cast<BaseSymbol *>(obj)->GetFullName();
            patterns += "\n";
        }
    }
        
    if (!patterns.empty()) { // found patterns
        std::ostringstream strm;
        strm << "Cannot delete AliasMap " << GetName() << " because used by Pattern(s):" 
             << std::endl << patterns;
        tr_error_handler(EVERROR, PAT_SETUP, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, strm.str().c_str());
        return false;
    }

    return true;
}
#endif
