//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Linda Schaefer
// Module: EVP_AliasGroupId.cxx
// Created: March, 2009
// Description:
//

#ifndef EVP_IDLOOKUP_HXX
#include <EVP_IdLookup.hxx>
#endif

#if !defined (STAND_ALONE)
#ifndef TESTPROG_TRIL_HXX
#include <TestProg_TRIL.hxx>
#endif

#if !defined(PATTERNGROUP_HXX)
#endif

#else
int EVP_AliasGroupID::cache_enabled = FALSE;
EVP_IDLookupTable* EVP_AliasGroupID::lookup_table = NULL;

#endif // !defined (STAND_ALONE)

// ---------------------------------------------------------------------------
// Default EVP_AliasGroup_ID constructor (create invalid EVP_AliasGroupID)
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_AliasGroupID_INLINES
EVP_AliasGroupID::EVP_AliasGroupID(): EVP_BaseID() {}
#endif

// ---------------------------------------------------------------------------
// Create an EVP_AliasGroupID from a 32 integer that represents the index in
// the EVP_IDLookupTable.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_AliasGroupID_INLINES
EVP_AliasGroupID::EVP_AliasGroupID(int aliasgrpid_value) : EVP_BaseID(aliasgrpid_value) {}
#endif

// ---------------------------------------------------------------------------
// Create an EVP_AliasGroupID from an integer that represents the index and
// type data for the AliasGroup. 
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_AliasGroupID_INLINES
EVP_AliasGroupID::EVP_AliasGroupID(int index,  EVP_ID_Type id_type) : EVP_BaseID(index, id_type) {}
#endif

// ---------------------------------------------------------------------------
// Copy constructor, create an EVP_AliasGroupID from another one.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_AliasGroupID_INLINES
EVP_AliasGroupID::EVP_AliasGroupID(const EVP_AliasGroupID& obj): EVP_BaseID(obj) {}
#endif

// ---------------------------------------------------------------------------
// Create an EVP_AliasGroupID from an EVP_BaseID
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_AliasGroupID_INLINES
EVP_AliasGroupID::EVP_AliasGroupID(const EVP_BaseID& base_obj): EVP_BaseID(base_obj) {}
#endif


//#if !defined (STAND_ALONE)
// ---------------------------------------------------------------------------
// Creates a AliasGroupID for the specified string. This method will 
// check to see if this entry already exists in the AliasGroup table, if it
// does it will return the id, if not the data will be submitted to the table
// and a new id will be created.
// ---------------------------------------------------------------------------
EVP_AliasGroupID::
EVP_AliasGroupID(const char *alias_group)
{
  EVP_IDLookupTable* aliasgrp_table = GetAliasGroupIDTable();

  int len = strlen(alias_group) + 1;  // include the NULL termination of the string
  const EVP_BaseID& aliasGrpId = aliasgrp_table->Submit((const void *)alias_group, len * sizeof(char));
  ID = aliasGrpId.GetID();
}

// ---------------------------------------------------------------------------
// Causes the global Usage to be decremented by a given value or default 1.
// Returns the new usage count.
// ---------------------------------------------------------------------------
int EVP_AliasGroupID::
DecUsage(int usage)
{
  EVP_IDLookupTable* lookup_table = GetAliasGroupIDTable();
  return lookup_table->DecUsage(*this, usage);
}

//#endif //!defined (STAND_ALONE)

// ---------------------------------------------------------------------------
// Destructs the EVP_AliasGroupID object (just removes the memory used by the ID, does
// not affect the contents of the EVP_IDLookupData, or the EVP_IDLookupTable.
// ---------------------------------------------------------------------------
EVP_AliasGroupID::
~EVP_AliasGroupID() 
{
}


// ---------------------------------------------------------------------------
// Returns the contents of the data that was stored in this aliasgrpid.
// ---------------------------------------------------------------------------
const char* EVP_AliasGroupID::
GetData (int &data_size) const
{
   EVP_IDLookupTable* aliasgrp_table = GetAliasGroupIDTable();
   // NULL termination on string was included during Submit
   const char* datastr = (const char*)aliasgrp_table->GetData(*this, data_size);
   data_size--;
   return datastr;
}


#if !defined (STAND_ALONE)
void EVP_AliasGroupID::
DisableCache()
{
  cache_enabled = FALSE;
  lookup_table = NULL;
}


EVP_IDLookupTable* EVP_AliasGroupID::
GetAliasGroupIDTableTestProg()
{
    return  &(EV_CURTP->Stage2()->GetAliasGroupIDTable());
}

//----------------------------------------------------------------------------
// Returns a pointer to the current (normal mode) lookup table.
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_AliasGroupID_INLINES
EVP_IDLookupTable* EVP_AliasGroupID::
GetAliasGroupIDTable()
{
  return (cache_enabled) ? EVP_AliasGroupID::lookup_table : GetAliasGroupIDTableTestProg();
}

#endif 
#endif  // !defined (STAND_ALONE)


#if defined(STAND_ALONE)

//----------------------------------------------------------------------------
// Returns a pointer to the current (normal mode) lookup table.
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_AliasGroupID_INLINES
EVP_IDLookupTable* EVP_AliasGroupID::
GetAliasGroupIDTable()
{
  return EVP_AliasGroupID::lookup_table ;
}

#endif 

/*
//----------------------------------------------------------------------------
// Returns a pointer to the current (normal mode) lookup table by reading
// it from the test prog object.
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_AliasGroupID_INLINES
EVP_IDLookupTable* EVP_AliasGroupID::
GetAliasGroupIDTableTestProg()
{
    return  &(EV_CURTP->Stage2()->GetAliasGroupIDTable()); 
}
#endif
#endif
*/

//----------------------------------------------------------------------------
// Set the pointer to the IdGWIDTable, for the StandAlone compiler.
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_AliasGroupID_INLINES
void EVP_AliasGroupID::SetAliasGroupIdTable(EVP_IDLookupTable* aliasgrpids)
{
    EVP_AliasGroupID::lookup_table = aliasgrpids;
}
#endif


#endif // defined (STAND_ALONE)


//#if !defined (STAND_ALONE)
// ---------------------------------------------------------------------------
// Returns the Alias character string that is represented by this aliasgrpid.
// ---------------------------------------------------------------------------
//const char* EVP_AliasGroupID::
//GetAliasGroup() const
//{
//   EVP_IDLookupTable* aliasgrp_table = GetAliasGroupIDTable();
//   unsigned32 aliasSize;
//   const char *datastr =(const char*) aliasgrp_table->GetData(*this, aliasSize);
//   return datastr;
//}
//#endif


#if !defined (STAND_ALONE)

// ---------------------------------------------------------------------------
//  Display the contents of the AliasGroupID
// ---------------------------------------------------------------------------
void EVP_AliasGroupID::
DebugDump(FILE* file, int indent) const
{
  EVP_ID_Type type = GetType();

  if (type != EVP_ID_AliasGroupID) {
    fprintf(file, "%sAliasGroupId %d is Invalid \n", EV_NS(BaseSharedObject::Indent(indent)), this->parts.id_index);
  }
  else
    if (type == EVP_ID_AliasGroupID)
    {
        int data_size = 0;
	const char *alias_str = (const char *)GetData(data_size);
	if (alias_str == NULL)
        {
	    fprintf (file, "%sAlias Group ID = %d is not used.\n",
		     EV_NS(BaseSharedObject::Indent(indent)), this->parts.id_index);
        }
        else {
            fprintf (file, "%sAlias Group ID = %d contains string: %s\n", EV_NS(BaseSharedObject::Indent(indent)), this->parts.id_index, alias_str);
        }
    }
}
#endif // !defined (STAND_ALONE)

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:








