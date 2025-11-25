#ifndef PATTERNLV_LABELS_HXX
#define PATTERNLV_LABELS_HXX
/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      PatternLV_Labels.hxx

   Created:
      8/5/93

   Purpose:
      Definition of the 4gl PatternLV_Label tables.  The Pattern Labels are stored
      in two objects. The GenericLabelData object contains the LabelNames and the Segment
      flags which are used to determine if a label is a global label or a local label.
      The TSLabelData object stores all the tester specific information about the label.
      This information includes the Start and End vector of the label, the Start and End
      counts of the label, the label stats, the IdToIndex lookup and the LabelIndexs sorted
      by the label address.

   History:
      8/5/93     GLT   Created
      ??????     ???   Split lable table into tester-independent and tester dependent sections.
      4/15/99    GLT   Cleanup to fix problems with removing labels.
      7/24/03    GLT   Rewrote to support FractionalBus and HFM patterns

 ***************************************************************************/

#include <stdio.h>

#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif


#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXXtel_VX4E2_76255
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#else
// The object is to be build for use in shared memory

#include <PrimitiveArrays.hxx>

#ifndef SM_CHRPTR_HXX
#include <sm_chrptr.hxx>
#endif

#endif // defined(STAND_ALONE)

#ifndef PATTERN_ERROR_HANDLER_HXX
#include <PatternErrorHandler.hxx>
#endif

#ifndef PATTERN_LABELS_HXX
#include <PatternLabels.hxx>
#endif

#include <array_typedefs.hxx>

class EVO_TIPattern;
class PatternLV;
class Expr;

const int INVALID_STRING_ID = -1;

class EVP_StringId {
private:
  int Id;
public:
  EVP_StringId(int id);
  EVP_StringId();
  EVP_StringId(const EVP_StringId& obj);
  int Valid() const;
  operator int() const;	
};

inline EVP_StringId::
EVP_StringId(int id):Id(id) {}

inline EVP_StringId::
EVP_StringId():Id(INVALID_STRING_ID) {}

inline EVP_StringId::
EVP_StringId(const EVP_StringId& obj): Id(obj.Id) {}

inline int EVP_StringId::
Valid() const { return (Id != INVALID_STRING_ID); }

inline EVP_StringId::
operator int() const { return Id; }	

	
//-------------------------------------------------------------------------------------------------------
// This class is used to insert a string into a table and provide a unique id back for that string.
// The id will remain the same unitl the string is removed from the table. It is implemented by 
// using the ShmptrNamePool class, which stores an array of strings in one contiguous string, this
// provides a quick way to store and restore this class to a file.
//-------------------------------------------------------------------------------------------------------
class EVP_StringLookupTable : public ShmptrNamePool {
  
private:
  int       table_sorted;				// label tabel has been sorted thus alpha_sort_array is valid
  IntArray  alpha_sort_array;				// used to do binary search lookups on the label names
  int       CachedLastIndex;				// Last index of alpha_sort_array
  int *     CachedAlphaSortArrayV;			// cached sort array pointer.
  boolean   cache_enabled;

public:
  
  //---------------------------------------------------------------------------
  // Default Constructor for the StringLookupTable class. This class stores a list of
  // names and returns a unique id for each name added. This id does not get
  // modified by adding or removing other labels. The class also contains an
  // indirect lookup for the data that is sorted alphabetically.
  //---------------------------------------------------------------------------
  EVP_StringLookupTable(const ev_ShmDebugInfo &debugInfo);
  
  //---------------------------------------------------------------------------
  // Constructor for the StringLookupTable class used to intialize the class
  // after the data has been read from the .flex file.
  //---------------------------------------------------------------------------
  EVP_StringLookupTable(const char *name_pool, const int *index_array, int array_size, const ev_ShmDebugInfo &debugInfo);
  
  //---------------------------------------------------------------------------
  // Destructor for StringLookupTable
  //---------------------------------------------------------------------------
  ~EVP_StringLookupTable();
	
  //---------------------------------------------------------------------------
  // Insert a name into the lookup table and return a unique id that represents
  // that name. After inserting the name sort the table alphabetically if the
  // table has been sorted previously (durring pattern compile all the labels
  // are added, then the table is sorted) Returns the Id that represents this
  // name in the table.
  //---------------------------------------------------------------------------
  EVP_StringId insert_name(const char *name);

  //---------------------------------------------------------------------------
  // Remove the spcified name from the lookup table.
  //---------------------------------------------------------------------------
  void delete_name(const char *name);

  //---------------------------------------------------------------------------
  // Find the specified name in the StringLookupTable. Use the sorted
  // names an a binary search algoritmn to find the lable name. Return
  // the relative index of the label (index into the sort array)
  //---------------------------------------------------------------------------
  int search_name(const char *name);
  
  //---------------------------------------------------------------------------
  // Find the spcified lable in the StringLookupTable. If the label is 
  // sorted, used the search_name() binary search method. If the label
  // table is not sorted scan the list serially until it is found.
  //---------------------------------------------------------------------------
  EVP_StringId find_name(const char *name);

  //---------------------------------------------------------------------------
  // Returns the name of the label given its id. The id is the unique number
  // the represents the label name.(this is the id that is returned by the
  // insert_name method.)
  //---------------------------------------------------------------------------
  const char *get_name(int name_id) const;
  
  //---------------------------------------------------------------------------
  // Returns the number of bytes that are contained in the NamePool
  // name array.
  //---------------------------------------------------------------------------
  int total_name_bytes() const; //inline

  //---------------------------------------------------------------------------
  // Sorts the StringLookupTable alphabetically. Modifies the contents of the
  // alpha_sort_array so it can act as an indirect index to access the labels 
  // alphabetically.
  //---------------------------------------------------------------------------
  int sort_lookup_table();

  //---------------------------------------------------------------------------
  // Displays the contents of the StringLookupTable object.
  //---------------------------------------------------------------------------
  void DebugDump(FILE *file = stderr, int indent = 0) const;

  //---------------------------------------------------------------------------
  // returns the number of names that are stored in the object.
  //---------------------------------------------------------------------------
  int get_num_names() const;

  //---------------------------------------------------------------------------
  // returns the number of names_ids that are stored in the object.
  //---------------------------------------------------------------------------
  int get_num_name_ids() const { return NumNames(); }

  //---------------------------------------------------------------------------
  // enables sorting the label table, this is called by the file interface if
  // the label table has 0 labels in it. This makes the insert_label sort the
  // new labels as they are entered in the patternTool.
  //---------------------------------------------------------------------------
  void enable_sorting() { table_sorted = TRUE; } 

  //---------------------------------------------------------------------------
  // enables caching of members
  //---------------------------------------------------------------------------
  void EnableStringLookupTableCache();

  //---------------------------------------------------------------------------
  // disables caching of members
  //---------------------------------------------------------------------------
  void DisableStringLookupTableCache();

  //---------------------------------------------------------------------------
  // Get the last index of alpha_sort_array
  //---------------------------------------------------------------------------
  int GetLastIndex();

  //---------------------------------------------------------------------------
  // Get the pointer to alpha_sort_array
  //---------------------------------------------------------------------------
  int *GetAlphaSortArrayV();


};

inline int EVP_StringLookupTable::total_name_bytes() const
{ return LastByte(); }



class TSLabelData;

//------------------------------------------------------------------------------
// This object contains the Label Names, the domain flags
// and a pointer to the parent TIPattern object. The tester Specific
// part of the label data is stored in the TSLabelData object.
//------------------------------------------------------------------------------
class GenericLabelData : public BaseSharedObject {
    

public:

  //---------------------------------------------------------------------------
  // Returns a pointer to the TIPattern object which contains this PatternLabelTable
  // object.
  //---------------------------------------------------------------------------
  EVO_TIPattern* GetParentPattern() const;

  //---------------------------------------------------------------------------
  // Constructor for PatternLabelTable. This contains the tester independent data
  // for the pattern label table object.
  //---------------------------------------------------------------------------
  GenericLabelData(const EVO_TIPattern* parent);

  //-------------------------------------------------------------------------------------------------------
  // Destructor for the label table
  //-------------------------------------------------------------------------------------------------------
  ~GenericLabelData();

  int GetNumLabels () const {  return ParseTable.get_num_names(); }

  //-------------------------------------------------------------------------------------------------------
  // returns the label_id for the specified label.
  // This method will return -1 if the label name is not a valid label in this pattern. 
  //-------------------------------------------------------------------------------------------------------
  int GetLabelId(const char* label_name) const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the label name for the specified labelid.
  //-------------------------------------------------------------------------------------------------------
  const char* GetLabelName(int labelid) const { return ParseTable.get_name(labelid); }

  //-------------------------------------------------------------------------------------------------------
  // Enables cache for resolving references
  //-------------------------------------------------------------------------------------------------------
  void EnableResolveRefsCache();

  //-------------------------------------------------------------------------------------------------------
  // Disables cache for resolving references
  //-------------------------------------------------------------------------------------------------------
  void DisableResolveRefsCache();

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the label represented by the specifed labelid is a global label.
  // (e.g., the label is used in all the domains of the TIPattern object).
  //-------------------------------------------------------------------------------------------------------
  int IsGlobalLabel(int labelid, int domain_group_index = 0) const;

  //-------------------------------------------------------------------------------------------------------
  // Add the domain flag for the specified labelid. If all domains flags are set the
  // label is a global label.
  //-------------------------------------------------------------------------------------------------------
  void AddDomain(int labelid, int domain_group_index, int domain_index);

#if !defined(STAND_ALONE)

  //-------------------------------------------------------------------------------------------------------
  // Remove the domain flag for the specified labelid. If all domains flags are set the
  // label is a global label. The return value will be TRUE if all the domains for this label
  // have been removed.
  //-------------------------------------------------------------------------------------------------------
  int RemoveDomain(int labelid, int domain_group_index, int domain_index);


#endif // !defined(STAND_ALONE)

  friend class PatternLV;
  friend class EVO_TIPattern;
  friend class TSLabelData;
  friend class MicroInstRefTable;
  

private:
  EVO_TIPatternPtr			Parent;
  EVP_StringLookupTable 	        ParseTable;
  Int2dArray	 			DomainFlags;

  //---------------------------------------------------------------------------
  // Returns a pointer to the list of DomainFlags for each label. The index to the 
  // array is the label_index, the contents is the DomainFlags which are used
  // to determine if a label is a local label or a global label.
  //---------------------------------------------------------------------------
    int* GetDomainFlags(int domain_group_index) const { return (domain_group_index >= 0) ? DomainFlags[domain_group_index].GetArray() : NULL; }

  //---------------------------------------------------------------------------
  // Returns a pointer to the StringLookupTable that is used to store the
  // labels names. This is part of the tester_independent content of the
  // label table.
  //---------------------------------------------------------------------------
  EVP_StringLookupTable& GetParseTable() { return ParseTable; }

};




//------------------------------------------------------------------------------
// This object provide the main interface between the PatternLV object and 
// the labels table. It has methods to return both tester independent and
// tester specific information. It contains the tester specific information 
// for the  pattern labels. This information includes the Start and End Addresses,
// the Start and End Counts, Stats and Lookup arrays.
//------------------------------------------------------------------------------
class TSLabelData : public BaseSharedObject {
public:


  //---------------------------------------------------------------------------
  // Constructor for the TSLabelData. The PatternLV object that
  // contains this object is passed in.
  //---------------------------------------------------------------------------   
  TSLabelData(const PatternLV* parent);

  //---------------------------------------------------------------------------
  // Destructor for the TSLabelData object.
  //---------------------------------------------------------------------------
  ~TSLabelData();


  //---------------------------------------------------------------------------
  // Returns a pointer to and array of integers used to read access the labels
  // in order sorted by the labels address. The index to the array is the order
  // index, and the contents of the array is the label_index which points to
  // the location in the label contents arrays (start_addr, start_count, etc.)
  // where the information for the label is stored.
  //---------------------------------------------------------------------------
  int* GetAddrSortArray() { return AddrSortArray.GetArray(); }

  //---------------------------------------------------------------------------
  // Returns a pointer to the parent PatternLV object for this label table 
  // object.
  //---------------------------------------------------------------------------
  PatternLV *GetPatternLV () const;

  //---------------------------------------------------------------------------
  // Returns a cached pointer to the parent TIPattern object for this label table 
  // object which contains the tester independent part of the label table
  // (the PatternLabelTable object).
  //---------------------------------------------------------------------------
  EVO_TIPattern *GetTIPattern () const; 

  //---------------------------------------------------------------------------
  // Returns a cached pointer to the GenericLabelData.
  //---------------------------------------------------------------------------
  GenericLabelData *GetGenericLabelData () const 
  { 
    return (cache_enabled ? CachedGenericLabelData : GetGenericLabelDataDref()); 
  }


  //---------------------------------------------------------------------------
  // Returns a pointer to the GenericLabelData.
  //---------------------------------------------------------------------------
  GenericLabelData *GetGenericLabelDataDref () const;

  //---------------------------------------------------------------------------
  // return the number of labels that are contained in the label table object.
  //---------------------------------------------------------------------------
  int GetNumLabels () const { return AddrSortArray.LargestDefined() +1; }
    
  //-------------------------------------------------------------------------------------------------------
  // displays the current contents of the label table
  //-------------------------------------------------------------------------------------------------------
  void DebugDump (FILE* file = stderr, int indent =0);

  //Solve of hiding the base class method with the new compiler workshop 6
  void DebugDump(FILE *file = stderr, int indent = 0) const;

  //---------------------------------------------------------------------------
  // Adds a label, with the specified label name, start_addr, start_count, 
  // end_addr, end_count, lstats to the label table object. If it label does 
  // not exist a new label is added. The return value is the label_id for the 
  // new label. If there is an error, this id will be invalid.
  //---------------------------------------------------------------------------
  int AddLabel (const char* label, int sloc, int scount, int eloc, int ecount, 
		int lstatus); 

  //---------------------------------------------------------------------------
  // removes the contents of the tester specific lable data.
  //---------------------------------------------------------------------------
  void Clear();

  //-----------------------------------------------------------------------------------------------------
  // This method removes the specified label from the label table. If the label did not exist a -1 value 
  // will be returned, otherwise 0 will be returned if their were no errors.
  //-----------------------------------------------------------------------------------------------------
  int RemoveLabel (const char* label_name);

  //---------------------------------------------------------------------------------------------------
  // This method removes the label at that has the specified label_id . This call will primarily
  // be used by the PatternWorkSpace when a vector is deleted that contains a label. ( Use GetLabelId
  // to the label id input parameter.
  //---------------------------------------------------------------------------------------------------
  int RemoveLabel (int label_id);

  //---------------------------------------------------------------------------
  // Returns the location in the label content arrays that contains the data 
  // for the label with the spcified name. This method will return -1 if the 
  // label name is not a valid label in this pattern. 
  //---------------------------------------------------------------------------
  int GetLabelIndex(const char* label_name);


  //---------------------------------------------------------------------------
  // Returns the location in the label content arrays that contains the data 
  // for the label with the spcified label_id. This method will return -1 if the 
  // label name is not a valid label in this pattern. 
  //---------------------------------------------------------------------------
  int GetLabelRecIndex(const EVP_StringId& label_id) { return LabelIdToIndex[(int) label_id]; }

  //---------------------------------------------------------------------------------------------------
  // returns the label_id for the specified label.
  // This method will return -1 if the label name is not a valid label in this pattern. 
  //---------------------------------------------------------------------------------------------------
  int GetLabelId(const char* label_name);



  //------------------------------------------------------------------------------------------------------
  // Returns all the information for the specified labelid (Use GetLabelId to get the label_id)
  // If the label name is not a valid label GetLabelRec will return a -1, otherwise a 0 is returned.
  // The label start and end Address will be in terms of the label object (DVM and DVMn patterns
  // are in intermidiate form). If the label location is needed in terms of the tester 
  // location, use GetLabelLoc methods.
  //------------------------------------------------------------------------------------------------------
  int GetLabelInfo (int label_id, const char*& label_name, int& start_addr, int& start_count, 
		    int& end_addr, int& end_count, int& lstats);

  //------------------------------------------------------------------------------------------------------
  // Returns all the information for the specified label_index. If the label name is not a
  // valid label GetLabelRec will return a -1, otherwise a 0 is returned.  The label
  // start and end Address will be in terms of the label object (DVM and DVMn patterns
  // are in intermidiate form). If the label location is needed in terms of the tester 
  // location, use GetLabelLoc methods.
  //------------------------------------------------------------------------------------------------------
  int GetLabelInfoI (int label_index, const char*& label_name, int& start_addr, 
		     int& start_count, int& end_addr, int& end_count, int& lstats);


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
  //---------------------------------------------------------------------------------------------------
  int GetLabelLoc (const char* label_name, 
		   int& phase, 
		   int tester_view = FALSE,
		   EVL_PatLabelUsage label_type=EVL_UseAsStart,
		   int use_to_check_label = FALSE);

  //---------------------------------------------------------------------------------------------------
  // Returns the label address (offset from the begining of the pattern) for the specified labelid.
  // This method will return -1 if the labelid is not a valid label in this pattern. The label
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
  //---------------------------------------------------------------------------------------------------
  int GetLabelLoc (int labelid, 
		   int& phase, 
		   int tester_view = FALSE,
		   EVL_PatLabelUsage label_type=EVL_UseAsStart,
		   int use_to_check_label = FALSE);


  //---------------------------------------------------------------------------------------------------
  // Returns the label count for the specified label. This method will return -1 if the labelid
  //  is not a valid label in this pattern. 
  //---------------------------------------------------------------------------------------------------
  int GetLabelCount (int labelid, EVL_PatLabelUsage label_type);

  //---------------------------------------------------------------------------------------------------
  // Returns the label status for the specified label. This method will return EVL_Invalid if the labelid
  //  is not a valid label in this pattern. 
  //---------------------------------------------------------------------------------------------------
  int GetLabelStatus (int labelid);

  //---------------------------------------------------------------------------------------------------
  // Returns the index in the label table which contains the previous label (i.e., the label
  // that occurs imediately before the new label). If the label is the first label in the pattern
  // a value of -1 is returned. This method is used to help with calculating the start count of the 
  // new label.	 If the return_label_index parameter is true the index returned will be the label_index
  // (absoulute location for this label in the label table. If return_label_index is false, the 
  // return value will be the addr_index, this is the relative index into the AddrSortArray used
  // for sorting the labels by address.
  //---------------------------------------------------------------------------------------------------
  int GetPreviousLabelIndex (int loc, int return_label_index = TRUE);
    
    
  //---------------------------------------------------------------------------------------------------
  // Returns the label name for the specified label_id. (Use GetLabelId to get the label_id)
  // This is primarily used by the PatternLV to display the pattern label name
  //---------------------------------------------------------------------------------------------------
  const char* GetLabelName(int label_id);
    
  //---------------------------------------------------------------------------------------------------
  // Returns the label name for the specified index (LabelTable index).
  // This is primarily used by the PatternLV to display the pattern label name
  //---------------------------------------------------------------------------------------------------
  const char* GetLabelNameI(int index);

  //-------------------------------------------------------------------------------------------------------
  // Returns TRUE if the label represented by the specifed labelid is a global label.
  // (e.g., the label is used in all the domains of the TIPattern object).
  //-------------------------------------------------------------------------------------------------------
  int IsGlobalLabel(int labelid);



  //-------------------------------------------------------------------------------------------------------
  // This method updates the count fields for all labels in the pattern that occur at or after the
  // specified location. This is done by adding the count_offset to the count fields off all
  // the labels that apply. This method is called when the repeat value is modified on a vector.
  //-------------------------------------------------------------------------------------------------------
  int UpdateCount (int start_loc, int count_offset);

  //-------------------------------------------------------------------------------------------------------
  //  This method updates the count and address fields of all the labels the occur at or after the specified
  //  location. The update will add the number specified by num_vectors to the address and count fields
  //  for all the vectors that apply. This method is called when vectors are inserted or deleted.
  //-------------------------------------------------------------------------------------------------------
  int UpdateCountAndAddr (int start_loc, int num_vectors);

  //---------------------------------------------------------------------------------------------------
  // Sorts the labels in the internal EVP_StringLookupTable alphabetically so they can be looked up
  // using a binary search instead of a linear search.
  //---------------------------------------------------------------------------------------------------
  void EnableBinaryLabelSearch();

  //---------------------------------------------------------------------------
  // Sorts the label tabel by label start address. Modifies the contents of the
  // AddrSortArray so it can act as an indirect index to access the labels 
  // by address.
  //---------------------------------------------------------------------------
  void SortLabelTable();

  //---------------------------------------------------------------------------------------------------
  // Enable caching of the PatternLabelTable (this should only be used when a pattern is being
  // compiled (this is because at that time all the execution is happening in one process)
  //---------------------------------------------------------------------------------------------------
  void EnableCache();

  //---------------------------------------------------------------------------------------------------
  // Disable the caching of the PatternLabelTable. This will be called at the CloseSession of the
  // pattern compile, after that point many different processes could access this info. These processes
  // will have to go through a dref() to get the correct address for their process.
  //---------------------------------------------------------------------------------------------------
  void DisableCache();


private:
  PatternLVPtr			Parent;
  IntArray	 		LabelIdToIndex;
  IntArray	 		AddrSortArray;
  IntArray                      StartAddrs;
  IntArray                      EndAddrs;
  IntArray 			StartCounts;
  IntArray 			EndCounts;
  IntArray	 		LabelStats;
  int                           cache_enabled;
  GenericLabelData*		CachedGenericLabelData;
  
  
  //----------------------------------------------------------------------------------------------------
  // This method removes the label at the specified index in the label table. This call will primarily
  // be used by the PatternWorkSpace when a vector is deleted that contains a label. The index is the
  // internal index in the LabelTable data member.
  //----------------------------------------------------------------------------------------------------
  int RemoveLabelI (int label_index);
  
  TSLabelData():
      LabelIdToIndex(BASE_SHARED_SHMINFO, -1, 8, 0),
      AddrSortArray(BASE_SHARED_SHMINFO, -1, 8, 0),
      StartAddrs(BASE_SHARED_SHMINFO, -1, 8, 0), 
      EndAddrs(BASE_SHARED_SHMINFO, -1, 8, 0), 
      StartCounts(BASE_SHARED_SHMINFO, -1, 8, 0),
      EndCounts(BASE_SHARED_SHMINFO, -1, 8, 0),
      LabelStats(BASE_SHARED_SHMINFO, -1, 8, 0)
  { Parent.SetNull(); }

  TSLabelData(const TSLabelData &):
	  BaseSharedObject(),
      LabelIdToIndex(BASE_SHARED_SHMINFO, -1, 8, 0),
      AddrSortArray(BASE_SHARED_SHMINFO, -1, 8, 0),
      StartAddrs(BASE_SHARED_SHMINFO, -1, 8, 0), 
      EndAddrs(BASE_SHARED_SHMINFO, -1, 8, 0), 
      StartCounts(BASE_SHARED_SHMINFO, -1, 8, 0),
      EndCounts(BASE_SHARED_SHMINFO, -1, 8, 0),
      LabelStats(BASE_SHARED_SHMINFO, -1, 8, 0)
  { Parent.SetNull(); } 
   
  int* GetLabelStats() const   { return LabelStats.GetArray(); }
  int* GetStartAddrs() const   { return StartAddrs.GetArray(); }
  int* GetEndAddrs() const     { return EndAddrs.GetArray(); }   
  int* GetStartCounts() const  { return StartCounts.GetArray(); }
  int* GetEndCounts() const   { return EndCounts.GetArray(); }
  int* GetLabelIdToIndex() const { return LabelIdToIndex.GetArray(); }
  int  GetNumLabelIds() const { return LabelIdToIndex.LargestDefined() +1; }

  EVP_StringLookupTable* GetParseTable();
     

    
  friend class FractionalBusLabelsData;
  friend class GenericLabelData; 
  friend class MicroInstRefTable;
    
public:

};


#endif /* PATTERNLV_LABELS_HXX */
