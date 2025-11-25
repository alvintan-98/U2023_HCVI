/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      PatternLV_Labels.cxx

   Created:
      8/5/93

   Purpose:
      Definition of the load variation label support objects . 

   History:
      8/5/93     GLT   Created
      ??????     ???   Split lable table into tester-independent and tester dependent sections.
      4/15/99    GLT   Cleanup to fix problems with removing labels.
 ***************************************************************************/

#include <TIPattern.hxx>

// ------------------------------------------- StringLookupTable class ---------------------------------------

//---------------------------------------------------------------------------
// Default Constructor for the StringLookupTable class. This class stores a list of
// names and returns a unique id for each name added. This id does not get
// modified by adding or removing other labels. The class also contains an
// indirect lookup for the data that is sorted alphabetically.
//---------------------------------------------------------------------------
EVP_StringLookupTable::
EVP_StringLookupTable(const ev_ShmDebugInfo &debugInfo): ShmptrNamePool(), table_sorted(FALSE), alpha_sort_array(debugInfo, -1, 16, 0),
  CachedLastIndex(0), CachedAlphaSortArrayV(NULL), cache_enabled(FALSE)

{
}

//---------------------------------------------------------------------------
// Constructor for the StringLookupTable class used to intialize the class
// after the data has been read from the .flex file.
//---------------------------------------------------------------------------
EVP_StringLookupTable::
EVP_StringLookupTable(const char *name_pool, const int *index_array, int array_size, const ev_ShmDebugInfo &debugInfo):
  ShmptrNamePool(name_pool, index_array, array_size, debugInfo), table_sorted(FALSE), alpha_sort_array(debugInfo, -1, 16, 0),
  CachedLastIndex(0), CachedAlphaSortArrayV(NULL), cache_enabled(FALSE)

{
}

//---------------------------------------------------------------------------
// Destructor for StringLookupTable
//---------------------------------------------------------------------------
EVP_StringLookupTable::
~EVP_StringLookupTable()

{
}

//---------------------------------------------------------------------------
// EnableCache for StringLookupTable
//---------------------------------------------------------------------------
void EVP_StringLookupTable::
EnableStringLookupTableCache()

{
  CachedLastIndex = GetLastIndex();
  CachedAlphaSortArrayV = GetAlphaSortArrayV();
  EnableCache();  // call base object (ShmptrNamePool) EnableCache
  
  cache_enabled = TRUE;
}


//---------------------------------------------------------------------------
// DisableCache for StringLookupTable
//---------------------------------------------------------------------------
void EVP_StringLookupTable::
DisableStringLookupTableCache()

{
  cache_enabled = FALSE;
  CachedLastIndex = 0;
  DisableCache();  // call base object (ShmptrNamePool) DisableCache
}


//---------------------------------------------------------------------------
// GetLastIndex for StringLookupTable
//---------------------------------------------------------------------------
int EVP_StringLookupTable::
GetLastIndex()

{
  return (cache_enabled ? CachedLastIndex : alpha_sort_array.LargestDefined());
}


//---------------------------------------------------------------------------
// GetAlphaSortArrayV for StringLookupTable
//---------------------------------------------------------------------------
int *EVP_StringLookupTable::
GetAlphaSortArrayV()

{
  return (cache_enabled ? CachedAlphaSortArrayV : alpha_sort_array.GetArray());
}



//---------------------------------------------------------------------------
// returns the number of names that are stored in the object.
//---------------------------------------------------------------------------
int EVP_StringLookupTable::
get_num_names() const 
{  
  int num_ids = get_num_name_ids();
  int num_names  = 0;
  const int* index_array = GetIndexArray();
  for (int id = 0; id < num_ids; id++)
    if (index_array[id] >=0)
      num_names++;

  return num_names;
}


//---------------------------------------------------------------------------
// Insert a name into the lookup table and return a unique id that represents
// that name. After inserting the name sort the table alphabetically if the
// table has been sorted previously (durring pattern compile all the labels
// are added, then the table is sorted). Returns the Id that represents this
// name in the table.
//---------------------------------------------------------------------------
EVP_StringId EVP_StringLookupTable::
insert_name(const char *name)

{
  int id = AddName(name, BASE_SHMINFO);
  int num_labels = GetLastIndex() +1; 
  alpha_sort_array[num_labels] = id;    //initialize the alpha_sort_array index for the new label
  
  // sort the labels alphabetically. This does not affect the data in the
  // namepool object, it just modifies the alpha_sort_array which is used as an
  // indirect pointer to the label name.
  if (table_sorted)
    sort_lookup_table();
  return EVP_StringId(id);
}

//---------------------------------------------------------------------------
// Remove the spcified name from the lookup table.
//---------------------------------------------------------------------------
void EVP_StringLookupTable::
delete_name(const char *name)

{
  int index = -1;
  if (table_sorted)
    index = search_name(name);
  else
    index = FindName(name);
  if (index == -1) return;

  DeleteName(index);
  int sort_index = alpha_sort_array.FindValue(index);
  if (sort_index >= 0)
    alpha_sort_array.Squeeze(sort_index);
}

//---------------------------------------------------------------------------
// Find the specified name in the StringLookupTable. Use the sorted
// names an a binary search algoritmn to find the lable name. Return
// the relative index of the label (index into the sort array)
//---------------------------------------------------------------------------
int EVP_StringLookupTable::
search_name(const char* name)

{
  if (name == NULL) return -1;
  int last_index = GetLastIndex();
  if (last_index < 0) return -1;

  int* alpha_sort_arrayv	   = GetAlphaSortArrayV();
  const char* name_array	   = GetNameArray();
  const int* index_array = GetIndexArray();

  // test top
  int index = index_array[alpha_sort_arrayv[0]];
  if (index == -1) return -1;
  const char* compare_name = &(name_array[index]);
  if (compare_name == NULL) return -1;
  int compare_result = strcmp( name, compare_name);
  if (compare_result == 0)
    return alpha_sort_arrayv[0];
  if (compare_result < 0 || last_index == 0)          // label not in this list
    return -1;
        
  // test bottom
  index = index_array[alpha_sort_arrayv[last_index]];
  if (index >= 0)                                     // index could be -1, if a label was removed, (removed labels sort to the
    // end of the list and have an index of -1.
    {
      compare_name = &(name_array[index]);
      if (compare_name == NULL) return -1;
      compare_result = strcmp( name, compare_name);
      if (compare_result == 0)
	return alpha_sort_arrayv[last_index];
      if (compare_result > 0 || last_index == 1)          // label not in this list
	return -1;
    }

  // if we get here then it must be within range of table

  int tindex = 0;
  int bindex = last_index;
  int test_index = 0;

  // do a binary search to find the name
  while (bindex >= tindex)
    {
      test_index = (tindex + bindex) / 2;
      int index_inner  = index_array[alpha_sort_arrayv[test_index]];
      if (index_inner == -1) return -1;
      compare_name = &(name_array[index_inner]);
      if (compare_name == NULL) return -1;
      compare_result = strcmp( name, compare_name);

      if (compare_result == 0) return alpha_sort_arrayv[test_index];        // found the label

      if ( compare_result < 0)                                // lower in table
	bindex = test_index -1;
      else
	tindex = test_index +1;                             // higher in the table
    }

  return -1;
}


//---------------------------------------------------------------------------
// Find the spcified lable in the StringLookupTable. If the label is 
// sorted, used the search_name() binary search method. If the label
// table is not sorted scan the list serially until it is found.
//---------------------------------------------------------------------------
EVP_StringId EVP_StringLookupTable::
find_name(const char *name)

{
  if (!table_sorted)
    return EVP_StringId(FindName(name));
  else
    {
      return EVP_StringId(search_name(name));               // perform a binary search for the name
    }
}

//---------------------------------------------------------------------------
// Returns the name of the label given its id. The id is the unique number
// the represents the label name.(this is the id that is returned by the
// insert_name method.)
//---------------------------------------------------------------------------
const char* EVP_StringLookupTable::
get_name(int name_id) const

{
  return GetName(name_id);
}

static const char *EVP_NamePoolArray = NULL;
static int *EVP_SortArray      = NULL;
static int *EVP_NameIndexes    = NULL;


//---------------------------------------------------------------------------
// Compare function used by the sort_lookup_table method to alphabetically
// sort the pattern label names. The inputs are pointers to the index of
// the relative location of the name (i.e., index 0, is the first name in
// the list).
//---------------------------------------------------------------------------
extern "C"
{
int EVP_NameCompare (const void *ref, const void *to)
{
  tr_assert (EVP_NamePoolArray != NULL);
  tr_assert (EVP_SortArray != NULL);
  int Ref = EVP_NameIndexes[EVP_SortArray[*((int *) ref)]];
  int To  = EVP_NameIndexes[EVP_SortArray[*((int *) to)]];

  if ((Ref >= 0) && (To >= 0)) {
    const char *ref_char = &(EVP_NamePoolArray [Ref]);
    const char *to_char  = &(EVP_NamePoolArray [To]);
    return strcmp (ref_char, to_char);
  }
  else if (To >= 0)
    return 1;
  else if (Ref >= 0)
    return -1;
  return 0;
}
}

//---------------------------------------------------------------------------
// Sorts the StringLookupTable alphabetically. Modifies the contents of the
// alpha_sort_array so it can act as an indirect index to access the labels 
// alphabetically.
//---------------------------------------------------------------------------
int EVP_StringLookupTable::
sort_lookup_table()

{
  int names_in_table = get_num_names();
  EVP_NameIndexes = (int*)GetIndexArray();      // set the address of the static EVP_NameIndexes for sorting
  if (names_in_table > 1)
    {
      if (!table_sorted) // only initialize the indexes the first time the table is sorted.
	{
	  alpha_sort_array.PreSize(names_in_table);
	  int* sarray	= GetAlphaSortArrayV();
	  int num_name_ids = get_num_name_ids();
	  int sindex = 0;
	  for (int id = 0; id < num_name_ids; id++)
	    {
	      if (EVP_NameIndexes[id] >= 0)
		sarray[sindex++] = id;
	    }
	}
                
      int num_names	 = GetLastIndex() +1;
      int* alpha_sort_arrayv = GetAlphaSortArrayV();

      int* sorted_indexes = new int[num_names];
      int* inv_alpha_sort_array = new int[num_names];
      for (int sort_index = 0; sort_index < num_names; sort_index++) sorted_indexes[sort_index] = sort_index;

      // after the sort, the index into the sort array is the new position of the label in the label table,
      // the contents of the sort array is the old index in the label table that contained the label
 
      EVP_NamePoolArray = GetNameArray();      // set the address of the static EVP_NamePoolArray for sorting
      EVP_SortArray	  = alpha_sort_arrayv;                                // set the address of the static EVP_SortArray for sorting

      qsort(sorted_indexes, num_names, sizeof(int), EVP_NameCompare);         // sort labels alphabetically
        
      EVP_NamePoolArray = NULL;       // reset the EVP_NamePoolArray static var to prevent accidental access
      EVP_SortArray	  = NULL;               // reset the EVP_SortArray static var to prevent accidental access
      EVP_NameIndexes	  = NULL;               // reset the EVP_NameIndexes static var to prevent accidental access

      int *temp = new int[num_names];
      int index = 0;
      for (index = 0; index < num_names; index++) temp[index] = alpha_sort_arrayv[index];

      // now sort the SortArray according to the sorted_indexes

      for (index = 0; index < num_names; index++)
	alpha_sort_array[index] = temp[sorted_indexes[index]];    // modify the alpha_sort_array according to the new sort

      table_sorted = TRUE;

      if( sorted_indexes ) delete[] sorted_indexes;
      if( inv_alpha_sort_array ) delete[] inv_alpha_sort_array;
      if( temp ) delete[] temp;
    }
  return 0;
}


//---------------------------------------------------------------------------
// Displays the contents of the StringLookupTable object.
//---------------------------------------------------------------------------
void EVP_StringLookupTable::
DebugDump(FILE *file, int indent) const
{
    fprintf (file, "%sDebugDump of StringLookupTable \n", EV_NS(ev_Indent(indent)));
  int num_label_ids = get_num_name_ids();
  const int*  label_id_to_name = GetIndexArray();
  const char* name_array = GetNameArray();

  fprintf (file, "%sNum Label Ids = %d\n", EV_NS(ev_Indent(indent)), num_label_ids);
  
  // dump the label name for each label id in the table
  for (int label_id = 0; label_id < num_label_ids; label_id++)
    {
      if (label_id_to_name[label_id] != -1)
	{
	  const char* name = &name_array[label_id_to_name[label_id]];
	  fprintf (file, "%sLabel Id = %d, NameOffset = %d, Name = %s\n",  EV_NS(ev_Indent(indent+1)),
		   label_id, label_id_to_name[label_id], name);
	}
      else
	  fprintf (file, "%sLabel Id = %d, NameOffset = %d, Name = NULL\n",  EV_NS(ev_Indent(indent+1)),
		   label_id, label_id_to_name[label_id]);
    }

  // dump the alphabeticall sort array
  int num_label_names = get_num_names();
  fprintf (file, "\n%sNum Label Names = %d\n",  EV_NS(ev_Indent(indent)), num_label_names);
  for (int alpha_index = 0; alpha_index < num_label_names; alpha_index++)
    {
	fprintf (file, "%sAlphaSortArray[%d]  = %d\n",  EV_NS(ev_Indent(indent+1)), alpha_index, 
		 alpha_sort_array[alpha_index]);
    }
  fprintf (file, "\n");
  
  fprintf (file, "%sEnd DebugDump of StringLookupTable \n",  EV_NS(ev_Indent(indent)));
  fprintf (file, "\n");
 
}

// ------------------------------------------- GenericLabelData class ---------------------------------------

//---------------------------------------------------------------------------
// Constructor for GenericLabelData. This contains the tester independent data
// for the pattern label table object.
//---------------------------------------------------------------------------
GenericLabelData::
GenericLabelData(const EVO_TIPattern* parent)
  : BaseSharedObject(), Parent (parent),
    ParseTable(BASE_SHARED_SHMINFO), 
    DomainFlags(BASE_SHARED_SHMINFO, 0, 8, 0, 8, 0)
 
{
}
 
//-------------------------------------------------------------------------------------------------------
// Destructor for the label table
//-------------------------------------------------------------------------------------------------------
GenericLabelData::
~GenericLabelData()

{
}


//---------------------------------------------------------------------------
// Returns a pointer to the TIPattern object which contains this GenericLabelData
// object.
//---------------------------------------------------------------------------
EVO_TIPattern *GenericLabelData::
GetParentPattern () const
{
  GenericLabelData * const non_const_this =  (GenericLabelData * const)this;
  EVO_TIPatternPtr& ptr = non_const_this->Parent;
  return ptr.dref();
}


//-------------------------------------------------------------------------------------------------------
// returns the label_id for the specified label.
// This method will return -1 if the label name is not a valid label in this pattern. 
//-------------------------------------------------------------------------------------------------------
int GenericLabelData::
GetLabelId(const char* label) const

{
  GenericLabelData * const non_const	= (GenericLabelData* const) this;
  EVP_StringId label_id	= (*non_const).ParseTable.find_name(label);
  if (!label_id.Valid())
    return -1;
  return (int) label_id;
}



//-------------------------------------------------------------------------------------------------------
// Returns TRUE if the label represented by the specifed labelid is a global label.
// (e.g., the label is used in all the domains of the TIPattern object).
//-------------------------------------------------------------------------------------------------------
int GenericLabelData::
IsGlobalLabel(int labelid, int domain_group_index) const
{
  int global_label = FALSE;
  EVO_TIPattern* tipat = GetParentPattern();
  if (tipat == NULL) return FALSE;

  int num_domain_groups =  tipat->GetNumDomainGroups();
  if (num_domain_groups == 0) return TRUE; // non-MTD pattern, all labels are global

  if (domain_group_index >= num_domain_groups || domain_group_index < 0) return FALSE;

  int num_domains =   tipat->GetNumDomainGroupDomains(domain_group_index);
  int domain_flags = 0;
  for (int dindex = 0; dindex < num_domains; dindex++)  {
      int domain_index = tipat->GetDomainGroupDomainIndex(domain_group_index, dindex);
      domain_flags |= ( 0x1 << domain_index);
  }
      
  if ((DomainFlags[domain_group_index][labelid] & domain_flags) == domain_flags)
      global_label = TRUE;

  return global_label;
}


//-------------------------------------------------------------------------------------------------------
// Add the domain flag for the specified labelid. If all domains flags are set the
// label is a global label.
//-------------------------------------------------------------------------------------------------------
void GenericLabelData::
AddDomain(int labelid, int domain_group_index, int domain_index)
{
  int domain_flag = 0x1 << domain_index;
  DomainFlags[domain_group_index][labelid] |= domain_flag;
}


#if !defined(STAND_ALONE)

//-------------------------------------------------------------------------------------------------------
// Removed the domain flag for the specified labelid. If all domains flags are set the
// label is a global label. The return value will be TRUE if all the domains for this label
// have been removed.
//-------------------------------------------------------------------------------------------------------
int GenericLabelData::
RemoveDomain(int labelid, int domain_group_index, int domain_index)
{
  int all_domains_removed = FALSE;
  if (domain_index < 0 || domain_index > DomainFlags[domain_group_index].GetSize()) 
    return all_domains_removed;

  int* domain_flags = GetDomainFlags(domain_group_index);
  unsigned int domain_flag = ~(0x1 << domain_index);

  domain_flags[labelid] &= domain_flag;

  if (domain_flags[labelid] == 0)
    all_domains_removed = TRUE;

return all_domains_removed;
}

#endif // !defined(STAND_ALONE)


//-------------------------------------------------------------------------------------------------------
// enables caching of objects used in resolving references
//-------------------------------------------------------------------------------------------------------
void GenericLabelData::
EnableResolveRefsCache()
{
  GetParseTable().EnableStringLookupTableCache();
}


//-------------------------------------------------------------------------------------------------------
// disables caching of objects used in resolving references
//-------------------------------------------------------------------------------------------------------
void GenericLabelData::
DisableResolveRefsCache()
{
  GetParseTable().DisableStringLookupTableCache();
}








// ------------------------------------------- TSLabelData class -------------------------------

//---------------------------------------------------------------------------
// Constructor for the TSLabelData. The PatternLV object that
// contains this object is passed in.
//---------------------------------------------------------------------------
TSLabelData::
TSLabelData(const PatternLV* parent)
  : BaseSharedObject(), Parent(parent),
    LabelIdToIndex(BASE_SHARED_SHMINFO, -1, 8, 0),
    AddrSortArray(BASE_SHARED_SHMINFO, -1, 8, 0),
    StartAddrs(BASE_SHARED_SHMINFO, -1, 8, 0), 
    EndAddrs(BASE_SHARED_SHMINFO, -1, 8, 0), 
    StartCounts(BASE_SHARED_SHMINFO, -1, 8, 0),
    EndCounts(BASE_SHARED_SHMINFO, -1, 8, 0),
    LabelStats(BASE_SHARED_SHMINFO, EVL_Invalid, 8, 0),
    cache_enabled(FALSE), 
    CachedGenericLabelData(NULL)
{
}

//---------------------------------------------------------------------------
// Destructor for the TSLabelData object.
//---------------------------------------------------------------------------
TSLabelData::
~TSLabelData()                                    

{
}


//---------------------------------------------------------------------------
// EnableCache for the TSLabelData object.
// Enables cached objects for this class and for the StringLookupTable class.
//---------------------------------------------------------------------------
void TSLabelData::
EnableCache()                                    

{
  CachedGenericLabelData = GetGenericLabelData();
  cache_enabled = TRUE;
  
}

//---------------------------------------------------------------------------
// DisableCache for the TSLabelData object.
// Disables cached objects for this class and for the StringLookupTable class.
//---------------------------------------------------------------------------
void TSLabelData::
DisableCache()                                    

{
  cache_enabled = FALSE;
  CachedGenericLabelData = NULL;
  
}


//---------------------------------------------------------------------------
// Returns a pointer to the parent PatternLV object for this label table 
// object.
//---------------------------------------------------------------------------
PatternLV *TSLabelData::
GetPatternLV () const
{
  TSLabelData * const non_const_this =  (TSLabelData * const)this;
  PatternLVPtr& ptr = non_const_this->Parent;
  PatternLV* patternlv = ptr.dref();
  return patternlv;
}



//---------------------------------------------------------------------------
// Returns a pointer to the StringLookupTable that is used to store the
// labels names. This is part of the tester_independent content of the
// label table.
//---------------------------------------------------------------------------
EVP_StringLookupTable* TSLabelData::
GetParseTable()
{
  GenericLabelData* table = GetGenericLabelData();
  return &table -> GetParseTable();
}


//---------------------------------------------------------------------------
// Returns the cache pointer to the parent TIPattern object for this label table 
// object which contains the tester independent part of the label table
// (the GenericLabelData object) if cache is enalbed.  Else it returns
// the current pointer.
//---------------------------------------------------------------------------
EVO_TIPattern *TSLabelData::
GetTIPattern () const

{
  TSLabelData * const non_const_this =  (TSLabelData * const)this;
  PatternLV *patternlv = non_const_this->GetPatternLV();
  if (patternlv == NULL)
    return NULL;

  return patternlv -> GetParentObj();
}



//---------------------------------------------------------------------------
// Returns a pointer to the parent TIPattern object for this label table 
// object which contains the tester independent part of the label table
// (the GenericLabelData object).
//---------------------------------------------------------------------------
GenericLabelData *TSLabelData::
GetGenericLabelDataDref () const

{
  EVO_TIPattern *pattern = GetTIPattern ();
  if (pattern == NULL) 
    return NULL;
  
  return pattern -> GetLabelTable ();
}


//-------------------------------------------------------------------------------------------------------
// Returns TRUE if the label represented by the specifed labelid is a global label.
// (e.g., the label is used in all the domains of the TIPattern object).
//-------------------------------------------------------------------------------------------------------
int TSLabelData::
IsGlobalLabel(int labelid)
{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  if (table == NULL) return FALSE;

  // determine if the label is a local or global label.
  PatternLV* patlv = GetPatternLV ();
  if (patlv == NULL) return FALSE;
  int domain_id = patlv->GetDomainId();

  EVO_TIPattern* tipat = patlv->GetParentObj();
  if (tipat == NULL) return FALSE;
  int domain_group_index = tipat->GetDomainGroupIndex(domain_id);


  return table->IsGlobalLabel(labelid, domain_group_index);
}


//---------------------------------------------------------------------------
// Adds a label, with the specified label name, start_addr, start_count, 
// end_addr, end_count, lstats to the label table object. If it label does 
// not exist a new label is added. The return value is the label_id for the 
// new label. If there is an error, this id will be invalid.
//---------------------------------------------------------------------------
int TSLabelData::
AddLabel (const char* label, 
	  int start_addr, 
	  int start_count, 
	  int end_addr, 
	  int end_count, 
	  int lstats)

{

  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  EVO_TIPattern* tipat = table->GetParentPattern();
  if (tipat == NULL) return -1;

  // check to see if the label already exist in the label table
  EVP_StringId label_id	  = table -> ParseTable.find_name(label);                                                        // check to see if label is a duplicate
  PatternErrorObject* error_ptr = GetPatternLV() -> GetErrorPtr();
  int label_index = 0;
  if (label_id.Valid() == FALSE)
    {    
      label_id = table -> ParseTable.insert_name(label);                                                                           // submit label to parse table
      if (!label_id.Valid())
	{
	  // unable to add the label name, return bad status.
	  return -1;
	}
    }
  else
    {
      // found the label in the label table, check to see if a tester
      // specific version of the label already exists.
      label_index = LabelIdToIndex[label_id];
      if (label_index != -1 && error_ptr != NULL)
	{
	  int label_addr = StartAddrs[label_index];

	  // contents are valid, this label is a duplicate label. Give
	  // the error message, set the status and return.
	  error_ptr->SetErrorDataNum(label_addr);
	  error_ptr->SetErrorData(label);
	  error_ptr->SetErrorType(EVP_Error_DuplicateLabel);
	  return -1;
	}
    }


  // label name is good, get the label index (the location in the label
  // content arrays to store the information for this label.
  label_index	   = GetNumLabels();
  
  // add entrys in the house keeping arrays for the new label. 
  // Add a new entry into the sort array that points to the label_index
  // for this label.
  AddrSortArray[label_index] = label_index;
  LabelIdToIndex[(int) label_id] = label_index;                                                                       // setup label index array
  
  // add the label contents to the various label content arrays.
  StartAddrs[label_index]  = start_addr;
  StartCounts[label_index] = start_count;
  EndAddrs[label_index]    = end_addr;
  EndCounts[label_index]   = end_count;
  LabelStats[label_index]  = lstats;
  
  // get the domain_index of the this label, and add it to the DomainFlags
  int domainid = GetPatternLV()->GetDomainId();
  int domain_index = tipat->GetDomainIndex(domainid);
  int domain_group_index = tipat->GetDomainGroupIndex(domainid);
  table->AddDomain((int)label_id, domain_group_index, domain_index);
  
  // return the lable id for this new label
  return (int) label_id;
}

//---------------------------------------------------------------------------
// Remove the specifed label from the label table object. The return value
// is the completion status of the call (0 -> OK, non_zero -> error).
//---------------------------------------------------------------------------
int TSLabelData::
RemoveLabel (const char* label)

{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  EVO_TIPattern* tipat = table->GetParentPattern();
  if (tipat == NULL) return -1;

  // make sure the label exist in the label table.
  EVP_StringId label_id = table -> GetLabelId(label);
  if (!label_id.Valid())
    {
      // label does not exist
      return -1;
    }

  int* label_id_to_index = LabelIdToIndex.GetArray();
  int* sort_array =  AddrSortArray.GetArray();

  // get the label index (the location in the label content arrays which contains
  // the information for this label.
  int label_index = label_id_to_index[(int) label_id];

  // Get the number of labels and check to make sure the label index for the
  // label is valid.
  int num_labels  = GetNumLabels();
  tr_assert(label_index >=0 && label_index < num_labels);

  // remove the conents for this label from the content arrays
  StartAddrs.Squeeze(label_index);  // Squeeze start addr                                          
  StartCounts.Squeeze(label_index); // Squeeze start count                                   
  EndAddrs.Squeeze(label_index);    // Squeeze end addr                                  
  EndCounts.Squeeze(label_index);   // Squeeze end count                                 
  LabelStats.Squeeze(label_index);      


  // get the index in the sort array which contains this label index
  // add squeeze that entry out of the sort array
  int sort_index = AddrSortArray.FindValue(label_index);
  AddrSortArray.Squeeze(sort_index);


  sort_array = AddrSortArray.GetArray();
  num_labels  = GetNumLabels();

  // clear the entry for the label_id for this label. 
  label_id_to_index[(int) label_id] = -1;

  // update the LabelIdToIndex indirection table indexes. Any label_index that
  // was greater than the label index of the removed label now needs to be
  // decremented by one because the contents of the removed label has been
  // squeeze out of the label content arrays.
  int num_label_ids = LabelIdToIndex.LargestDefined()+1;
  int index = 0;
  for (index = 0; index < num_label_ids; index++)
    {
      if (label_id_to_index[index] > label_index)
	label_id_to_index[index]--;
    }

  // update the AddrSortArray table indexes. Any label_index that
  // was greater than the label index of the removed label now needs to be
  // decremented by one because the contents of the removed label has been
  // squeeze out of the label content arrays.  

  for (index = 0; index < num_labels; index++)
    {
      if (sort_array[index] > label_index)
	  sort_array[index]--;
    }


#if !defined(STAND_ALONE)
  // get the domain_index of the this label, and remove from the DomainFlags
  int domainid = GetPatternLV()->GetDomainId();
  int domain_index = tipat->GetDomainIndex(domainid);
  int domain_group_index = tipat->GetDomainGroupIndex(domainid);
  int remove_label_name = table->RemoveDomain((int)label_id, domain_group_index, domain_index);

  if (remove_label_name) {

    // remove the plid and the delete the label exrpression for this label.
    char label_name[PATH_MAX];
    
    sprintf (label_name,"%s.%s", tipat->GetName(), label);
    Expr* label_expr =  BaseSymbol::ExprLookup(label_name);
    if (label_expr) {
      EV_Plid label_plid = label_expr->GetPlid();
      EV_Plid::Dealloc(label_plid);
      delete label_expr;
    }

    // remove the label name from the parse table. This will also free up
    // the label_id so it can be reused by a new label that is added later.
    table -> ParseTable.delete_name(label);

  }

#endif // !defined(STAND_ALONE)

  return 0;
}

//---------------------------------------------------------------------------
// Remove the label that corresponds to to specified label_id.
//---------------------------------------------------------------------------
int TSLabelData::
RemoveLabel (int label_id)

{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  
  int label_index = LabelIdToIndex[label_id];
  if (label_index != -1)
    {
      return RemoveLabelI(label_index);
    }
  return -1;
}

//---------------------------------------------------------------------------
// Remove the label that corresponds to to specified label_index
//---------------------------------------------------------------------------
int TSLabelData::
RemoveLabelI (int label_index)

{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  
  // make sure the label index is valid, if not return bad status
  int num_labels = GetNumLabels();
  if (num_labels == 0 || label_index > num_labels || label_index < 0) return -1;

  // remove the label based on the label name  
  int label_id = LabelIdToIndex.FindValue(label_index);
  if (label_id == -1) return -1;

  const char* label	  = table -> ParseTable.get_name(label_id);
  return RemoveLabel(label);
}

//---------------------------------------------------------------------------
// removes the contents of the tester specific lable data.
//---------------------------------------------------------------------------
void TSLabelData::
Clear ()

{
  StartAddrs.Zap();
  EndAddrs.Zap();
  StartCounts.Zap();
  EndCounts.Zap();
  LabelIdToIndex.Zap();
  AddrSortArray.Zap();
  LabelStats.Zap();
  DisableCache();

}


//---------------------------------------------------------------------------
// Returns the location in the label content arrays that contains the data 
// for the label with the spcified name. This method will return -1 if the 
// label name is not a valid label in this pattern. 
//---------------------------------------------------------------------------
int TSLabelData::
GetLabelIndex(const char* label) 

{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  EVP_StringId label_id = table -> GetLabelId(label);
  
  int label_index = -1;
  if (label_id.Valid())
    label_index = LabelIdToIndex[(int)label_id];

  return label_index;
}


//---------------------------------------------------------------------------
// Returns the label_id that represents the specified label name.
//---------------------------------------------------------------------------
int TSLabelData::
GetLabelId(const char* label)

{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  return table -> GetLabelId(label);
}

static int* EVP_LabelAddrs = NULL;
//##########################################################################
// Compares label StartAddrs to sort according the address.                                                                         
//##########################################################################
extern "C"
{
static int 
CompareLabelLoc(const void *i1, const void* i2)

{
  return (EVP_LabelAddrs[EVP_SortArray[*(int*)i1]] - EVP_LabelAddrs[EVP_SortArray[*(int*)i2]]);
}
}

//---------------------------------------------------------------------------
// Sorts the label tabel by label start address. Modifies the contents of the
// AddrSortArray so it can act as an indirect index to access the labels 
// by address.
//---------------------------------------------------------------------------
void TSLabelData::
SortLabelTable()

{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();

  int num_labels = GetNumLabels();
  if (num_labels <= 1) return;
  int* sort_array = AddrSortArray.GetArray();

  int* sorted_indexes	= new int[num_labels];
  for (int sort_index = 0; sort_index < num_labels; sort_index++) 
    {
      sorted_indexes[sort_index] = sort_index;
    }

  // after the sort, the index into the sort array is the new position of the label in the label table,
  // the contents of the sort array is the old index in the label table that contained the label
 
  EVP_LabelAddrs = GetStartAddrs();   // set the address of the static EVP_StartAddrs for sorting
  EVP_SortArray  = sort_array;        // set the address of the static EVP_SortArray for sorting

  qsort(sorted_indexes, num_labels, sizeof(int), CompareLabelLoc);    // sort the according to address
        
  EVP_LabelAddrs = NULL;              // reset the EVP_StartAddrs static var to prevent accidental access
  EVP_SortArray  = NULL;              // reset the EVP_SortArray static var to prevent accidental access

  int *temp = new int[num_labels];
  int index = 0;
  for (index = 0; index < num_labels; index++) temp[index] = sort_array[index];

  // now sort the SortArray according to the sorted_indexes

  for (index = 0; index < num_labels; index++)
    sort_array[index] = temp[sorted_indexes[index]];   // modify the sort_array according to the new sort


  delete[] sorted_indexes;                             // get rid of sort array memory
  delete[] temp;                                       // get rid of temp array memory
}


//---------------------------------------------------------------------------------------------------
// Returns all the information for the specified label_index. If the label index is not a
// valid label GetLabelRec will return a -1, otherwise a 0 is returned.  The label
// start and end Address will be in terms of the label object (DVM and DVMn patterns
// are in intermidiate form). If the label location is needed in terms of the tester 
// location, use GetLabelLoc methods.
//---------------------------------------------------------------------------------------------------
int TSLabelData::
GetLabelInfoI (int label_index, const char*& label, int& start_addr, int& start_count, 
               int& end_addr, int& end_count, int& lstats)
 
{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();

  int label_id   = LabelIdToIndex.FindValue(label_index);
  label	   = table -> ParseTable.get_name(label_id);

  // label_address
  start_addr = StartAddrs[label_index];
  end_addr =   EndAddrs[label_index];

  start_count = StartCounts[label_index];
  end_count   = EndCounts[label_index];
	
  lstats	= LabelStats[label_index];

  // determine if the label is a local or global label.
  int global_label = IsGlobalLabel(label_id);
  if (global_label)
    lstats |= EVL_GlobalLabel;
  return 0;
}

//------------------------------------------------------------------------------------------------------
// Returns all the information for the specified label_id. If the label_id is not a
// valid label GetLabelRec will return a -1, otherwise a 0 is returned.  The label
// start and end Address will be in terms of the label object (DVM and DVMn patterns
// are in intermidiate form). If the label location is needed in terms of the tester 
// location, use GetLabelLoc methods.
//------------------------------------------------------------------------------------------------------
int TSLabelData::
GetLabelInfo (int label_id, const char*& label, int& start_addr, int& start_count, 
              int& end_addr, int& end_count, int& lstats)

{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  
  // get the label index for this label id, then get the label info for this label index.
  int label_index = LabelIdToIndex[label_id];
  if (label_index != -1)
    {
      GetLabelInfoI(label_index, label, start_addr, 
		    start_count, end_addr, end_count, lstats);
      return 0;
    }
  return -1;
}

//---------------------------------------------------------------------------------------------------
// Returns the label address (offset from the begining of the pattern) for the specified label.
// This method will return -1 if the label name is not a valid label in this pattern. The label
// location is return in terms of the tester location if tester_view is TRUE (for VX250 DVM or
// VX500 Cpm DVM patterns), for all other pattern types (SVM and HFM pattern types) the label
// location is always in terms of the tester location (phase 0, is first phase, phase -1 is 
// returned  if the label location is on the last phase of HFM patterns).
//
// If use_to_check_label is TRUE, the phase return value will be 0..NumStates*2, instead
// of 0..NumStates. This is used to check to see if the location of the label is valid for
// a start or end label. A start label is valid if phase = 0 (the first of the  user vectors
// executed in the tester cycle), a end label is valid if the phase is equal to the last
// of the user vectors in one tester cycle. For example, for an evX6 pattern, a phase value 
// will be 3 with use_to_check_label and 0, with use_to_check_label equal to FALSE.
//-------------------------------------------------------------------------------------------------------
int TSLabelData::
GetLabelLoc (const char* label, 
	     int& phase, 
	     int tester_view,
	     EVL_PatLabelUsage label_type,
	     int use_to_check_label)

{
    
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();

  int label_index = GetLabelIndex(label);
  if (label_index == -1)
    {
      return -1;
    }


  int intermidiate_addr = -1;
  if (label_type == EVL_UseAsStop)
    intermidiate_addr = EndAddrs[label_index];
  else
    intermidiate_addr = StartAddrs[label_index];

  PatternLV *patlv = GetPatternLV ();
  //EV_PatternType pattype = patlv->GetPatternType();

  int address = intermidiate_addr;
  return address;
}


//---------------------------------------------------------------------------------------------------
// Returns the label address (offset from the begining of the pattern) for the specified label.
// This method will return -1 if the label name is not a valid label in this pattern. The label
// location is return in terms of the tester location if tester_view is TRUE (for VX250 DVM or
// VX500 Cpm DVM patterns), for all other pattern types (SVM and HFM pattern types) the label
// location is always in terms of the tester location (phase 0, is first phase, phase -1 is 
// returned  if the label location is on the last phase of HFM patterns).
//
// If use_to_check_label is TRUE, the phase return value will be 0..NumStates*2, instead
// of 0..NumStates. This is used to check to see if the location of the label is valid for
// a start or end label. A start label is valid if phase = 0 (the first of the  user vectors
// executed in the tester cycle), a end label is valid if the phase is equal to the last
// of the user vectors in one tester cycle. For example, for an evX6 pattern, a phase value 
// will be 3 with use_to_check_label and 0, with use_to_check_label equal to FALSE.
//-------------------------------------------------------------------------------------------------------
int TSLabelData::
GetLabelLoc (int labelid, 
	     int& phase, 
	     int tester_view,
	     EVL_PatLabelUsage label_type,
	     int use_to_check_label)
{
  int address = -1;
  
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  
  // get the label index for this label id, then get the label info for this label index.
  int label_index = LabelIdToIndex[labelid];
  if (label_index != -1)
    {
      int intermidiate_addr = -1;

      if (label_type == EVL_UseAsStop)
	intermidiate_addr = EndAddrs[label_index];
      else
	intermidiate_addr = StartAddrs[label_index];
      
      PatternLV *patlv = GetPatternLV ();
      //EV_PatternType pattype = patlv->GetPatternType();
      address = intermidiate_addr;
    }

  return address;
}


//---------------------------------------------------------------------------------------------------
// Returns the label count for the specified label. This method will return -1 if the labelid
//  is not a valid label in this pattern. 
//---------------------------------------------------------------------------------------------------
int TSLabelData:: 
GetLabelCount (int labelid, EVL_PatLabelUsage label_type)
{
  
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  
  // get the label index for this label id, then get the label info for this label index.
  int label_index = LabelIdToIndex[labelid];
  int label_count = -1;
  if (label_index != -1)
    {

      PatternLV* patlv = GetPatternLV ();
      int domain_id = patlv->GetDomainId();
      EVO_TIPattern* tipat = patlv->GetParentObj();
      if (tipat == NULL) return -1;

#if !defined(STAND_ALONE)
      PatternLV* sourcelv  = tipat->GetGenericPatternLV(domain_id);
      if (sourcelv != NULL) {
	  int addr = 0;
	  if (label_type == EVL_UseAsStop)
	      addr = EndAddrs[label_index];
	  else
	      addr = StartAddrs[label_index];
	  
	  EV_SegmentLookup* seg_lookup = sourcelv->GetSegmentLookupI();
	  if (seg_lookup != NULL)  {
	      EV_SegData data;
	      int lookup_status = seg_lookup->FindVec(addr, 0, -1, data);
	      if (lookup_status == 0)
		  label_count = data.Count;
	      if (label_type != EVL_UseAsStart)
		  label_count += data.TotalRpt;
	      
	  }
      }
#endif
      
      if (label_count == -1)
	{
	  if (label_type == EVL_UseAsStop)
	    label_count = EndCounts[label_index];
	  else
	    label_count = StartCounts[label_index];
	}
    }

  return label_count;
}

//---------------------------------------------------------------------------------------------------
// Returns the label status for the specified label. This method will return EVL_Invalid if the labelid
//  is not a valid label in this pattern. 
//---------------------------------------------------------------------------------------------------
int TSLabelData::
GetLabelStatus (int labelid)
{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  
  // get the label index for this label id, then get the label info for this label index.
  int label_index = LabelIdToIndex[labelid];
  int label_status = EVL_Invalid;
  if (label_index != -1)
    label_status = LabelStats[label_index];

  int global_label = IsGlobalLabel(labelid);
  if (global_label)
    label_status |= EVL_GlobalLabel;

  return label_status;
}


//---------------------------------------------------------------------------------------------------
// Returns the label_index in the label table which contains the previous label (i.e., the label
// that occurs imediately before the new label). If the label is the first label in the pattern
// a value of -1 is returned. This method is used to help with calculating the start count of the 
// new label. If the return_label_index parameter is true the index returned will be the label_index
// (absoulute location for this label in the label table. If return_label_index is false, the 
// return value will be the addr_index, this is the relative index into the AddrSortArray used
// for sorting the labels by address.
//---------------------------------------------------------------------------------------------------
int TSLabelData::
GetPreviousLabelIndex (int loc, int return_label_index)

{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();

  // check to see if there are any other labels in the pattern label table, if
  // not return status  which says no label before this location.
  int num_labels = GetNumLabels();
  if (num_labels == 0) 
    {
      return -1;
    }

  int* sort_array  = AddrSortArray.GetArray();
  int* start_addrs = StartAddrs.GetArray();

  // no labels in this TSLabelData yet
  if (start_addrs == NULL)
    return -1;

  int dist	     = INT_MAX;
  int tindex	     = 0;
  int bindex	     = num_labels;
  int cindex	     = 0;
  int target_index = -1;
  int tmp_dist=0; 
  int abs_dist = 0;

  // do a binary serach to find the closest label to the target location

  while (bindex >= tindex)
    {
      cindex = (bindex + tindex) / 2;
      if(cindex == num_labels) break;   // target_index found on previous iteration
      tmp_dist = loc - start_addrs[sort_array[cindex]];
      abs_dist = abs(tmp_dist);
      if (abs_dist < dist)
	{
	  target_index = cindex;
	  dist	 = abs_dist;
	}

      if (tmp_dist == 0) break;
      if ( tmp_dist < 0)
	{
	  bindex = cindex - 1;
	}
      else
	{
	  tindex = cindex + 1;
	}
    }
        
  int gindex = 0;
  int lindex = 0;                 

  // find the index of the first label with address > target; loop because there can be many labels
  // which are at the same address. At this point target_index points to the label that is closest
  // to the target location.

  if (target_index == -1)
    {
      return -1;
    }

  for (gindex = target_index; gindex < num_labels  && start_addrs[sort_array[gindex]] < loc; gindex++)
    ;
  if (gindex <= 0) return -1;
                
  // find the first label that has an address less than the target address, could be more than
  // one label with the same address.

  for (lindex = gindex-1; lindex >= 0  && start_addrs[sort_array[lindex]] >= loc; lindex--)
    ;

  if (lindex >=0 && return_label_index)
    return sort_array[lindex];
  else
    return lindex;
}

//---------------------------------------------------------------------------
// Returns the label name for the specified index (LabelTable index).
// This is primarily used by the PatternLV to display the pattern label name
//---------------------------------------------------------------------------
const char* TSLabelData::
GetLabelNameI(int label_index) 

{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  
  int label_id = LabelIdToIndex.FindValue(label_index);
  if (label_id == -1) return NULL;
  
  return (const char*) table -> ParseTable.get_name(label_id);
}

//---------------------------------------------------------------------------
// Returns the label name for the specified label_id. (Use GetLabelId to get the label_id)
// This is primarily used by the PatternLV to display the pattern label name
//---------------------------------------------------------------------------
const char* TSLabelData::
GetLabelName (int label_id)

{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();

  if (LabelIdToIndex[label_id] != -1)
    {
      return (const char*) table->ParseTable.get_name(label_id);
    }
  return NULL;
}

                



//-------------------------------------------------------------------------------------------------------
// This method updates the count fields for all labels in the pattern that occur at or after the
// specified location. This is done by adding the count_offset to the count fields off all
// the labels that apply. This method is called when the repeat value is modified on a vector.
//-------------------------------------------------------------------------------------------------------
int TSLabelData::
UpdateCount (int start_loc, int count_offset)

{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();

  int num_labels = GetNumLabels();
  int* start_addrs = StartAddrs.GetArray();
  if (start_addrs == NULL) return -1;

  int* start_counts = StartCounts.GetArray();
  int* end_counts = EndCounts.GetArray();
  int* sort_array = AddrSortArray.GetArray();

  // get the relative index of the previous label in the pattern 
  // (return_label_index == FALSE)
  int addr_index	   = GetPreviousLabelIndex(start_loc, FALSE);

        
  for (int index = addr_index+1; index < num_labels; index++)
    {
      int sort_index = sort_array[index];
      if (start_addrs[sort_index] >= start_loc)
	{
	  start_counts[sort_index] = start_counts[sort_index] + count_offset;
	  end_counts[sort_index]   = end_counts[sort_index] + count_offset;
	}
    }
  return 0;
}

//-------------------------------------------------------------------------------------------------------
//  This method updates the count and address fields of all the labels the occur at or after the specified
//  location. The update will add the number specified by num_vectors to the address and count fields
//  for all the vectors that apply. This method is called when vectors are inserted or deleted.
//-------------------------------------------------------------------------------------------------------
int TSLabelData::
UpdateCountAndAddr (int start_loc, int num_vectors)

{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();

  int num_labels	   = GetNumLabels();
  int* start_addrs = StartAddrs.GetArray();
  int* start_counts	   = StartCounts.GetArray();
  int* end_addrs = EndAddrs.GetArray();
  if (start_addrs == NULL | end_addrs == NULL) return -1;

  int* end_counts = EndCounts.GetArray();
  int* sort_array = AddrSortArray.GetArray();

  // get the relative index of the previous label in the pattern 
  // (return_label_index == FALSE)
  int addr_index = GetPreviousLabelIndex(start_loc, FALSE);

  for (int index = addr_index +1; index < num_labels; index++)
    {
      int sort_index = sort_array[index];
      if (start_addrs[sort_index] >= start_loc)
	{
	  start_addrs[sort_index]  = start_addrs[sort_index] + num_vectors;
	  start_counts[sort_index] = start_counts[sort_index] + num_vectors;
	  end_addrs[sort_index]    = end_addrs[sort_index] + num_vectors;
	  end_counts[sort_index]   = end_counts[sort_index] + num_vectors;
	}
    }
  return 0;
}
                

//---------------------------------------------------------------------------------------------------
// Sorts the labels in the internal EVP_StringLookupTable alphabetically so they can be looked up
// using a binary search instead of a linear search.
//---------------------------------------------------------------------------------------------------
void TSLabelData::
EnableBinaryLabelSearch()
        
{
  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();
  table -> ParseTable.sort_lookup_table();
}

//-------------------------------------------------------------------------------------------------------
// displays the current contents of the label table
//-------------------------------------------------------------------------------------------------------
void TSLabelData::
DebugDump (FILE *file, int indent)

{
  fprintf (file, "%sDebugDump of LabelTable \n", EV_NS(Indent(indent)));

  // get a pointer to the tester-independent part of the label table object from
  // TIPattern object, if the pointer has not already been set
  GenericLabelData* table = GetGenericLabelData();

  int num_labels = GetNumLabels();
  int* label_stats = LabelStats.GetArray();
  int* sort_array = AddrSortArray.GetArray();
  int* start_addrs = StartAddrs.GetArray();
  int* start_counts = StartCounts.GetArray();
  int* end_addrs   = EndAddrs.GetArray();
  if (start_addrs == NULL | end_addrs == NULL) return;

  // Dump the parse lookup table first, then the label table itself.
  table -> ParseTable.DebugDump(file, indent+1);

  PatternLV *patlv = GetPatternLV ();
  //EV_PatternType pattype = patlv->GetPatternType();

  int* end_counts = EndCounts.GetArray();
  for (int index = 0; index < num_labels; index ++)
    {
      int sort_index = sort_array[index];

      fprintf (file, "%sLabel[label_index = %d] = %s, sa = %d  sc = %d, ea = %d  ec = %d, ls = %X \n", EV_NS(Indent(indent+1)),
	       index, EV_NS(GetLabelNameI(index)), start_addrs[index], start_counts[index],
	       end_addrs[index], end_counts[index], label_stats[index]);
    }

  fprintf (file, "\n");
  fprintf (file, "%sDump of AddrSortArray  indirect lookup \n", EV_NS(Indent(indent)));
  int index1 = 0;
  for (index1 = 0; index1 < num_labels; index1 ++)
    {
      fprintf (file, "%sAddrSortArray[%d] = %d \n", EV_NS(Indent(indent+1)), index1, AddrSortArray[index1]);
    }

  fprintf (file, "\n");
  fprintf (file, "%sDump of LabelIdToIndex indirection table \n", EV_NS(Indent(indent)));
  int num_label_ids = LabelIdToIndex.LargestDefined() +1;
  for (index1 = 0; index1 < num_label_ids; index1 ++)
    {
      fprintf (file, "%sLabelIdToIndex[%d] = %d \n", EV_NS(Indent(indent+1)), index1, LabelIdToIndex[index1]);
    }

  fprintf (file, "\n");
}











