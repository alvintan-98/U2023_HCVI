//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: EVP_VectorId.cxx
// Created: Mar 12, 1998
// Description:
//

#include <UTLCommonDigitalSupport.h>

#ifndef EVP_IDLOOKUP_HXX
#endif

#if !defined (STAND_ALONE)
#ifndef TESTPROG_TRIL_HXX
#include <TestProg_TRIL.hxx>
#endif

#if !defined(PATTERNGROUP_HXX)
#endif


#else

#if !defined(PATTERNGROUPSUPPORT_HXX)
#include <PatternGroupSupport.hxx>
#endif

#endif // !defined (STAND_ALONE)



// ---------------------------------------------------------------------------
// Default EVP_VectorID constructor (create invalid EVP_VectorID)
// ---------------------------------------------------------------------------
EVP_VectorID::
EVP_VectorID(): EVP_BaseID()
{
  
}

// ---------------------------------------------------------------------------
// Create a VectorID based on the ID value that represents that VectorID.
// ---------------------------------------------------------------------------
EVP_VectorID::
EVP_VectorID(int vectorid_value): EVP_BaseID(vectorid_value)
{
}


// ---------------------------------------------------------------------------
// Create an EVP_VectorID from a integer that represents the index in the 
// EVP_IDLookupTable.
// ---------------------------------------------------------------------------
EVP_VectorID::
EVP_VectorID(int index,  EVP_ID_Type id_type) : EVP_BaseID(index, id_type)
{
}



// ---------------------------------------------------------------------------
// Creates a Vectorid for the specified nameid and headerid. This method will 
// check to see if this combination already exist in the VectorID table, if it
// does it will return the id, if not the data will be submited to the table
// and a new id will be created.
// ---------------------------------------------------------------------------

EVP_VectorID::
EVP_VectorID(const EV_WFTNameId& nameid, 
	     const EV_HeaderId& headerid, 
             int domain_gwid)

{
  // make sure the domain_gwid is small enough to fit in the vectorid (24bits)
  tr_assert(domain_gwid < 0xFFFFFF);
  
  // make sure the wftnameid is small enough to fit in the vectorid (16bits)
  int nameidv = (int)nameid;
  tr_assert(nameidv < 0xFFFF);

  // make sure the headerid is small enough to fit in the vectorid (16bits)
  int headeridv = (int)headerid;
  tr_assert(headeridv < 0xFFFF);

  EVP_IDLookupTable& vectorid_table = *GetVIdTable();

  EVP_VectorID_Data vectorid_data;
  vectorid_data.component_data.odd_wftnameid = (int)EV_WFTNameId();

  vectorid_data.component_data.wftnameid = nameid.GetNameIdValue();
  vectorid_data.component_data.dummy = domain_gwid;
  vectorid_data.component_data.shid = headeridv;

  EVP_BaseID vectorid = vectorid_table.Submit(vectorid_data.data[0], vectorid_data.data[1]);
  ID = vectorid.GetID();
  
}


// ---------------------------------------------------------------------------
// Destructs the EVP_VectorID object (just removes the memory used by the ID, does
// not affet the contents of the EVP_IDLookupData, or the EVP_IDLookupTable.
// ---------------------------------------------------------------------------
EVP_VectorID::
~EVP_VectorID()
{
}

// ---------------------------------------------------------------------------
// Copy constructor, create a EVP_VectorID from another one.
// ---------------------------------------------------------------------------
EVP_VectorID::
EVP_VectorID(const EVP_VectorID& obj): EVP_BaseID(obj)
{
}

// ---------------------------------------------------------------------------
// Create and EVP_VectorID from and EVP_BaseID
// ---------------------------------------------------------------------------
EVP_VectorID::
EVP_VectorID(const EVP_BaseID& base_obj): EVP_BaseID(base_obj)
{
}

#if !defined (STAND_ALONE)

//----------------------------------------------------------------------------
// EnableCache (enable caching the LookupTable pointer), only to be used during
// pattern compile.
//----------------------------------------------------------------------------
void EVP_VectorID::
EnableCache()
{
  cache_enabled = TRUE;
  lookup_table =  GetVectorIdTableTestProg();
}

//----------------------------------------------------------------------------
// DisableCache (disable caching the LookupTable pointer, only to be used during
// pattern compile.
//----------------------------------------------------------------------------
void EVP_VectorID::
DisableCache()
{
  cache_enabled = FALSE;
  lookup_table = NULL;
}


//----------------------------------------------------------------------------
// Returns a pointer to the current (normal mode) lookup table by reading
// it from the test prog object.
//----------------------------------------------------------------------------

#ifndef EVP_DO_EVP_VectorID_INLINES
EVP_IDLookupTable* EVP_VectorID::
GetVectorIdTableTestProg()
{
  return  &(EV_CURTP->Stage2()->GetVectorIDTable());
}
#endif


//----------------------------------------------------------------------------
// Returns a pointer to the current (normal mode) lookup table.
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_VectorID_INLINES
EVP_IDLookupTable* EVP_VectorID::
GetVectorIdTable()
{
  return (cache_enabled) ? EVP_VectorID::lookup_table : GetVectorIdTableTestProg();
}
#endif

#else
//----------------------------------------------------------------------------
// Returns a pointer to the current (normal mode) lookup table.
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_VectorID_INLINES
EVP_IDLookupTable* EVP_VectorID::
GetVectorIdTable()
{
  return SAC_TestProg::GetVectorIdTable();
}
#endif 



#endif // !defined (STAND_ALONE)


// ---------------------------------------------------------------------------
// return the vectorid table based on the mode.
// ---------------------------------------------------------------------------
EVP_IDLookupTable* EVP_VectorID::
GetVIdTable() const

{
  EVP_IDLookupTable* vectorid_table = NULL;
#if defined (STAND_ALONE)
  vectorid_table = GetVectorIdTable();
#else
  vectorid_table = GetVectorIdTable();
#endif // defined (STAND_ALONE)

return vectorid_table;
}



// ---------------------------------------------------------------------------
// Returns the SignalHeaderID for this VectorID. 
// ---------------------------------------------------------------------------
EV_HeaderId EVP_VectorID::
GetHeaderID() const
{
  EVP_IDLookupTable& vectorid_table = *GetVIdTable();
  EVP_VectorID_Data vectorid_data;

  // get the data from the lookup table
  unsigned int data1=0, data2=0;
  int status = vectorid_table.GetData(*this, data1, data2);
  if (status != 0)
    // error in getting the data, return invalid ids
    return EV_HeaderId();

  vectorid_data.data[0] = data1;
  vectorid_data.data[1] = data2;

  if (vectorid_data.component_data.shid == 0xFFFF)
    return EV_HeaderId();
  else
    return  EV_HeaderId(vectorid_data.component_data.shid);
}

// ---------------------------------------------------------------------------
// Returns the IdGWID for this VectorID. 
// ---------------------------------------------------------------------------
EVP_IdGWID EVP_VectorID::
GetIdGWID() const
{
  EVP_IDLookupTable& vectorid_table = *GetVIdTable();
  EVP_VectorID_Data vectorid_data;

  // get the data from the lookup table
  unsigned int data1=0, data2=0;
  int status = vectorid_table.GetData(*this, data1, data2);
  if (status != 0)
    // error in getting the data, return invalid ids
    return EVP_IdGWID();

  vectorid_data.data[0] = data1;
  vectorid_data.data[1] = data2;

  if (vectorid_data.component_data.dummy == 0xFFFF)
    return EVP_IdGWID();
  EVP_DomainGWID domain_gwid(vectorid_data.component_data.dummy, EVP_ID_DOMAIN_GWID);
  // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
  std::vector<unsigned int> id_vector = domain_gwid.GetData();
  if (id_vector.size() > 0) {
      std::vector<unsigned int>::const_iterator iter = id_vector.begin();
      unsigned int num_slices = *iter; ++iter;
      if (iter == id_vector.end()) return EVP_IdGWID();
      for (int si = 0; ((si < num_slices) && (iter != id_vector.end())); ++si) {
          UTLDigitalSlice slice(*iter); ++iter;
          int slice_data_ratio = slice.GetDataRatio();
          if (slice_data_ratio == 1) {
              return EVP_IdGWID(*iter);
          }
          else {
              iter += slice_data_ratio;
          }
      }
  }
  return EVP_IdGWID();
}

// ---------------------------------------------------------------------------
// Returns the IdGWID for this VectorID.
// ---------------------------------------------------------------------------
EVP_DomainGWID EVP_VectorID::
GetDomainGWID() const
{
  EVP_IDLookupTable& vectorid_table = *GetVIdTable();
  EVP_VectorID_Data vectorid_data;

  // get the data from the lookup table
  unsigned int data1=0, data2=0;
  int status = vectorid_table.GetData(*this, data1, data2);
  if (status != 0)
    // error in getting the data, return invalid ids
    return EVP_DomainGWID();

  vectorid_data.data[0] = data1;
  vectorid_data.data[1] = data2;

  if (vectorid_data.component_data.dummy == 0xFFFF)
    return EVP_DomainGWID();
  else
    return  EVP_DomainGWID(vectorid_data.component_data.dummy, EVP_ID_DOMAIN_GWID);
}

#if !defined(STAND_ALONE)

// ---------------------------------------------------------------------------
// Returns the contents of the data that was stored in this VectorID.
// ---------------------------------------------------------------------------
void EVP_VectorID::
GetData (EV_WFTNameId& nameid, EV_HeaderId& shid) const
{

  EVP_IDLookupTable& vectorid_table = *GetVIdTable();
  EVP_VectorID_Data vectorid_data;

  // get the data from the lookup table
  unsigned int data1=0, data2=0;

  shid =  EV_HeaderId(); 
  nameid = EV_WFTNameId();

  int status = vectorid_table.GetData(*this, data1, data2);
  if (status != 0)
      return;

  vectorid_data.data[0] = data1;
  vectorid_data.data[1] = data2;


  if (vectorid_data.component_data.wftnameid != 0xFFFF)
    nameid =  EV_WFTNameId(vectorid_data.component_data.wftnameid);

 
  if (vectorid_data.component_data.shid != 0xFFFF)
    shid = EV_HeaderId(vectorid_data.component_data.shid);

}
#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------
// Returns the contents of the data that was stored in this VectorID.
// ---------------------------------------------------------------------------
void EVP_VectorID::
GetData (EV_WFTNameId& nameid, EV_HeaderId& shid, EVP_DomainGWID& domain_gwid) const
{

  EVP_IDLookupTable& vectorid_table = *GetVIdTable();
  EVP_VectorID_Data vectorid_data;

  // get the data from the lookup table
  unsigned int data1=0, data2=0;

  shid =  EV_HeaderId(); 
  nameid = EV_WFTNameId();
  domain_gwid = EVP_DomainGWID();

  int status = vectorid_table.GetData(*this, data1, data2);
  if (status != 0)
      return;

  vectorid_data.data[0] = data1;
  vectorid_data.data[1] = data2;

  if (vectorid_data.component_data.wftnameid != 0xFFFF)
    nameid =  EV_WFTNameId(vectorid_data.component_data.wftnameid);
 
  if (vectorid_data.component_data.shid != 0xFFFF)
    shid = EV_HeaderId(vectorid_data.component_data.shid);

  if (vectorid_data.component_data.dummy!= 0xFFFF)
    domain_gwid = EVP_DomainGWID(vectorid_data.component_data.dummy, EVP_ID_DOMAIN_GWID);
}


// ---------------------------------------------------------------------------
// Returns the WFTNameId for this VectorID. 
// ---------------------------------------------------------------------------
EV_WFTNameId EVP_VectorID::
GetWFTNameId() const
{
  EVP_IDLookupTable& vectorid_table = *GetVIdTable();
  EVP_VectorID_Data vectorid_data;

  // get the data from the lookup table
  unsigned int data1=0, data2=0;
  int status = vectorid_table.GetData(*this, data1, data2);
  if (status != 0)
    // error in getting the data, return invalid ids
    return EV_WFTNameId();
  
  vectorid_data.data[0] = data1;
  vectorid_data.data[1] = data2;

  if (vectorid_data.component_data.wftnameid == 0xFFFF)
    return EV_WFTNameId();

  else
    return  EV_WFTNameId(vectorid_data.component_data.wftnameid);
}

// ---------------------------------------------------------------------------
// Returns the WFTNameId for this VectorID. 
// ---------------------------------------------------------------------------
int EVP_VectorID::
GetWFTNameIdValue() const
{
  return (int)GetWFTNameId();
}

// ---------------------------------------------------------------------------
// Returns the WFTName that represents this VectorID.  For Normal mode patterns
// the WFTName returned will be the WFTRef Name programed for that pin. For
// MuxMode/MultiState patterns the name will be the last name in the group/pair.
// This name is used to create the WFTid.
// ---------------------------------------------------------------------------
const char* EVP_VectorID::
GetWFTName() const

{
  const char* wftname = NULL;
  EV_WFTNameId nameid = GetWFTNameId();
  wftname = nameid.GetName();
  return wftname;
}


#if !defined (STAND_ALONE)






// ---------------------------------------------------------------------------
//  Display the contents of the VectorID
// ---------------------------------------------------------------------------  
void EVP_VectorID::
DebugDump(FILE* file, int indent, int) const
{
  EVP_ID_Type type = GetType();
  if (type != EVP_ID_VectorID)
    fprintf(file, "VectorID %d is Invalid \n", this->parts.id_index);
  else
    {
      EV_WFTNameId nameid;
      EV_HeaderId headerid;
      EVP_DomainGWID domain_gwid;

      GetData(nameid, headerid, domain_gwid);
      
      fprintf(file, "%sVectorID %d = WFTNameId = %d (%s), HeaderId %d (%s),  DomainGwidId %d\n", 
              EV_NS(BaseSharedObject::Indent(indent)), this->parts.id_index, 
              (int)nameid, EV_NS(nameid.GetName()), (int)headerid, EV_NS(headerid.GetHeader()->GetName()),
              domain_gwid.GetID());
    }
}
#endif // !defined (STAND_ALONE)

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:








