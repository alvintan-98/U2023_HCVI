//   
// Copyright (C) Trillium A Division of LTX-Credence 2009
//               ALL RIGHTS RESERVED
//
// Author: Linda Schaefer
// Module: EVP_IdGWID.cxx
// Created: March 2009
// Description: 
//
//   Contains the EVP_IdGWID class. This class is used by the D10 translation routines
//   The EVP_IdGWID class contains an array of AliasGroupIds and a WFTRefId.  A single
//   GWID will be assigned to each vector.

#include <UTLCommonDigitalSupport.h>
#include <PatternLV_Support.hxx> 

#if !defined (STAND_ALONE)
#ifndef TESTPROG_TRIL_HXX
#include <TestProg_TRIL.hxx>
#endif

#if !defined(PATTERNGROUP_HXX)
#endif

#else
int EVP_IdGWID::cache_enabled = FALSE;
EVP_IDLookupTable* EVP_IdGWID::gwid_lookup_table = NULL;

#endif // !defined (STAND_ALONE)


// This data member is used by the compiler to see if the GWID 
// is attached to a scan vector.
int EVP_IdGWID::attached_to_scan_vector = FALSE;


//----------------------------------------------------------------------------
// Create an Empty EVP_IdGWID
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdGWID_INLINES
EVP_IdGWID::EVP_IdGWID(): EVP_BaseID() {}
#endif


//----------------------------------------------------------------------------
// Create an EVP_IdGWID from the ID value 
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdGWID_INLINES
EVP_IdGWID::EVP_IdGWID(int idgwid_value ) : EVP_BaseID(idgwid_value) {}
#endif

//----------------------------------------------------------------------------
// Create an EVP_IdGWID from the ID value and set the scan vector flag
//----------------------------------------------------------------------------
EVP_IdGWID::EVP_IdGWID(int idgwid_value, int scan_vector ) : EVP_BaseID(idgwid_value) 
{
    attached_to_scan_vector = scan_vector;
}

// ---------------------------------------------------------------------------
// Create an EVP_IdGWID from an integer that represents the index and
// type data for the IdGWID. 
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdGWID_INLINES
EVP_IdGWID::EVP_IdGWID(int index,  EVP_ID_Type id_type) : EVP_BaseID(index, id_type) {}
#endif

// ---------------------------------------------------------------------------
// Create an EVP_IdGWID from an integer that represents the index and
// type data for the IdGWID and set the scan vector flag 
// ---------------------------------------------------------------------------
EVP_IdGWID::EVP_IdGWID(int index,  EVP_ID_Type id_type, int scan_vector) : EVP_BaseID(index, id_type) 
{
    attached_to_scan_vector = scan_vector;
}

//----------------------------------------------------------------------------
// Create an EVP_IdGWID from an EVP_BASEID
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdGWID_INLINES
EVP_IdGWID::EVP_IdGWID(const EVP_BaseID& base_obj) : EVP_BaseID(base_obj) {}
#endif

//----------------------------------------------------------------------------
// Create an EVP_IdGWID from an EVP_BASEID and set the scan vector flag
//----------------------------------------------------------------------------
EVP_IdGWID::EVP_IdGWID(const EVP_BaseID& base_obj, int scan_vector) : EVP_BaseID(base_obj) 
{
    attached_to_scan_vector = scan_vector;
}

//----------------------------------------------------------------------------
// TBD:  Copy constructor - Create an EVP_IdGWID from another one 
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdGWID_INLINES
EVP_IdGWID::EVP_IdGWID(const EVP_IdGWID& obj) : EVP_BaseID(obj) {}
#endif


//----------------------------------------------------------------------------
// Destructor
//----------------------------------------------------------------------------
EVP_IdGWID::~EVP_IdGWID()
{
}

//----------------------------------------------------------------------------
// Create an EVP_IdGWID with the specified list of values.  We end up adding 
// the waveform table id onto the end of the alias group id array.
// Caller is responsible for pre-sizing the Integer array to make room for 
// one extra element for tacking the wft id on the end for speed.
//----------------------------------------------------------------------------
//#ifndef EVP_DO_EVP_IdGWID_INLINES
EVP_IdGWID::EVP_IdGWID(int wftname_id, int* alias_groups, int alias_group_count ) : EVP_BaseID() 
{
    EVP_IDLookupTable* lookup_table = GetIdGWIDTable();

    int num_values = alias_group_count+1; 

    //int *values =  new int[num_values];
    //memcpy (values, alias_groups, alias_group_count*sizeof(int));
   
    // append the waveform table id into the last entry in the array after all the alias 
    // group ids for each pin.  
    alias_groups[alias_group_count] = wftname_id;
    const EVP_BaseID& gwid = lookup_table->Submit(alias_groups, num_values * sizeof(int));
    ID = gwid.GetID();
}        

//----------------------------------------------------------------------------
// Constructor with the content
//----------------------------------------------------------------------------
EVP_IdGWID::EVP_IdGWID(const std::vector<int>& alias_groups) : EVP_BaseID()
{
    EVP_IDLookupTable* lookup_table = GetIdGWIDTable();
    if (lookup_table != NULL) {
        const EVP_BaseID& gwid = lookup_table->Submit(alias_groups.data(), alias_groups.size() * sizeof(int));
        ID = gwid.GetID();
    }
}

//----------------------------------------------------------------------------
// Create an EVP_IdGWID with the specified list of values and flag
// to indicate is this GWID is attached to a scan vector.  We end 
// up adding the waveform table id onto the end of the alias group 
// id array.  Caller is responsible for pre-sizing the Integer 
// array to make room for one extra element for tacking the wft id 
// on the end for speed.
//----------------------------------------------------------------------------
EVP_IdGWID::EVP_IdGWID(int wftname_id, int* alias_groups, int alias_group_count, int scan_vector ) : EVP_BaseID() 

{
    EVP_IDLookupTable* lookup_table = GetIdGWIDTable();

    int num_values = alias_group_count+1; 

    // Append the waveform table id into the last entry in the 
    // array after all the alias group ids for each pin.  
    alias_groups[alias_group_count] = wftname_id;
    const EVP_BaseID& gwid = lookup_table->Submit(alias_groups, num_values * sizeof(int));
    ID = gwid.GetID();
    attached_to_scan_vector = scan_vector;
}        

//----------------------------------------------------------------------------
// Returns the alias_group_id data array. The last entry contains wftname_id.
//----------------------------------------------------------------------------
std::vector<int> EVP_IdGWID::
GetData() const
{
    EVP_IDLookupTable* lookupTable = GetIdGWIDTable();
    int dataSize = 0;
    int* lValues = (int*)(lookupTable->GetData(*this, dataSize));
    if (lValues != NULL) {
        return (std::vector<int>(lValues, lValues + (dataSize / sizeof(int))));
    }
    static std::vector<int> emptyVector;
    return (emptyVector);
}

//----------------------------------------------------------------------------
// Returns the waveform id for this GWID.
//----------------------------------------------------------------------------
void EVP_IdGWID::
GetData(int& wftname_id) const  
{
  
  EVP_IDLookupTable* lookup_table = GetIdGWIDTable();
 

  // get the list of values
  int data_size;
  int* lvalues = (int*)lookup_table->GetData(*this,data_size);
  int elements = (data_size/sizeof(int)) - 1;
  if (lvalues != NULL)
     wftname_id = lvalues[elements];
   else
     wftname_id = -1;
}

//----------------------------------------------------------------------------
// Returns the alias_group_id corresponding to the index value for a given 
// pin number
//----------------------------------------------------------------------------
void EVP_IdGWID::
GetData(int pin, int& alias_group_id) const  
{
  
  EVP_IDLookupTable* lookup_table = GetIdGWIDTable();

  // get the list of values
  int data_size;
  int* lvalues = (int*)lookup_table->GetData(*this,data_size);
  int num_elements = (data_size/sizeof(int)) - 1;  // last element is wftname_id
  if (pin > num_elements)
      alias_group_id = -1;
  else
      alias_group_id = lvalues[pin];
}


//----------------------------------------------------------------------------
// Returns the attached_to_scan_vector value for this GWID.
//----------------------------------------------------------------------------
void EVP_IdGWID::
GetScanFlag(int& scan_vector) const
{
  scan_vector = attached_to_scan_vector;
}

// ---------------------------------------------------------------------------
// Causes the global Usage to be decremented by a given value or default 1.
// Returns the new usage count.
// ---------------------------------------------------------------------------
int EVP_IdGWID::
DecUsage(int usage)
  
{
  EVP_IDLookupTable* lookup_table = GetIdGWIDTable();
  return lookup_table->DecUsage(*this, usage);
}


#if !defined (STAND_ALONE)

// ---------------------------------------------------------------------------
// Unsubmits the data for this ID from the GWID lookup table (this removes one
// usage of this id). Returns the new usage count
// ---------------------------------------------------------------------------
int EVP_IdGWID::
UnSubmit()
  
{
  EVP_IDLookupTable* lookup_table = GetIdGWIDTable();
  return lookup_table->UnSubmit(*this);
}

//----------------------------------------------------------------------------
// DisableCache (disable caching the LookupTable pointer
//----------------------------------------------------------------------------
void EVP_IdGWID::
DisableCache()
  
{
  cache_enabled = FALSE;
  gwid_lookup_table = NULL;
}

//----------------------------------------------------------------------------
// Returns a pointer to the IdGWID lookup table by reading
// it from the test prog object.
//----------------------------------------------------------------------------
EVP_IDLookupTable* EVP_IdGWID::
GetIdGWIDTableTestProg()
  
{
    return  &(EV_CURTP->Stage2()->GetIdGWIDTable());
}

#ifndef EVP_DO_EVP_IdGWID_INLINES
//----------------------------------------------------------------------------
// Returns a pointer to the lookup table. This pointer is returned from 
// the cached copy, if caching is enabled, if not is is returned by reading 
// it from the test prog object.
//----------------------------------------------------------------------------
EVP_IDLookupTable* EVP_IdGWID::GetIdGWIDTable() 
{  

   return (cache_enabled) ? EVP_IdGWID::gwid_lookup_table : GetIdGWIDTableTestProg(); 
}

#endif // EVP_DO_EVP_IdGWID_INLINES

#endif // !defined (STAND_ALONE)


#if defined(STAND_ALONE)


//----------------------------------------------------------------------------
// Returns a pointer to the lookup table. This pointer is returned from 
// the cached copy, if caching is enabled, if not is is returned by reading 
// it from the test prog object.
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdGWID_INLINES
EVP_IDLookupTable* EVP_IdGWID::GetIdGWIDTable() 
{  
  return EVP_IdGWID::gwid_lookup_table;
}
#endif // EVP_DO_EVP_IdGWID_INLINES


//----------------------------------------------------------------------------
// Set the pointer to the IdGWIDTable, for the StandAlone compiler.
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdGWID_INLINES
void EVP_IdGWID::SetIdGWIDTable(EVP_IDLookupTable* id_gwids) 
{ 
    EVP_IdGWID::gwid_lookup_table = id_gwids;
}

#endif // EVP_DO_EVP_IdGWID_INLINES

#endif //defined(STAND_ALONE)

#if !defined (STAND_ALONE)

// ---------------------------------------------------------------------------
//  Display the contents of the IdGWID object.
// ---------------------------------------------------------------------------
void EVP_IdGWID::
DebugDump(FILE* file, int indent) const
{
    EVP_ID_Type type = GetType();

    const char *alias_str = NULL;
    int num_values = 0;
    int* out_values = NULL;
    if (type != EVP_ID_GWID) {
	fprintf(file, "%sGwid = 0x%08x is Invalid \n", EV_NS(BaseSharedObject::Indent(indent)), GetID());
    }
    else {
	if (type == EVP_ID_GWID) {
	    std::vector<int> out_values = GetData();
	    int num_values = out_values.size();
	    if (num_values == 0) {
		fprintf (file, "%sGWID = 0x%08x is not being used.\n", EV_NS(BaseSharedObject::Indent(indent)), GetID());
	    }
	    else {
		int wftid = out_values[num_values-1];
		fprintf (file, "%sGWID = 0x%08x (IdIndex = %d) has wftid = %d and the following array of alias group ids: \n", EV_NS(BaseSharedObject::Indent(indent)), GetID(), GetIdIndex(), wftid);
		for (int i = 0; i < (num_values-1); i++) {
		    //TBD::LRS Add pin name to this output
		    fprintf (file, "%saliasgroupid[%d]= %d\n", EV_NS(BaseSharedObject::Indent(indent+1)), i, out_values[i]);
		}
	    }
	}
    }
}

#endif // !defined (STAND_ALONE)

//==============================================================================
// Class: EVP_DomainGWID
//==============================================================================

// Static class member initialization
bool EVP_DomainGWID::m_CacheEnabled = false;
EVP_IDLookupTable* EVP_DomainGWID::m_IdLookupTable = NULL;

// ---------------------------------------------------------------------------

// Default constructor (used for creating array of DomainGWID)
EVP_DomainGWID::
EVP_DomainGWID() :
    EVP_BaseID()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

// Constructor with the content
EVP_DomainGWID::
EVP_DomainGWID(const int *ids, int num_ids) :
    EVP_BaseID()
{
    EVP_IDLookupTable* lookup_table = EVP_DomainGWID::GetIdLookupTable();
    if (lookup_table != NULL) {
        const EVP_BaseID& domainGWID = lookup_table->Submit(ids, num_ids * sizeof(int));
        ID = domainGWID.GetID();
    }
}

// ---------------------------------------------------------------------------

// Constructor with the content
EVP_DomainGWID::
EVP_DomainGWID(const std::vector<unsigned int>& data) :
    EVP_BaseID()
{
    EVP_IDLookupTable* lookup_table = EVP_DomainGWID::GetIdLookupTable();
    if (lookup_table != NULL) {
        const EVP_BaseID& domainGWID = lookup_table->Submit(data.data(), data.size() * sizeof(int));
        ID = domainGWID.GetID();
    }
}

// ---------------------------------------------------------------------------

// Constructor base of the full ID (index and type encoded)
EVP_DomainGWID::
EVP_DomainGWID(int id_value) :
    EVP_BaseID(id_value)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

// Construct based of the index and type
EVP_DomainGWID::
EVP_DomainGWID(int index, EVP_ID_Type type) :
    EVP_BaseID(index, type)
{
    if (type != EVP_ID_DOMAIN_GWID) {
        (*this) = EVP_DomainGWID();
    }
}

// ---------------------------------------------------------------------------

// Destructor
EVP_DomainGWID::
~EVP_DomainGWID()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

std::vector<unsigned int> EVP_DomainGWID::
GetGwids(const UTLDigitalSlice& slice) const
{
    EVP_IDLookupTable* lookupTable = EVP_DomainGWID::GetIdLookupTable();
    int byteDataSize = 0;
    unsigned int* lValues = (unsigned int*)(lookupTable->GetData(*this, byteDataSize));
    if (lValues != NULL) {
	int num_elements = byteDataSize / sizeof(int);
        int sliceDataStart = 1;
        while (sliceDataStart < num_elements) {
            UTLDigitalSlice dataSlice(lValues[sliceDataStart]);
            if (slice == dataSlice) {
                return (std::vector<unsigned int>(lValues + sliceDataStart + 1, lValues + sliceDataStart + 1 + dataSlice.GetDataRatio()));
            }
            sliceDataStart += (dataSlice.GetDataRatio() + 1);
        }
    }
    static std::vector<unsigned int> emptyVector;
    return (emptyVector);
}

// ---------------------------------------------------------------------------

std::vector<unsigned int> EVP_DomainGWID::
GetData() const
{
    EVP_IDLookupTable* lookupTable = EVP_DomainGWID::GetIdLookupTable();
    int dataSize = 0;
    unsigned int* lValues = (unsigned int*)(lookupTable->GetData(*this, dataSize));
    if (lValues != NULL) {
        return (std::vector<unsigned int>(lValues, lValues + (dataSize / sizeof(int))));
    }
    static std::vector<unsigned int> emptyVector;
    return (emptyVector);
}

// ---------------------------------------------------------------------------

bool EVP_DomainGWID::
ConvertGlobalIdToLocalId(std::vector<unsigned int>& data, const EVP_PerSliceIdSupport* base_id_support, const std::vector<int>& domainIdToDomainIndex)
{
    if ((base_id_support != NULL) && (data.size() > 1)) {
        // Convert the global EVP_IdGWID to local EVP_IdGWID for the given pattern
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int>::iterator iter = data.begin();
        int num_slices = *iter; ++iter;
        if (iter == data.end()) return (false);
        for (int slice_index = 0; ((slice_index < num_slices) && (iter != data.end())); ++slice_index) {
            UTLDigitalSlice slice(*iter); 
            int slice_data_ratio = slice.GetDataRatio();
	    int domainId = slice.GetDomainId();
	    if (domainId < 0 || domainId >= domainIdToDomainIndex.size()) return false;
	    int domainIndex = domainIdToDomainIndex[domainId];
	    UTLDigitalSlice lslice(domainIndex, slice_data_ratio);
	    (*iter) = (int)lslice;
	    ++iter;
            for (int dr_phase = 0; ((dr_phase < slice_data_ratio) && (iter != data.end())); ++dr_phase) {
                int global_id = (*iter);
                int local_id = base_id_support->GetLocalId(global_id);
                // Replace the global_id with local_id
                (*iter) = local_id;
                ++iter;
            } // for (int dr_phase = 0; ...)
        } // for (int slice_index = 0; ...)
        return (true);
    }
    return (false);
}

// ---------------------------------------------------------------------------

bool EVP_DomainGWID::
ConvertLocalIdToGlobalId(std::vector<unsigned int>& data, const EVP_PerSliceIdSupport* base_id_support, const std::vector<int>& domainIndexToDomainId)
{
    if ((base_id_support != NULL) && (data.size() > 1)) {
        // Convert the local EVP_IdGWID to global EVP_IdGWID for the given pattern
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int>::iterator iter = data.begin();
        int num_slices = *iter; ++iter;
        if (iter == data.end()) return (false);
        for (int slice_index = 0; ((slice_index < num_slices) && (iter != data.end())); ++slice_index) {
            UTLDigitalSlice slice(*iter); 
	    int domainIndex = slice.GetDomainId();
	    if (domainIndex < 0 || domainIndex >= domainIndexToDomainId.size()) return false;
	    int domainId = domainIndexToDomainId[domainIndex];
            int slice_data_ratio = slice.GetDataRatio();
	    UTLDigitalSlice gslice(domainId, slice_data_ratio);
	    (*iter) = (int)gslice;
	    ++iter;

            for (int dr_phase = 0; ((dr_phase < slice_data_ratio) && (iter != data.end())); ++dr_phase) {
                int local_id = (*iter);
                int global_id = base_id_support->GetGlobalId(local_id);
                // Replace the local_id with global_id
                (*iter) = global_id;
                ++iter;
            } // for (int dr_phase = 0; ...)
        } // for (int slice_index = 0; ...)
        return (true);
    }
    return (false);
}

// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

void EVP_DomainGWID::
DisableCache()
{
    m_CacheEnabled = false;
    m_IdLookupTable = NULL;
}

// ---------------------------------------------------------------------------

#else // #if !defined(STAND_ALONE)

void EVP_DomainGWID::
SetIdLookupTable(EVP_IDLookupTable* id_table)
{
    EVP_DomainGWID::m_IdLookupTable = id_table;
}

#endif // #if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

void EVP_DomainGWID::
DebugDump(FILE *fp, int indent) const
{
    EVP_ID_Type type = GetType();
    if (type != EVP_ID_DOMAIN_GWID) {
        fprintf(fp, "%sDOMAIN_GWID %d (0x%08x) is Invalid\n", EV_NS(BaseSharedObject::Indent(indent)), GetIdIndex(), GetID());
    }
    else {
        EVP_IDLookupTable* lookupTable = EVP_DomainGWID::GetIdLookupTable();
        int dataSize = 0;
        const int* ids = (const int*)(lookupTable->GetData(*this, dataSize));
        if (dataSize == 0) {
            fprintf(fp, "%sDOMAIN_GWID %d (0x%08x) is not being used.\n", EV_NS(BaseSharedObject::Indent(indent)), GetIdIndex(), GetID());
        }
        else {
            fprintf(fp, "%sDOMAIN_GWID %d (0x%08x) has the following array of GWIDs: [ ", EV_NS(BaseSharedObject::Indent(indent)), GetIdIndex(), GetID());
            for (int i = 0; i < dataSize; ++i) {
                if (i > 0) fprintf(fp, ", ");
                fprintf(fp, "%d (0x%08x)", ids[i], ids[i]);
            }
            fprintf(fp, " ]\n");
        }
    }
}

// ---------------------------------------------------------------------------

EVP_IDLookupTable* EVP_DomainGWID::
GetIdLookupTable()
{
    EVP_IDLookupTable* lookupTable = NULL;
#if defined(STAND_ALONE)
    lookupTable = EVP_DomainGWID::m_IdLookupTable;
#else
    return ((m_CacheEnabled == true) ? EVP_DomainGWID::m_IdLookupTable : &(EV_CURTP->Stage2()->GetDomainGwIdTable()));
#endif
    return (lookupTable);
}

//==============================================================================
//==============================================================================
