//   The EVP_PSELId class contains an array of pattern selects per pin. On pattern select field per pin.

#include <UTLCommonDigitalSupport.h>
#include <PatternLV_Support.hxx> 

bool EVP_PSELId::m_cacheEnabled = false;
EVP_IDLookupTable* EVP_PSELId::m_patSelLookupTable = NULL;

#if !defined (STAND_ALONE)
#ifndef TESTPROG_TRIL_HXX
#include <TestProg_TRIL.hxx>
#endif

#if !defined(PATTERNGROUP_HXX)
#endif

#endif // !defined (STAND_ALONE)

// Default constructor
EVP_PSELId::EVP_PSELId() : EVP_BaseID()
{
}

// Constructor with the content
EVP_PSELId::EVP_PSELId(const int *selects, int num_selects) : EVP_BaseID()
{
	EVP_IDLookupTable* lookup_table = GetPSelTable();
	if ( lookup_table ) {
		const EVP_BaseID& pselid = lookup_table->Submit(selects, num_selects* sizeof(int));
		ID = pselid.GetID();
	}
}

// Constructor with the content
EVP_PSELId::EVP_PSELId(const std::vector<int>& selects) : EVP_BaseID()
{
    EVP_IDLookupTable* lookup_table = GetPSelTable();
    if (lookup_table != NULL) {
        const EVP_BaseID& pselid = lookup_table->Submit(selects.data(), selects.size() * sizeof(int));
        ID = pselid.GetID();
    }
}

// Constructor base of the full ID (index and type encoded)
EVP_PSELId::EVP_PSELId(int id_value) : EVP_BaseID(id_value)
{
}

// Construct based of the index and type
EVP_PSELId::EVP_PSELId(int index, EVP_ID_Type type) : EVP_BaseID(index, type)
{

}
// Destructor
EVP_PSELId::~EVP_PSELId()
{
}

// Get the data based of specified pin
UTL::PatSelField EVP_PSELId::GetData(int pin) const
{
	EVP_IDLookupTable* lookupTable = GetPSelTable();

	int dataSize = 0;
	int* lValues = (int*)lookupTable->GetData(*this, dataSize);
	if ( lValues != NULL ) {
		int numElements = dataSize/sizeof(int);
		if ( pin < numElements )
			return (UTL::PatSelField)(lValues[pin]);
	}
	return UTL::InvalidPatSel;
}

std::vector<int> EVP_PSELId::GetData() const
{
    EVP_IDLookupTable* lookupTable = GetPSelTable();
    int dataSize = 0;
    int* lValues = (int*)(lookupTable->GetData(*this, dataSize));
    if (lValues != NULL) {
        return (std::vector<int>(lValues, lValues + (dataSize / sizeof(int))));
    }
    static std::vector<int> emptyVector;
    return (emptyVector);
}

#if !defined (STAND_ALONE)

//----------------------------------------------------------------------------
// Returns a pointer to the lookup table. This pointer is returned from
// the cached copy, if caching is enabled, if not is is returned by reading
// it from the test prog object.
//----------------------------------------------------------------------------
EVP_IDLookupTable* EVP_PSELId::GetPSelTable()
{
	return (m_cacheEnabled ? EVP_PSELId::m_patSelLookupTable : &(EV_CURTP->Stage2()->GetPSELIdTable()));
}

// ---------------------------------------------------------------------------
//  Display the contents of the PSELId object.
// ---------------------------------------------------------------------------
void EVP_PSELId::DebugDump(FILE *fp, int indent) const
{
	EVP_ID_Type type = GetType();

	const char *alias_str = NULL;
	int num_values = 0;
	int* out_values = NULL;
	if ( type != EVP_ID_PSelID ) {
		fprintf(fp, "%sPSEL = 0x%08x is Invalid \n", EV_NS(BaseSharedObject::Indent(indent)), GetID());
	} else {
		std::vector<int> pPatSelList = GetData();
		int length = pPatSelList.size();
		if ( length == 0 ) {
			fprintf(fp, "%sPSEL = 0x%08x is not being used.\n", EV_NS(BaseSharedObject::Indent(indent)), GetID());
			return;
		} else {
			fprintf(fp, "%sPSEL = 0x%08x (IdIndex = %d) has the following array of pattern select ids: \n", EV_NS(BaseSharedObject::Indent(indent)), GetID(), GetIdIndex());
			for (int i = 0; i < length; i++) {
				//TBD::LRS Add pin name to this output
				fprintf (fp, "%sPSELId[%d]= %d\n", EV_NS(BaseSharedObject::Indent(indent+1)), i, pPatSelList[i]);
			}
		}
	}
}

#endif // !defined (STAND_ALONE)

#if defined(STAND_ALONE)
//----------------------------------------------------------------------------
// Returns a pointer to the lookup table. This pointer is returned from
// the cached copy, if caching is enabled, if not is is returned by reading
// it from the test prog object.
//----------------------------------------------------------------------------
EVP_IDLookupTable* EVP_PSELId::GetPSelTable()
{
	return EVP_PSELId::m_patSelLookupTable;
}

//----------------------------------------------------------------------------
// Set the pointer to the IdPSelTable, for the StandAlone compiler.
//----------------------------------------------------------------------------
void EVP_PSELId::SetPSelIdTable(EVP_IDLookupTable* id_psels)
{
	EVP_PSELId::m_patSelLookupTable = id_psels;
}
#endif //defined(STAND_ALONE)

//==============================================================================
// Class: EVP_DomainPSelId
//==============================================================================

// Static class member initialization
bool EVP_DomainPSelId::m_CacheEnabled = false;
EVP_IDLookupTable* EVP_DomainPSelId::m_IdLookupTable = NULL;

// ---------------------------------------------------------------------------

// Default constructor (used for creating array of DomainPSelId)
EVP_DomainPSelId::
EVP_DomainPSelId() :
    EVP_BaseID()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

// Constructor with the content
EVP_DomainPSelId::
EVP_DomainPSelId(const int *ids, int num_ids) :
    EVP_BaseID()
{
    EVP_IDLookupTable* lookup_table = EVP_DomainPSelId::GetIdLookupTable();
    if (lookup_table != NULL) {
        const EVP_BaseID& domainPSelId = lookup_table->Submit(ids, num_ids * sizeof(int));
        ID = domainPSelId.GetID();
    }
}

// ---------------------------------------------------------------------------

// Constructor with the content
EVP_DomainPSelId::
EVP_DomainPSelId(const std::vector<unsigned int>& data) :
    EVP_BaseID()
{
    EVP_IDLookupTable* lookup_table = EVP_DomainPSelId::GetIdLookupTable();
    if (lookup_table != NULL) {
        const EVP_BaseID& domainPSelId = lookup_table->Submit(data.data(), data.size() * sizeof(int));
        ID = domainPSelId.GetID();
    }
}

// ---------------------------------------------------------------------------

// Constructor base of the full ID (index and type encoded)
EVP_DomainPSelId::
EVP_DomainPSelId(int id_value) :
    EVP_BaseID(id_value)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

// Construct based of the index and type
EVP_DomainPSelId::
EVP_DomainPSelId(int index, EVP_ID_Type type) :
    EVP_BaseID(index, type)
{
    if (type != EVP_ID_DOMAIN_PSELID) {
        (*this) = EVP_DomainPSelId();
    }
}

// ---------------------------------------------------------------------------

// Destructor
EVP_DomainPSelId::
~EVP_DomainPSelId()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

std::vector<unsigned int> EVP_DomainPSelId::
GetPSelIds(const UTLDigitalSlice& slice) const
{
    EVP_IDLookupTable* lookupTable = EVP_DomainPSelId::GetIdLookupTable();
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

std::vector<unsigned int> EVP_DomainPSelId::
GetData() const
{
    EVP_IDLookupTable* lookupTable = EVP_DomainPSelId::GetIdLookupTable();
    int dataSize = 0;
    unsigned int* lValues = (unsigned int*)(lookupTable->GetData(*this, dataSize));
    if (lValues != NULL) {
        return (std::vector<unsigned int>(lValues, lValues + (dataSize / sizeof(int))));
    }
    static std::vector<unsigned int> emptyVector;
    return (emptyVector);
}

// ---------------------------------------------------------------------------

bool EVP_DomainPSelId::
ConvertGlobalIdToLocalId(std::vector<unsigned int>& data, const EVP_PerSliceIdSupport* base_id_support, const std::vector<int>& domainIdToDomainIndex)
{
    if ((base_id_support != NULL) && (data.size() > 1)) {
        // Convert the global EVP_PSELId to local EVP_PSELId for the given pattern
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

bool EVP_DomainPSelId::
ConvertLocalIdToGlobalId(std::vector<unsigned int>& data, const EVP_PerSliceIdSupport* base_id_support, const std::vector<int>& domainIndexToDomainId)
{
    if ((base_id_support != NULL) && (data.size() > 1)) {
        // Convert the local EVP_PSELId to global EVP_PSELId for the given pattern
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

void EVP_DomainPSelId::
SetIdLookupTable(EVP_IDLookupTable* id_table)
{
    EVP_DomainPSelId::m_IdLookupTable = id_table;
}

#endif // #if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

void EVP_DomainPSelId::
DebugDump(FILE *fp, int indent) const
{
    EVP_ID_Type type = GetType();
    if (type != EVP_ID_DOMAIN_PSELID) {
        fprintf(fp, "%sDOMAIN_PSELID %d (0x%08x) is Invalid\n", EV_NS(BaseSharedObject::Indent(indent)), GetIdIndex(), GetID());
    }
    else {
        EVP_IDLookupTable* lookupTable = EVP_DomainPSelId::GetIdLookupTable();
        int dataSize = 0;
        const int* ids = (const int*)(lookupTable->GetData(*this, dataSize));
        int dataSizeInInt = dataSize / sizeof(int);
        if (dataSizeInInt == 0) {
            fprintf(fp, "%sDOMAIN_PSELID %d (0x%08x) is not being used.\n", EV_NS(BaseSharedObject::Indent(indent)), GetIdIndex(), GetID());
        }
        else {
            fprintf(fp, "%sDOMAIN_PSELID %d (0x%08x) has the following array of PSelIds: [ ", EV_NS(BaseSharedObject::Indent(indent)), GetIdIndex(), GetID());
            for (int i = 0; i < dataSizeInInt; ++i) {
                if (i > 0) fprintf(fp, ", ");
                fprintf(fp, "%d (0x%08x)", ids[i], ids[i]);
            }
            fprintf(fp, " ]\n");
        }
    }
}

// ---------------------------------------------------------------------------

EVP_IDLookupTable* EVP_DomainPSelId::
GetIdLookupTable()
{
    EVP_IDLookupTable* lookupTable = NULL;
#if defined(STAND_ALONE)
    lookupTable = EVP_DomainPSelId::m_IdLookupTable;
#else
    return ((m_CacheEnabled == true) ? EVP_DomainPSelId::m_IdLookupTable : &(EV_CURTP->Stage2()->GetDomainPSelIdTable()));
#endif
    return (lookupTable);
}

//==============================================================================
//==============================================================================
