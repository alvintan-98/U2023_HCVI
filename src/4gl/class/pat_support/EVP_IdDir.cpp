//   
// Copyright (C) Trillium A Division of LTX-Credence 2009
//               ALL RIGHTS RESERVED
//
// Author: Linda Schaefer
// Module: EVP_IdDir.cxx
// Created: May 2013
// Description: 
//
//   Contains the EVP_IdDir class. This class is used by the MPT translation routines
//   The EVP_IdDir class contains an array of AliasGroupIds and a WFTRefId.  A single
//   IdDir will be assigned to each vector.

#include <UTLCommonDigitalSupport.h>
#include <PatternLV_Support.hxx> 
bool EVP_IdDir::cache_enabled = false;
EVP_IDLookupTable* EVP_IdDir::IdDir_lookup_table = NULL;

#if !defined (STAND_ALONE)
#ifndef TESTPROG_TRIL_HXX
#include <TestProg_TRIL.hxx>
#endif

#if !defined(PATTERNGROUP_HXX)
#endif

#else 
#endif // !defined (STAND_ALONE)


//----------------------------------------------------------------------------
// Create an Empty EVP_IdDir
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdDir_INLINES
EVP_IdDir::EVP_IdDir(): EVP_BaseID() {}
#endif


//----------------------------------------------------------------------------
// Create an EVP_IdDir from the ID value 
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdDir_INLINES
EVP_IdDir::EVP_IdDir(int IdDir_value ) : EVP_BaseID(IdDir_value) {}
#endif

// ---------------------------------------------------------------------------
// Create an EVP_IdDir from an integer that represents the index and
// type data for the IdDir. 
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdDir_INLINES
EVP_IdDir::EVP_IdDir(int index,  EVP_ID_Type id_type) : EVP_BaseID(index, id_type) {}
#endif

//----------------------------------------------------------------------------
// TBD:  Copy constructor - Create an EVP_IdDir from another one 
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdDir_INLINES
EVP_IdDir::EVP_IdDir(const EVP_IdDir& obj) : EVP_BaseID(obj) {}
#endif


//----------------------------------------------------------------------------
// Destructor
//----------------------------------------------------------------------------
EVP_IdDir::~EVP_IdDir()
{
}

//----------------------------------------------------------------------------
// Create an EVP_IdDir with the specified list of values. 
// We end up with the Keep Alive setting on the end of the dir array.
// Caller is responsible for pre-sizing the integer array to make room for 
// one extra element for tacking keep alive on the end.
//----------------------------------------------------------------------------
EVP_IdDir::EVP_IdDir(int keepAlive, int* dirs, int count ) : EVP_BaseID() 
{
    EVP_IDLookupTable* lookup_table = GetIdDirTable();

    int num_values = count + 1; 

    dirs[count] = keepAlive; 
   
    const EVP_BaseID& dirid = lookup_table->Submit(dirs, num_values * sizeof(int));
    ID = dirid.GetID();
}        

//----------------------------------------------------------------------------
// Create an EVP_IdDir with the specified list of values.
// We end up with the Keep Alive setting on the end of the dir array.
// Caller is responsible for adding the KeepAlive flag at the end.
//----------------------------------------------------------------------------
EVP_IdDir::EVP_IdDir(const std::vector<int>& selects) : EVP_BaseID()
{
    EVP_IDLookupTable* lookup_table = GetIdDirTable();
    if (lookup_table != NULL) {
        const EVP_BaseID& dirid = lookup_table->Submit(selects.data(), selects.size() * sizeof(int));
        ID = dirid.GetID();
    }
}

//----------------------------------------------------------------------------
// Returns direction enum contained in Dir. 
//----------------------------------------------------------------------------
int EVP_IdDir::
GetData(int pin) const  
{
  EVP_IDLookupTable* lookup_table = GetIdDirTable();

  // get the list of values
  int data_size;
  int* lvalues = (int*)lookup_table->GetData(*this,data_size);
  if (lvalues == NULL) 
      return -1;
  int num_elements = (data_size/sizeof(int)) - 1;  
  if (pin > num_elements)
      return -1;
  else
      return lvalues[pin];
}

//----------------------------------------------------------------------------
// Returns an vector of integers for the current DirId.
// NOTE: The last element in this array is set for keep alive.
//----------------------------------------------------------------------------
std::vector<int> EVP_IdDir::
GetData() const
{
    EVP_IDLookupTable* lookup_table = GetIdDirTable();
    int dataSize = 0;
    int* lValues = (int*)(lookup_table->GetData(*this, dataSize));
    if (lValues != NULL) {
	return (std::vector<int>(lValues, lValues + (dataSize / sizeof(int))));
    }
    static std::vector<int> emptyVector;
    return (emptyVector);
}


#if !defined (STAND_ALONE)

#ifndef EVP_DO_EVP_IdDir_INLINES
//----------------------------------------------------------------------------
// Returns a pointer to the lookup table. This pointer is returned from 
// the cached copy, if caching is enabled, if not is is returned by reading 
// it from the test prog object.
//----------------------------------------------------------------------------
EVP_IDLookupTable* EVP_IdDir::GetIdDirTable() 
{  
    return ((cache_enabled) ? EVP_IdDir::IdDir_lookup_table : &(EV_CURTP->Stage2()->GetIdDirTable())); 
}
#endif // EVP_DO_EVP_IdDir_INLINES

#endif // !defined (STAND_ALONE)


#if defined(STAND_ALONE)
//----------------------------------------------------------------------------
// Returns a pointer to the lookup table. This pointer is returned from 
// the cached copy, if caching is enabled, if not is is returned by reading 
// it from the test prog object.
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdDir_INLINES
EVP_IDLookupTable* EVP_IdDir::GetIdDirTable() 
{  
  return EVP_IdDir::IdDir_lookup_table;
}
#endif // EVP_DO_EVP_IdDir_INLINES


//----------------------------------------------------------------------------
// Set the pointer to the IdDirTable, for the StandAlone compiler.
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IdDir_INLINES
void EVP_IdDir::SetIdDirTable(EVP_IDLookupTable* id_dirs) 
{ 
    EVP_IdDir::IdDir_lookup_table = id_dirs;
}
#endif // EVP_DO_EVP_IdDir_INLINES

#endif  // STAND_ALONE

#if !defined (STAND_ALONE)

// ---------------------------------------------------------------------------
//  Display the contents of the IdDir object.
// ---------------------------------------------------------------------------
void EVP_IdDir::
DebugDump(FILE* file, int indent) const
{
    EVP_ID_Type type = GetType();
    if (type != EVP_ID_PDIR) {
        fprintf(file, "%sDirectionId %d is Invalid \n", EV_NS(BaseSharedObject::Indent(indent)),GetID());
        return;
    }
    if (type == EVP_ID_PDIR) {
        std::vector<int> out_values = GetData();
        int num_values = out_values.size();
        if (num_values == 0) {
            fprintf (file, "%sDirectionId = %d is not being used.\n", EV_NS(BaseSharedObject::Indent(indent)), GetID());
	    return;
        }
        else {
            fprintf (file, "%sIdDir = 0x%08x (IdIndex = %d) and the following direction ids: \n", EV_NS(BaseSharedObject::Indent(indent)), GetID(), GetIdIndex());
            for (int i = 0; i < num_values-1; i++) {
               fprintf (file, "%sdirectionid[%d]= %d\n", EV_NS(BaseSharedObject::Indent(indent+1)), i, out_values[i]);
            }
            fprintf (file, "%sKeepAlive bit is %d\n", EV_NS(BaseSharedObject::Indent(indent+1)),  out_values[num_values-1]);
        }
    }
}

#endif 
//==============================================================================
// Class: EVP_DomainDirId
//==============================================================================

// Static class member initialization
bool EVP_DomainDirId::m_CacheEnabled = false;
EVP_IDLookupTable* EVP_DomainDirId::m_IdLookupTable = NULL;

// ---------------------------------------------------------------------------

// Default constructor (used for creating array of DomainDirId)
EVP_DomainDirId::
EVP_DomainDirId() :
    EVP_BaseID()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

// Constructor with the content
EVP_DomainDirId::
EVP_DomainDirId(const int *ids, int num_ids) :
    EVP_BaseID()
{
    EVP_IDLookupTable* lookup_table = EVP_DomainDirId::GetIdLookupTable();
    if (lookup_table != NULL) {
        const EVP_BaseID& domainDirId = lookup_table->Submit(ids, num_ids * sizeof(int));
        ID = domainDirId.GetID();
    }
}

// ---------------------------------------------------------------------------

// Constructor with the content
EVP_DomainDirId::
EVP_DomainDirId(const std::vector<unsigned int>& data) :
    EVP_BaseID()
{
    EVP_IDLookupTable* lookup_table = EVP_DomainDirId::GetIdLookupTable();
    if (lookup_table != NULL) {
        const EVP_BaseID& domainDirId = lookup_table->Submit(data.data(), data.size() * sizeof(int));
        ID = domainDirId.GetID();
    }
}

// ---------------------------------------------------------------------------

// Constructor base of the full ID (index and type encoded)
EVP_DomainDirId::
EVP_DomainDirId(int id_value) :
    EVP_BaseID(id_value)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

// Construct based of the index and type
EVP_DomainDirId::
EVP_DomainDirId(int index, EVP_ID_Type type) :
    EVP_BaseID(index, type)
{
    if (type != EVP_ID_DOMAIN_DIRID) {
        (*this) = EVP_DomainDirId();
    }
}

// ---------------------------------------------------------------------------

// Destructor
EVP_DomainDirId::
~EVP_DomainDirId()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

std::vector<unsigned int> EVP_DomainDirId::
GetDirIds(const UTLDigitalSlice& slice) const
{
    EVP_IDLookupTable* lookupTable = EVP_DomainDirId::GetIdLookupTable();
    int dataSize = 0;
    unsigned int* lValues = (unsigned int*)(lookupTable->GetData(*this, dataSize));
    if (lValues != NULL) {
        int sliceDataStart = 1;
        int dataSizeInInt = dataSize / sizeof(int);
        while (sliceDataStart < dataSizeInInt) {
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

std::vector<unsigned int> EVP_DomainDirId::
GetData() const
{
    EVP_IDLookupTable* lookupTable = EVP_DomainDirId::GetIdLookupTable();
    int dataSize = 0;
    unsigned int* lValues = (unsigned int*)(lookupTable->GetData(*this, dataSize));
    if (lValues != NULL) {
        return (std::vector<unsigned int>(lValues, lValues + (dataSize / sizeof(int))));
    }
    static std::vector<unsigned int> emptyVector;
    return (emptyVector);
}

// ---------------------------------------------------------------------------

bool EVP_DomainDirId::
ConvertGlobalIdToLocalId(std::vector<unsigned int>& data, const EVP_PerSliceIdSupport* base_id_support, const std::vector<int>& domainIdToDomainIndex)
{
    if ((base_id_support != NULL) && (data.size() > 1)) {
        // Convert the global EVP_IdDir to local EVP_IdDir for the given pattern
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int>::iterator iter = data.begin();
        int num_slices = *iter; ++iter;
        if (iter == data.end()) return (false);
        for (int slice_index = 0; ((slice_index < num_slices) && (iter != data.end())); ++slice_index) {
            UTLDigitalSlice slice(*iter);
	    int domainId = slice.GetDomainId();
	    if (domainId < 0 || domainId >= domainIdToDomainIndex.size()) return false;
	    int domainIndex = domainIdToDomainIndex[domainId];
            int slice_data_ratio = slice.GetDataRatio();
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

bool EVP_DomainDirId::
ConvertLocalIdToGlobalId(std::vector<unsigned int>& data, const EVP_PerSliceIdSupport* base_id_support, const std::vector<int>& domainIndexToDomainId)
{
    if ((base_id_support != NULL) && (data.size() > 1)) {
        // Convert the local EVP_IdDir to global EVP_IdDir for the given pattern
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

#else // #if !defined(STAND_ALONE)

void EVP_DomainDirId::
SetIdLookupTable(EVP_IDLookupTable* id_table)
{
    EVP_DomainDirId::m_IdLookupTable = id_table;
}

#endif // #if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

void EVP_DomainDirId::
DebugDump(FILE *fp, int indent) const
{
    EVP_ID_Type type = GetType();
    if (type != EVP_ID_DOMAIN_DIRID) {
        fprintf(fp, "%sDOMAIN_DIRID %d (0x%08x) is Invalid\n", EV_NS(BaseSharedObject::Indent(indent)), GetIdIndex(), GetID());
    }
    else {
        EVP_IDLookupTable* lookupTable = EVP_DomainDirId::GetIdLookupTable();
        int dataSize = 0;
        const int* ids = (const int*)(lookupTable->GetData(*this, dataSize));
        int dataSizeInInt = dataSize / sizeof(int);
        if (dataSizeInInt == 0) {
            fprintf(fp, "%sDOMAIN_DIRID %d (0x%08x) is not being used.\n", EV_NS(BaseSharedObject::Indent(indent)), GetIdIndex(), GetID());
        }
        else {
            fprintf(fp, "%sDOMAIN_DIRID %d (0x%08x) has the following array of DirIds: [ ", EV_NS(BaseSharedObject::Indent(indent)), GetIdIndex(), GetID());
            for (int i = 0; i < dataSizeInInt; ++i) {
                if (i > 0) fprintf(fp, ", ");
                fprintf(fp, "%d (0x%08x)", ids[i], ids[i]);
            }
            fprintf(fp, " ]\n");
        }
    }
}

// ---------------------------------------------------------------------------

EVP_IDLookupTable* EVP_DomainDirId::
GetIdLookupTable()
{
    EVP_IDLookupTable* lookupTable = NULL;
#if defined(STAND_ALONE)
    lookupTable = EVP_DomainDirId::m_IdLookupTable;
#else
    return ((m_CacheEnabled == true) ? EVP_DomainDirId::m_IdLookupTable : &(EV_CURTP->Stage2()->GetDomainDirIdTable()));
#endif
    return (lookupTable);
}

//==============================================================================
//==============================================================================
