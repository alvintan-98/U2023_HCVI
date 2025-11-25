//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternLV_Support.cxx
// Created: Oct 31, 2000
// Description:
//

#include <algorithm>

#include <PatternGroup.hxx>
#include <tr_error_handler.h>
#include <TIPattern.hxx>

#if !defined(STAND_ALONE)
#endif

using namespace std;

#if !defined(STAND_ALONE)

namespace PatternLVSupportUtil
{
    EV_Pgid ConvertPinListStringToPins(const char* pin_list)
    {
        bool status = false;
	EV_Pgid ret_pgid;

	if (pin_list != NULL) {
	  static Expr* ee = NULL;
	  if (ee == NULL) {
              ee = new(BASE_SHARED_SHMINFO) Expr();
	      ee -> FixType (EXPR_PIN);
	  }
	  if (ee->Change(pin_list)) {
              ret_pgid = ee->GetPgid();
	  }
	}

	return (ret_pgid);
    }
}

#endif // !defined(STAND_ALONE)

//============================================================================================================
//============================================================================================================
/* Virtual memory arrays support objects. */
//============================================================================================================
//============================================================================================================

    /****************************************************************************/
    /*                                                                            */
    /****************************************************************************/
VM_IntArray::
VM_IntArray (int def_value, int step, int start_size) : List (NULL), DefValue (def_value), Step (step), Size (0)
{
    tr_assert (step > 0);
    if (start_size > 0)
	Resize (start_size);
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
VM_IntArray::
~VM_IntArray ()
{
    if (List != NULL)
	delete[] List;
    Size = 0;
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
int &VM_IntArray::
operator[] (int index)
{
    if (index >= 0) {
        if (index >= Size) Resize (index+1);
        return List[index];
    }
    return DefValue;
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
const int &VM_IntArray::
operator[] (int index) const
{
    if ((index >= 0) && (index < Size))
	return List[index];
    return DefValue;
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
void VM_IntArray::
Recreate()

{
    delete[] List;
    if (Size > 0)
	List = new int [Size];
    else
	List = NULL;
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
void VM_IntArray::
Resize (int size)
{
    tr_assert (size >= 0);
    if (List == NULL && Size > 0)
      {
	Recreate();
        for (int zz = 0; zz < Size; zz++)
            List[zz] = DefValue;
      }
    if (size > Size) {
        int new_size = (((size -1)/Step) +1) * Step;

        int *temp = new int [new_size];
        if (Size > 0)
            memcpy (temp, List, Size * sizeof (int));
        for (int zz = Size; zz < new_size; zz++)
            temp[zz] = DefValue;

        delete[] List;
        Size = new_size;
        List = temp;
    }
}

/* ----------------------------------------- VMInt16Array utility class --------------------------------------*/

    /****************************************************************************/
    /*                                                                            */
    /****************************************************************************/
VM_Int16Array::
VM_Int16Array (int16 def_value, int step, int start_size) : List (NULL), DefValue (def_value), Step (step), Size (0)
{
    tr_assert (step > 0);
    if (start_size > 0)
	Resize (start_size);
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
VM_Int16Array::
~VM_Int16Array ()
{
    if (List != NULL)
	delete[] List;
    Size = 0;
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
int VM_Int16Array::
operator== (const VM_Int16Array& obj)

{
    int equal = FALSE;
    if (GetSize() == obj.GetSize())
    {
        if (memcmp (GetArray(), obj.GetArray(), GetSize()*sizeof(int16)) == 0)
            equal = TRUE;
    }
    return equal;
}


/****************************************************************************/
/*                                                                            */
/****************************************************************************/
VM_Int16Array& VM_Int16Array::
operator= (const VM_Int16Array& obj)

{
  Resize(obj.Size);
  for (int ind = 0; ind < obj.Size; ind++)
    List[ind] = obj.List[ind];

  return *this;
}


/****************************************************************************/
/*                                                                            */
/****************************************************************************/
void VM_Int16Array::
ExchangeContents (VM_Int16Array& obj)

{
      int16* tmp = List;
      List = obj.List;
      obj.List = tmp;
}


/****************************************************************************/
/*                                                                            */
/****************************************************************************/
int16 &VM_Int16Array::
operator[] (int index)
{
    if (index >= 0) {
        if (index >= Size) Resize (index+1);
        return List[index];
    }
    return DefValue;
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
const int16 &VM_Int16Array::
operator[] (int index) const
{
    if ((index >= 0) && (index < Size))
	return List[index];
    return DefValue;
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
void VM_Int16Array::
SetArray (int num_elements, int16* values)

{
    Resize(num_elements);
    for (int ind = 0; ind < num_elements; ind++)
	List[ind] = values[ind];
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
void VM_Int16Array::
Recreate()

{
    delete[] List;
    if (Size > 0)
	List = new int16 [Size];
    else
	List = NULL;
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
void VM_Int16Array::
Clean()

{
    delete[] List;
    List = NULL;
    Size = 0;
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
void VM_Int16Array::
Resize (int size)
{
    tr_assert (size >= 0);
    if (List == NULL && Size > 0)
      {
	Recreate();
        for (int zz = 0; zz < Size; zz++)
            List[zz] = DefValue;
      }
    if (size > Size) {
        int new_size = (((size -1)/Step) +1) * Step;

        int16 *temp = new int16 [new_size];
        if (Size > 0)
            memcpy (temp, List, Size * sizeof (int16));
        for (int zz = Size; zz < new_size; zz++)
            temp[zz] = DefValue;

        delete[] List;
        Size = new_size;
        List = temp;
    }
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
void VM_Int16Array::
Zap ()
{
    memset ((char*)List, DefValue, Size * sizeof(int16));
}


//============================================================================================================
//============================================================================================================
// PatternAddrXref 
// 
// Pattern Address Cross reference (translates between source and destination addresses, used by 
// X2 patterns and Scan patterns.
//============================================================================================================
//============================================================================================================


    /**************************************************************************************************
     The PatternAddrXref class is used as a cross reference between the orignal pattern and the
     translated pattern. This class contains an entry for each vector (or set of vectors) that
     is translated to a different number of vectors the the translated pattern. For EFM patterns
     an entry is made for each vector that has a rpt micro instruction on it ( this rpt could
     be on the vector from the original pattern or by compressing vectors in the original pattern).

     The address information contained is obtained by a two step processing of the vector data.
     The first step is to compress all duplicate vectors into repeat vectors. The OrigEnd
     element in this table repsents the original end address of the compressed vectors. The Addrs element
     contains the address of the new compressed vector. The second step of the process is to expand the
     repeat vectors because of the translation needs. The NewEnd element is the address that is the last
     vector of the expanded rpt. If compression is not used, the Addrs element is the address of the

     a simple pattern example for creating an EFM pattern follows.

     original pattern             compressed pattern          expanded EFM pattern

     0  x                         0 x                         0  x
     1  y                         1 y                         1  y 
     2  x                         2 x rpt 3                   2  x 
     3  x                         3 y rpt 5                   3  x
     4  x                         4 x rpt 5                   4  x
     5  y                         5 z                         5  y
     6  y rpt 3                   6 y                         6  y rpt 2 // repeat 6/7 2 times
     7  y                                                     7  y
     8  x rpt 5                                               8  x rpt 2  // repeat 8/9 2 times
     9  z                                                     9  x 
     10 y                                                    10  x
                                                             11  z
                                                             12  y

     PatternAddrXref
	Index Addr OrigEnd NewEnd						     
	   0    2      4      4       // entry for x rpt 3 created by compression
	   1    3      7      7       // entry for y rpt 5 from orig rpt 3 + compression
	   2    4      8     10       // entry for x rpt 5 from orig pattern

      From this information it is possible to calculate the original address of a vector given its new
      address. This s done by the following steps.
         1. Search through the table and find the index of the entry that has the largest NewEnd that
	    is less than or equal to the the new_address.
	 2. Calcluate the offest between the NewEnd[match_index] and the new_address. This is the number
	    of vectors that the requested vector is after the previous repeat exansions end.
	 3. Using this offset, calculate the address of the vector in the compressed pattern. This is
	    done by adding the offset to Addr[match_index]. If this number is greater than Addr[match_index+1]
	    then the compressed address is set to Addr[match_index+1].
	 4. If not using compression, the orig_start = orig_end = compressed address (return the result)
	 5. if using compress, calculate the orig_start and orig_end addresses. This is done by searching for
	    the compressed address in the Addr element. calculating the offset from the new matched index, if
	    the offset = 0, this means that this vector was compressed, the end_addr is the OrgEnd[new_match_index]
	    + offsets. The start addr = OrigEnd[new_match_index -1] + (Addr[new_match_index] - Addr[new_match_index -1]);
	    if the offset is != 0, the start_addr = end_addr.

     
     *************************************************************************************************/

PatternAddrXref::
PatternAddrXref(int compress): BaseSharedObject(),
use_compression(compress),
num_elements(0),
invalid(FALSE),
Addrs(BASE_SHARED_SHMINFO, -1, 128, 0),
OrigEnd(BASE_SHARED_SHMINFO, -1, 128, 0),
NewEnd(BASE_SHARED_SHMINFO, -1, 128, 0)

{
}

/****************************************************************************/
/*                                                                            */
/****************************************************************************/
PatternAddrXref::
~PatternAddrXref()

{
}


/****************************************************************************/
/*                                                                            */ 
/****************************************************************************/
void PatternAddrXref::
DebugDump (FILE *file, unsigned int indent, const char* selector) const

{

    fprintf (file, "\n");
    PatternAddrXref * const non_const_ptr = (PatternAddrXref* const) this;
    fprintf (file, "%sDebugDump of PatternAddrXref, selector = %s \n", EV_NS(Indent(indent)), EV_NS(selector));
    fprintf (file, "%sSize = %d \n", EV_NS(Indent(indent+1)), num_elements );
    fprintf (file, "%sUse Compression = %d \n", EV_NS(Indent(indent+1)), use_compression);
    fprintf (file, "\n");
    fprintf (file, "%sRec[n] = (addr, orig_end, new_end) \n", EV_NS(Indent(indent+2)));
    
    int* addrs = Addrs.GetArray();
    int* orig_end = OrigEnd.GetArray();
    int* new_end = NewEnd.GetArray();

    for (int index = 0; index < num_elements; index++)
	if (use_compression)
	    fprintf (file, "%sAddrXref[%d] = (%d, %d, %d)\n", EV_NS(Indent(indent+2)), index, addrs[index],
		     orig_end[index], new_end[index]);
	else
	    fprintf (file, "%sAddrXref[%d] = (%d, %d, %d)\n", EV_NS(Indent(indent+2)), index, addrs[index],
		     -1, new_end[index]);
    fprintf (file, "%sEnd PatternAddrXref DebugDump \n", EV_NS(Indent(indent)));
}






//============================================================================================================
//============================================================================================================
// PatternEvoXref 
// 
// Pattern Evo Cross reference (translates between source line number and vector, used by
// SVM patterns.
//============================================================================================================
//============================================================================================================

#if defined(STAND_ALONE)
int PatternEvoXref::Incrementer = 1;
#endif	// defined(STAND_ALONE)

/**************************************************************************************************
  The PatternEvoXref class is used as a cross reference between the vector number and the evo
  line number. This class is derived from PatternAddrXref to use its member variables. It redefines
  the following methods to behave differently from those of PatternAddrXref.
  *************************************************************************************************/
PatternEvoXref::
PatternEvoXref(int compress):
    PatternAddrXref(compress)
{
    PatternEvoXref::Incrementer = 1;
}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
PatternEvoXref::
~PatternEvoXref()
{
}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
void PatternEvoXref::
AddEntry (int evo_line_number, int vector_addr)
{
    if (num_elements > 0) {
	int line_offset = evo_line_number - Addrs[num_elements - 1];
	int vector_offset = (vector_addr - NewEnd[num_elements - 1]) * PatternEvoXref::Incrementer;
	if (vector_offset == line_offset)
	    return;
	// Add entry for changing increment value
	PatternEvoXref::Incrementer = line_offset - (vector_offset - PatternEvoXref::Incrementer);
	Addrs[num_elements]  = -1;
	NewEnd[num_elements] = PatternEvoXref::Incrementer;
	num_elements++;
    }
    // Add entry for current addr, new_end pair
    Addrs[num_elements]  = evo_line_number;	// stores the evo_line_number
    NewEnd[num_elements] = vector_addr;		// stores the vector_number
    num_elements++;
}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int PatternEvoXref::
FindMatch(int *vector_array, int *line_array, int size, int &incrementer, int vector) const
{
    // this method searches the locations in the vector_array for the largest vector that is
    // not greater than vector, and returns the index in the array corresponding to that value.
    // if vector is less than the first element in the vector_array -1 is returned.
    // The vector_array is a NOT a sorted array of vector_addresses. It contains incrementer
    // values inbetween (identified by -1 in line_array[index] position)

    incrementer = 1;
    if (size == 0) return -1;
    if (vector < vector_array[0]) return -1;			// check to see if no match
    
    if (size == 1) return 0;
    else
    {
	if (vector == vector_array[0]) return 0;		// check begining of array

	// do a linear search to find the index whose value is the largest value that is
	// less than or equal to the search vector.
	int last_non_incrementer_index = 0, last_incrementer = incrementer;
	for (int index = 0; index < size; index++) {
	    if (line_array[index] == -1) {
		last_incrementer = incrementer;
		incrementer = vector_array[index];
		continue;
	    }
	    if (vector_array[index] == vector) return index;
	    if (vector_array[index]  > vector) {
		incrementer = last_incrementer;		// restore the incrementer to last value
		return last_non_incrementer_index;
	    }
	    last_non_incrementer_index = index;
	}
	return (size - 1);
    }
}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int PatternEvoXref::
GetEvoLineNumber(int vector, int& evo_line_number) const
{
    /*
      This method calculates the evo line number, given the vector in the PatternLV.
      This is done by using the PatternEvoXref data and doing the following steps.
      1. Search through the table and find the index of the entry that has the
         largest NewEnd that is less than or equal to the the vector (ignoring the
	 incremeter entries).
      2. Calcluate the offest between the NewEnd[match_index] and the vector. This
         is the number of vectors that the requested vector is after the previous
	 vector ends.
      3. Using this offset and incrementer, calculate the evo line number in pattern.
         This is done by adding the (offset * incrementer) to Addr[match_index].
    */	    
    if (num_elements == 0) {
	evo_line_number = vector;
	return TRUE;
    }
    
    int* addrs = Addrs.GetArray();
    int* new_end = NewEnd.GetArray();
    int new_end_size = num_elements;
    int incrementer = 1;

    // find the EndAddr element that matches the vector passed in
    int match_index = FindMatch(new_end, addrs, new_end_size, incrementer, vector);
    if (match_index == -1)  // this means the vector we are looking for is before the first vector addr or the array size is 0
    {
	evo_line_number = vector;
    }
    else
    {
	int match_value = new_end[match_index];            // get the previous evo_line_number.
	int offset = vector - match_value;                   // get the offset from the matched vector
	evo_line_number = addrs[match_index] + offset * incrementer; // get the compressed address by adding the (offset * incrementer) to the vector.
    }

    return TRUE;                          // original vector is a specific vector
}



//============================================================================================================
//====================================================================================
//  EVP_DefaultVectorData - This class contains a virtual memory array of default
//  vector data. There is one entry for each WFTRefid that is used by the pattern.
//  When the a pattern is compiled that uses the DefaultVector, the pattern object 
//  will create a compiled version of the default vector for each WFTRef that is used
//  by the pattern. This will be reused by subsequent vectors that use the same WFTRef.
//  When the compile is complete the object will be Cleared  out (all the memory that
//  it uses will be freed).
//
//============================================================================================================
//============================================================================================================
  
//-------------------------------------------------------------------------------------------------------
// Constructor for the class, initialize to 0 default vectors, num_pins = 0;
//-------------------------------------------------------------------------------------------------------
EVP_DefaultVectorData::
EVP_DefaultVectorData():
    NumPins(0), NumDefaultVectors(0), DefaultVectors(NULL),
    sm_AliasGroupIdContainer(),
    sm_PSelIdContainer(),
    sm_DirIdContainer()
{
}

//-------------------------------------------------------------------------------------------------------
// Destruct the object, free any memory allocated by this object.
//-------------------------------------------------------------------------------------------------------
EVP_DefaultVectorData::
~EVP_DefaultVectorData()
{
  Clear();
}

//-------------------------------------------------------------------------------------------------------
// Sets the NumPins data member which is used when DefaultVectorData is allocated 
// for each new wftrefid that is encountered during the compile.
//-------------------------------------------------------------------------------------------------------
void EVP_DefaultVectorData::
SetNumPins (int num_pins)
{
  NumPins = num_pins;
}

//-------------------------------------------------------------------------------------------------------
// Returns the NumPins data member which is used when DefaultVectorData is allocated 
// for each new wftrefid that is encountered during the compile.
//-------------------------------------------------------------------------------------------------------
int EVP_DefaultVectorData::
GetNumPins () const
{
  return NumPins;
}

//-------------------------------------------------------------------------------------------------------
// Returns the size of the array of default vector pointers. This is the 
// number of possible wftrefids that have default vectors compiled (not all
// of the entries in the list will be used, a pattern could use wftrefid 1 and 4
// only and this list will contain the following entrys.
//
//  DefaultVector[0] = NULL
//  DefaultVector[1] = default vector for wftrefid 1
//  DefaultVector[2] = NULL
//  DefaultVector[3] = NULL
//  DefaultVector[4] = default vector for wftrefid 4
//-------------------------------------------------------------------------------------------------------
int EVP_DefaultVectorData::
GetNumWftrefids() const
{
  return NumDefaultVectors;
}

//-------------------------------------------------------------------------------------------------------
// Returns a pointer to the data for the default vector that uses the specified wftrefid.
// If a default vector has not been compiled yet for this wftrefid NULL will be returned.
//-------------------------------------------------------------------------------------------------------
int16* EVP_DefaultVectorData::
GetDefaultVectorData(int lwftrefid)
  
{
  if (DefaultVectors == NULL) return NULL;
  if (lwftrefid >= NumDefaultVectors ||  DefaultVectors[lwftrefid] == NULL) return NULL;
  return DefaultVectors[lwftrefid]->GetArray();
}

//-------------------------------------------------------------------------------------------------------
// Removes any memory created by this object.
//-------------------------------------------------------------------------------------------------------
void EVP_DefaultVectorData::
Clear()    
  
{
  for (int index = 0; index < NumDefaultVectors; index++)
    delete DefaultVectors[index];
  delete [] DefaultVectors;

  DefaultVectors = NULL;
  NumDefaultVectors = 0;
}


//-------------------------------------------------------------------------------------------------------
// Allocates memory a default vector that is compiled with the specified wftref id.
//-------------------------------------------------------------------------------------------------------
int16* EVP_DefaultVectorData::
AllocateVectorData (int lwftrefid)
  
{
  if (lwftrefid >= NumDefaultVectors || DefaultVectors[lwftrefid] == NULL) {
    Resize(lwftrefid+1);
    DefaultVectors[lwftrefid] = new VM_PinDataArray(0, 1, NumPins);
  }
  return DefaultVectors[lwftrefid]->GetArray();
}


  //-------------------------------------------------------------------------------------------------------
  // Adds more elements to the list of DefaultVectors. This just changes the size of the list
// of pointers. To create space for default vector data for a specified wftrefid use the 
// AllocateVectorData method.
//-------------------------------------------------------------------------------------------------------
void EVP_DefaultVectorData::
Resize (int num_elements)
  
{
  if (num_elements > NumDefaultVectors)
    {
      VM_PinDataArray** temp_arr = new VM_PinDataArray*[num_elements];
      int index = 0; 
      for (index = 0; index < NumDefaultVectors; index++)
	temp_arr[index] = DefaultVectors[index];
      
      for (index = NumDefaultVectors; index < num_elements; index++)
	temp_arr[index] = NULL;
      
      NumDefaultVectors = num_elements;
      delete [] DefaultVectors;
      DefaultVectors = temp_arr;
    }
}
 
const VM_PatDataPerDataRatio& EVP_DefaultVectorData::
GetAliasGroupIdContainer() const
{
    return sm_AliasGroupIdContainer;
}

const VM_PatDataPerDataRatio& EVP_DefaultVectorData::
GetPSelIdContainer() const
{
    return sm_PSelIdContainer;
}

const VM_PatDataPerDataRatio& EVP_DefaultVectorData::
GetDirIdContainer() const
{
    return sm_DirIdContainer;
}
  
void EVP_DefaultVectorData::
SetAliasGroupIdContainer(const VM_PatDataPerDataRatio& data)
{
    sm_AliasGroupIdContainer = data;
}

void EVP_DefaultVectorData::
SetPSelIdContainer(const VM_PatDataPerDataRatio& data)
{
    sm_PSelIdContainer = data;
}

void EVP_DefaultVectorData::
SetDirIdContainer(const VM_PatDataPerDataRatio& data)
{
    sm_DirIdContainer = data;
}

//============================================================================================================
//============================================================================================================
//  EVP_ScanSupportData - This class contains array of background vector data.
//                        The first entry is the DefaultBackground vector which may or may not exist.
//============================================================================================================
//============================================================================================================
#define NUM_BACKGROUNDID_PARSE_STATES  5     // number of states to use in the label parser state machine
  
//------------------------------------------------------------------------------
// Constructor for the class, initialize to 0 default vectors, num_pins = 0;
//------------------------------------------------------------------------------
EVP_ScanSupportData::
EVP_ScanSupportData(PatternLV* parent) :
  BaseSharedObject(),
  ParentPtr(parent),
  NumPins(0),
  MaxPgid(0),
  NumBackgroundVectors(0),
  BackgroundVecData(BASE_SHMINFO, 0, 1, 0, 1, 0),
  VectorIds(BASE_SHMINFO, 0, 1, 0),
  BackgroundStrIndex(BASE_SHMINFO, 0, 1, 0),
  NumBackgroundStrings(0),
  BackgroundVecStr(BASE_SHMINFO, 0, 1, 0, 1, 0),
  BackgroundIds(),
  NumLoadBackground(0),
  DefaultDefined(0),
  DomainGwidIds(BASE_SHMINFO, -1, 1, 0),
  ScanSubsetNames(BASE_SHARED_SHMINFO, 1, 0),
  ScanSubsetPinNames(BASE_SHARED_SHMINFO),
  ScanSubsetPinLengths(BASE_SHMINFO, -1),
  ScanSubsetPinFillMode(BASE_SHMINFO, -1),
  ScanSubsetPinFillAlias(BASE_SHARED_SHMINFO),
  ScanSubsetPinPgids(BASE_SHARED_SHMINFO, -1, 1, 0),
  ScanSubsetPinLineNumbers(BASE_SHARED_SHMINFO, -1, 1, 0),
  ScanSubsetDirties(BASE_SHARED_SHMINFO, 0, 1, 0),
  ScanSubsetPinSignalHeaderIds(BASE_SHARED_SHMINFO, -1, 1, 0),
  ScanWorkSpacePtr(),
  cache_scan_ws_ptr(NULL),
  cache_scan_ws_toc(NULL),
  ScanIdToCellId(BASE_SHMINFO, -1, 1, 0, 1, 0),
  DomainPSelIds(BASE_SHMINFO, -1, 1, 0),
  DomainDirIds(BASE_SHMINFO, -1, 1, 0)
{
    // Intentionally left blank
}

//------------------------------------------------------------------------------
// Destruct the object, free any memory allocated by this object.
//------------------------------------------------------------------------------
EVP_ScanSupportData::
~EVP_ScanSupportData()
{
    int num_scan_headers = ScanSubsetPinSignalHeaderIds.LargestDefined() +1;
    PatternLV* patlv = GetParent();

    for (int scan_index = 0; scan_index < num_scan_headers; scan_index++) {

	EV_HeaderId headerid = EV_HeaderId(ScanSubsetPinSignalHeaderIds[scan_index]);
	int headeridv = (int)headerid;

#if !defined(STAND_ALONE)

	if (patlv != NULL && headeridv >= 0) {
	    // remove the header id from the local to globalid list in the patternlv object
	    EV_HeaderIdArray* ltogshids = (EV_HeaderIdArray*)patlv->GetLtoGSHIds();
	    if (ltogshids != NULL) {
		int localid = ltogshids->FindValue(headeridv);
		if (localid > 0)
		    (*ltogshids)[scan_index] = -1;
	    }
	}

#endif // !defined(STAND_ALONE)

	EVO_SignalHeader* sh = headerid.GetHeader();
	if (sh != NULL) {
#if !defined(STAND_ALONE)
	    sh->DelAncestor(patlv);
#endif // !defined(STAND_ALONE)

            sh->Destruct();
	}
    }
}

// -----------------------------------------------------------------------------
// Initialize the data arrays and values for the ScanSupportData object
// -----------------------------------------------------------------------------
void EVP_ScanSupportData::
Initialize (int num_pins, int num_vectors, int max_pgid, int num_strings) 
{
  NumPins = num_pins;
  MaxPgid = max_pgid;
  BackgroundVecData.PreSize(num_vectors, max_pgid);
  VectorIds.PreSize(num_vectors);
  BackgroundStrIndex.PreSize(num_vectors);
  BackgroundVecStr.PreSize(num_strings, num_pins+1);
  DomainGwidIds.PreSize(num_vectors);
  DomainPSelIds.PreSize(num_vectors);
  DomainDirIds.PreSize(num_vectors);
}

//------------------------------------------------------------------------------
// Returns the NumPins data member which is used when ScanSupportData is
// allocated for each new background vector.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetNumPins () const
{
  return NumPins;
}

//------------------------------------------------------------------------------
// Returns the MaxPgid data member which is used when BackgroundVector is
// allocated for each new background vector.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetMaxPgid () const
{
  return MaxPgid;
}

//------------------------------------------------------------------------------
// Returns the number of background vectors defined.  This is the combination
// of background strings and wfrefs.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetNumBackgroundVectors() const
{
  return NumBackgroundVectors;
}

//------------------------------------------------------------------------------
// Returns the number of background vector strings.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetNumBackgroundStrings() const
{
  return NumBackgroundStrings;
}

//------------------------------------------------------------------------------
// Returns a pointer to the data for the background vector that uses the specified index.
//------------------------------------------------------------------------------
int16* EVP_ScanSupportData::
GetBackgroundVectorData(int index)
{
  if (index >= NumBackgroundVectors ) {
      NumBackgroundVectors = index + 1;
      BackgroundVecData[index][MaxPgid];  // allocate the space
  }
  return BackgroundVecData[index].GetArray();
}


//------------------------------------------------------------------------------
// Get the array of background vector ids.
//------------------------------------------------------------------------------
int* EVP_ScanSupportData::
GetVectorIdsData ()
{
  return VectorIds.GetArray();
}


//------------------------------------------------------------------------------
// Get the background vector id at the specified index.
//------------------------------------------------------------------------------
int* EVP_ScanSupportData::
GetVectorId (int index)
{
  return &VectorIds[index];
}

// //------------------------------------------------------------------------------
// // Get the array of background domain gwid ids.
// //------------------------------------------------------------------------------
// int* EVP_ScanSupportData::
// GetDomainGwidIdsArray ()
// {
//   return DomainGwidIds.GetArray();
// }

//------------------------------------------------------------------------------
// Get the background domain gwid id at the specified index.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetDomainGwidId (int index) const
{
  return DomainGwidIds[index];
}

//------------------------------------------------------------------------------
// Set the background domain gwid id at the specified index.
//------------------------------------------------------------------------------
void EVP_ScanSupportData::
SetDomainGwidId (int index, int value)
{
    DomainGwidIds[index] = value;
}

// //------------------------------------------------------------------------------
// // Get the array of background psel ids.
// //------------------------------------------------------------------------------
// int* EVP_ScanSupportData::GetDomainPSelIdsArray ()
// {
// 	return DomainPSelIds.GetArray();
// }

//------------------------------------------------------------------------------
// Get the background psel id at the specified index.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::GetDomainPSelId (int index) const
{
    return DomainPSelIds[index];
}

//------------------------------------------------------------------------------
// Set the background psel id at the specified index.
//------------------------------------------------------------------------------
void EVP_ScanSupportData::SetDomainPSelId (int index, int value)
{
    DomainPSelIds[index] = value;
}

// //------------------------------------------------------------------------------
// // Get the array of background vector domain direction ids.
// //------------------------------------------------------------------------------
// int* EVP_ScanSupportData::
// GetDomainDirIdsArray ()
// {
//     return DomainDirIds.GetArray();
// }

//------------------------------------------------------------------------------
// Get the background direction id at the specified index.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetDomainDirId (int index) const
{
    return DomainDirIds[index];
}

//------------------------------------------------------------------------------
// Set the background direction id at the specified index.
//------------------------------------------------------------------------------
void EVP_ScanSupportData::
SetDomainDirId (int index, int value)
{
    DomainDirIds[index] = value;
}

//------------------------------------------------------------------------------
// Returns the array of BackgroundStringIndex values.
//------------------------------------------------------------------------------
int16* EVP_ScanSupportData::
GetBackgroundStrIndexArray()
{
  return (int16*)BackgroundStrIndex.GetArray();
}


//------------------------------------------------------------------------------
// Returns an index to the BackgroundVecStr array given the index to the
// BackgroundVecData.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetBackgroundStrIndex(int index) const
{
  int background_str_index;
  if (index < 0 || index >= NumBackgroundVectors)
      background_str_index = -1;
  else
      background_str_index = (int)BackgroundStrIndex[index];
  return background_str_index;
}


//------------------------------------------------------------------------------
// Returns an index to the BackgroundVecStr array given the background id string.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetBackgroundStrIndex(const char* background_id)
{
    if (background_id == NULL)
	background_id = DEFAULT_BACKGROUND_ID;
    
    int background_str_index = BackgroundIds.FindName(background_id);
    if (background_str_index < 0)
	background_str_index = -1;
    return background_str_index;
}


//------------------------------------------------------------------------------
// Returns a pointer to the background string given the index.
//------------------------------------------------------------------------------
const char* EVP_ScanSupportData::
GetBackgroundString(int background_str_index) const
{
    if ((background_str_index == 0 && DefaultDefined == 0) ||
	    background_str_index < 0 || background_str_index >= NumBackgroundStrings)
	return (const char*)NULL;
    return (const char*)BackgroundVecStr[background_str_index].GetArray();
}


//------------------------------------------------------------------------------
// Returns a pointer to the background string given the background_id.
//------------------------------------------------------------------------------
const char* EVP_ScanSupportData::
GetBackgroundString(const char* background_id) const
{
    if (background_id == NULL)
	background_id = DEFAULT_BACKGROUND_ID;
    int background_str_index = BackgroundIds.FindName(background_id);
    return (GetBackgroundString(background_str_index));
}


//------------------------------------------------------------------------------
// Returns a pointer to the background string after storing the string.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
SetBackgroundString(const char* background_string, const char* background_id)
{
    if (background_id == NULL)
	background_id = DEFAULT_BACKGROUND_ID;
    // if no background string is loaded, initialize with default as entry 0
    if (NumBackgroundStrings == 0) {
	BackgroundIds.AddName(DEFAULT_BACKGROUND_ID, BASE_SHMINFO);
	NumBackgroundStrings++;
    }
    int background_str_index = BackgroundIds.FindName(background_id);
    if (background_str_index < 0) {
	background_str_index = BackgroundIds.AddName(background_id, BASE_SHMINFO);
	NumBackgroundStrings = background_str_index + 1;
    }
    else if (background_str_index == 0)
	DefaultDefined = (DefaultDefined == 0) ? 1 : DefaultDefined;

    if (background_str_index >= 0) {
	int len = strlen(background_string);
	BackgroundVecStr[background_str_index][len+1]; // allocate space
	char* storage = (char*)BackgroundVecStr[background_str_index].GetArray();
	strcpy (storage, background_string);
    }
    return background_str_index;
}

//------------------------------------------------------------------------------
// Set/Change the background identifier at given index.
//------------------------------------------------------------------------------
bool EVP_ScanSupportData::
SetBackgroundId(int background_str_index, const char* new_background_id)
{
    // if no background string is loaded, initialize with default as entry 0
    if (NumBackgroundStrings == 0) {
	BackgroundIds.AddName(DEFAULT_BACKGROUND_ID, BASE_SHMINFO);
	NumBackgroundStrings++;
    }
    if (background_str_index > 0) {
        if (background_str_index < BackgroundIds.NumNames()) {
            BackgroundIds.Rename(background_str_index, new_background_id, BASE_SHMINFO);
        }
        else {
            background_str_index = BackgroundIds.AddName(new_background_id, BASE_SHMINFO);
            NumBackgroundStrings = background_str_index + 1;
        }
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------
// Returns a pointer to the background_id string given the background string index.
//------------------------------------------------------------------------------
const char* EVP_ScanSupportData::
GetBackgroundId(int background_str_index) const
{
    if (background_str_index < 0 || background_str_index >= NumBackgroundStrings)
	return (const char*)NULL;
    return BackgroundIds.GetName(background_str_index);
}


//------------------------------------------------------------------------------
// Get the flag indicating the definition of the default background vector
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetDefaultDefined ()
{
    return DefaultDefined;
}


//------------------------------------------------------------------------------
// Get the index for an existing or new background index
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetBackgroundIndex (const char* background_id, int vector_id, int& new_flag)
{
    new_flag = 0;
    int ret_index = -1;
    int background_str_index = GetBackgroundStrIndex(background_id);
    if ((background_str_index == 0 && DefaultDefined == 0) || background_str_index < 0)
	return ret_index;
    int* vid_array = GetVectorIdsData();
    int16* str_index_array = GetBackgroundStrIndexArray();
    int num_background = GetNumBackgroundVectors();
    int ii;
    for (ii = 0; ii < num_background; ii++) {
	if (str_index_array[ii] != background_str_index || vid_array[ii] != vector_id)
	    continue;
	ret_index = ii;
	break;
    }
    if (background_str_index == 0 && DefaultDefined == 1) {
	ret_index = 0;
	new_flag = 1;
	DefaultDefined = 2;
	BackgroundStrIndex[ret_index] = background_str_index;
    }
    if (ret_index < 0) {
	if (num_background == 0 && background_str_index != 0)
	    ret_index = 1;  // leave a space for the default background vector
	else
	    ret_index = num_background;
	new_flag = 1;
	BackgroundStrIndex[ret_index] = background_str_index;
    }
    return ret_index;
}



#ifdef STAND_ALONE

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetSubsetPinPgid
//  Description:
//
//  Get the pgid that represents the pins of a the corresponding SubsetPins.
//
//-----------------------------------------------------------------------------
EV_Pgid EVP_ScanSupportData::
GetScanSubsetPinPgid(int rec_index, int index) const
{
    EV_Pgid pins = EV_Pgid::NIL;

    if ((index >=0) && (rec_index <= ScanSubsetPinPgids.LargestDefined())) {
        pins = EV_Pgid(ScanSubsetPinPgids[rec_index][index]);
    }

    return pins;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetScanSubsetPinPgid
//
//  Description:
//
//  Specify the pgid that represents the pins of a the corresponding ScanSubsetPins.
//
//-----------------------------------------------------------------------------
bool  EVP_ScanSupportData::
SetScanSubsetPinPgid(int rec_index, int index, EV_Pgid pins)
{
    bool status = false;
    if (index >=0) {
        status = true;
	ScanSubsetDirties[rec_index] = true;
        ScanSubsetPinPgids[rec_index][index] = (int)pins;
    }
    return status;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetScanSubsetPinLineNumber
//  Description:
//
//  Get the Source code Line Number for a the corresponding ScanSubsetPins definition.
//
//-----------------------------------------------------------------------------
int EVP_ScanSupportData::
GetScanSubsetPinLineNumber(int index) const
{
    int lineNumber = -1;

    if ((index >=0) && (index <= ScanSubsetPinLineNumbers.LargestDefined())) {
        lineNumber = ScanSubsetPinLineNumbers[index];
    }

    return lineNumber;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetScanSubsetPinLineNumber
//
//  Description:
//
//  Specify the source code line number for the corresponding SubsetPins definition.
//
//-----------------------------------------------------------------------------
bool EVP_ScanSupportData::
SetScanSubsetPinLineNumber(int index, int lineNumber)
{
    bool status = false;
    if (index >=0) {
        status = true;
        ScanSubsetDirties[index] = true;
        ScanSubsetPinLineNumbers[index] = lineNumber;
    }
    return status;
}


#endif // STAND_ALONE



//------------------------------------------------------------------------------
// Returns the number of ScanSubsetRecords are defined.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetNumScanSubsetRecords() const
{
    return (ScanSubsetNames.LargestDefined() + 1);
}


//------------------------------------------------------------------------------
// Return the ScanSubsetRecord name for the given rec_index.
//------------------------------------------------------------------------------
const char* EVP_ScanSupportData::
GetScanSubsetRecordName(int rec_index) const
{
    const char* pin_name = NULL;
    if ((rec_index >= 0) && (rec_index < GetNumScanSubsetRecords())) {
        pin_name = ScanSubsetNames[rec_index];
    }
    return (pin_name);
}

//------------------------------------------------------------------------------
// Set the ScanSubsetRecord name for the given rec_index.
//------------------------------------------------------------------------------
bool EVP_ScanSupportData::
SetScanSubsetRecordName(int rec_index, const char* name)
{
    bool status = false;
    if (rec_index >= 0) {
        status = true;
        ScanSubsetNames.Submit(rec_index, name);
    }
    return (status);
}

#if !defined(STAND_ALONE)

//------------------------------------------------------------------------------
// Returns true if deleting the scan subset record is valid. You cannot
// delete a scan subset record if it is used in the pattern.
//------------------------------------------------------------------------------
bool EVP_ScanSupportData::
ScanSubsetRemovable(int rec_index) const
{
    bool removable = true;
    PatternLV* patlv = GetParent();
    if (patlv == NULL) return false;
    int status = 0;	
    EV_HeaderId header_id = GetScanSubsetPinRecordSignalHeaderId(rec_index);

    // check to see if this headerid is used in the pattern, use the ltogvectorids
    // to get the list of signalheaders used in vectors for this pattern.
    const IntArray* ltogvectorids = patlv->GetLtoGVectorIds();
    int num_vector_ids = ltogvectorids->LargestDefined() +1;
    if (num_vector_ids > 0) {
	int* vecids = ltogvectorids->GetArray();
	for (int vecid_index = 0; vecid_index < num_vector_ids && removable == true; vecid_index++) {
	    EVP_VectorID vecid(vecids[vecid_index]);
	    EV_HeaderId shid = vecid.GetHeaderID();
	    if (shid == header_id)
		removable = false;
	}
    }

    return removable;
}



//------------------------------------------------------------------------------
// Delete the ScanSubsetRecord at the given rec_index.
//------------------------------------------------------------------------------
bool EVP_ScanSupportData::
DeleteScanSubsetRecord(int rec_index)
{
    bool status = false;
    if ((rec_index >= 0) && (rec_index < GetNumScanSubsetRecords())) {
        status = true;
        ScanSubsetNames.Squeeze(rec_index);
        ScanSubsetPinNames.Squeeze(rec_index);
        EV_HeaderId headerId = GetScanSubsetPinRecordSignalHeaderId(rec_index);
        EV_HeaderId::Deallocate(headerId);
        ScanSubsetPinSignalHeaderIds.Squeeze(rec_index);
	ScanSubsetDirties.Squeeze(rec_index);
    }
    return (status);
}

#endif // !defined(STAND_ALONE)


//------------------------------------------------------------------------------
// Returns the number of pin records defined in ScanSubsetRecord.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetNumScanSubsetPinRecords(int rec_index) const
{
    int num_pin_records = 0;
    if ((rec_index >= 0) && (rec_index < ScanSubsetPinNames.GetSize())) {
        num_pin_records = ScanSubsetPinNames[rec_index].LargestDefined() + 1;
    }
    return (num_pin_records);
}

//------------------------------------------------------------------------------
// Return the index pins of the ScanSubsetRecord for the given rec_index.
//------------------------------------------------------------------------------
const char* EVP_ScanSupportData::
GetScanSubsetPinRecordPins(int rec_index, int index) const
{
    const char* pins = NULL;
    if ((rec_index >= 0) && (rec_index < GetNumScanSubsetRecords()) && (index >= 0) && (index < GetNumScanSubsetPinRecords(rec_index))) {
        pins = ScanSubsetPinNames[rec_index][index];
    }
    return (pins);
}

//------------------------------------------------------------------------------
// Set the index pins of the ScanSubsetRecord for the given rec_index.
//------------------------------------------------------------------------------
bool EVP_ScanSupportData::
SetScanSubsetPinRecordPins(int rec_index, int index, const char* pin_list)
{
    bool status = false;
    if ((rec_index >= 0) && (index >= 0)) {
        status = true;
        ScanSubsetPinNames[rec_index].Submit(index, pin_list);
	ScanSubsetDirties[rec_index] = true;
    }
    return (status);
}

//------------------------------------------------------------------------------
// Return the index scan chain length of the ScanSubsetRecord for the given rec_index.
// Returns -1, if scan chain length is not defined or either rec_index or index is invalid.
//------------------------------------------------------------------------------
int EVP_ScanSupportData::
GetScanSubsetPinRecordLength(int rec_index, int index) const
{
    int scan_chain_length = -1;
    if ((rec_index >= 0) && (rec_index < GetNumScanSubsetRecords()) && (index >= 0) && (index < GetNumScanSubsetPinRecords(rec_index))) {
        scan_chain_length = ScanSubsetPinLengths[rec_index][index];
    }
    return (scan_chain_length);
}

//------------------------------------------------------------------------------
// Set the index scan chain length of the ScanSubsetRecord for the given rec_index.
//------------------------------------------------------------------------------
bool EVP_ScanSupportData::
SetScanSubsetPinRecordLength(int rec_index, int index, int scan_chain_length)
{
    bool status = false;
    if ((rec_index >= 0) && (index >= 0)) {
        status = true;
        ScanSubsetPinLengths[rec_index][index] = scan_chain_length;
    }
    return (status);
}

//------------------------------------------------------------------------------
// Return the index fill mode of the ScanSubsetRecord for the given rec_index.
// Returns -1, if fill mode is not defined or either rec_index or index is invalid.
//------------------------------------------------------------------------------
SignalHeaderScanFillMode EVP_ScanSupportData::
GetScanSubsetPinRecordFillMode(int rec_index, int index) const
{
    SignalHeaderScanFillMode fill_mode = (SignalHeaderScanFillMode)-1;
    if ((rec_index >= 0) && (rec_index < GetNumScanSubsetRecords()) && (index >= 0) && (index < GetNumScanSubsetPinRecords(rec_index))) {
        fill_mode = (SignalHeaderScanFillMode)(ScanSubsetPinFillMode[rec_index][index]);
    }
    return (fill_mode);
}

//------------------------------------------------------------------------------
// Set the index fill mode of the ScanSubsetRecord for the given rec_index.
//------------------------------------------------------------------------------
bool EVP_ScanSupportData::
SetScanSubsetPinRecordFillMode(int rec_index, int index, SignalHeaderScanFillMode fill_mode)
{
    bool status = false;
    if ((rec_index >= 0) && (index >= 0)) {
        status = true;
        ScanSubsetPinFillMode[rec_index][index] = (int)fill_mode;
    }
    return (status);
}

//------------------------------------------------------------------------------
// Return the index fill alias of the ScanSubsetRecord for the given rec_index.
// Returns NULL, if fill alias is not defined or either rec_index or index is invalid.
//------------------------------------------------------------------------------
const char* EVP_ScanSupportData::
GetScanSubsetPinRecordFillAlias(int rec_index, int index) const
{
    const char* fill_alias = NULL;
    if ((rec_index >= 0) && (rec_index < GetNumScanSubsetRecords()) && (index >= 0) && (index < GetNumScanSubsetPinRecords(rec_index))) {
        fill_alias = ScanSubsetPinFillAlias[rec_index][index];
    }
    return (fill_alias);
}

//------------------------------------------------------------------------------
// Set the index fill alias of the ScanSubsetRecord for the given rec_index.
//------------------------------------------------------------------------------
bool EVP_ScanSupportData::
SetScanSubsetPinRecordFillAlias(int rec_index, int index, const char* fill_alias)
{
    bool status = false;
    if ((rec_index >= 0) && (index >= 0)) {
        status = true;
        ScanSubsetPinFillAlias[rec_index].Submit(index, fill_alias);
    }
    return (status);
}


#if !defined(STAND_ALONE)

//------------------------------------------------------------------------------
// Delete the index pins of the ScanSubsetRecord for the given rec_index.
//------------------------------------------------------------------------------
bool EVP_ScanSupportData::
DeleteScanSubsetPinsRecord(int rec_index, int index)
{
    bool status = false;
    if ((rec_index >= 0) && (rec_index < GetNumScanSubsetRecords()) && (index >= 0) && (index < GetNumScanSubsetPinRecords(rec_index))) {
        status = true;
        ScanSubsetPinNames[rec_index].Squeeze(index);
    }
    return (status);
}

#endif // !defined(STAND_ALONE)


//-----------------------------------------------------------------------------
//
//  EVP_ScanSupportData::GetScanSubsetPinRecordSignalHeaderId
//  Description:
//
//  Get the HeaderId that represents the SignalHeader for the corresponding SubsetPins.
//
//-----------------------------------------------------------------------------
EV_HeaderId EVP_ScanSupportData::
GetScanSubsetPinRecordSignalHeaderId(int index) const
{
    EV_HeaderId header_id = static_cast<EV_HeaderId>(-1);

    if ((index >=0) && (index <= ScanSubsetPinSignalHeaderIds.LargestDefined())) {
        header_id = static_cast<EV_HeaderId>(ScanSubsetPinSignalHeaderIds[index]);
    }

    return header_id;
}


//-----------------------------------------------------------------------------
//
//  EVP_ScanSupportData::SetScanSubsetPinRecordSignalHeaderId
//
//  Description:
//
//  Specify the HeaderId that represents the SignalHeader for the corresponding SubsetPins.
//
//-----------------------------------------------------------------------------
bool  EVP_ScanSupportData::
SetScanSubsetPinRecordSignalHeaderId(int index, EV_HeaderId headerId)
{
    bool status = false;
    if ((index >= 0) && (static_cast<int>(headerId) >= 0)) {
        status = true;
        ScanSubsetPinSignalHeaderIds[index] = static_cast<int>(headerId);
    }
    return status;
}


//-----------------------------------------------------------------------------
//
//  int EVP_ScanSupportData::GetNumScanSubsetSignalHeaders()
//
//  Description:
//
//  Get the number of ScanSubsetPinRecordSignalHeaders
//
//-----------------------------------------------------------------------------
int EVP_ScanSupportData::
GetNumScanSubsetSignalHeaders() const
{
    return (ScanSubsetPinSignalHeaderIds.LargestDefined() + 1);
}


//====================================================================================
// Recreate the Scan Signal header based on the strings stored in this object.
//====================================================================================
bool EVP_ScanSupportData::
ResyncScanSignalHeaders(int domain_index)
{

    bool resync_status = true;
    PatternLV* patlv = GetParent();
    if (patlv == NULL) return false;
    int status = 0;	
    std::string pattern_name = patlv->GetName();

    EVP_PinSupportData* pinSupDataPtr = patlv->GetPinSupportData();
    if (pinSupDataPtr == NULL) return false;
    
    int num_scan_headers = GetNumScanSubsetRecords();
    for (int scan_header_index = 0; scan_header_index < num_scan_headers; scan_header_index++) {

	if (ScanSubsetDirties[scan_header_index] == false)   // Do nothing to the Header definition. It exists and has not changed.
	    continue;

    
#if defined(STAND_ALONE)
	int   line_number = GetScanSubsetPinLineNumber(scan_header_index);
#else
	int   line_number = -1;
#endif
	
	const char* scan_subset_name = GetScanSubsetRecordName(scan_header_index);
	if (scan_subset_name == NULL)
	{
            tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, EV_NS(pattern_name.c_str()), line_number,
			       "Missing the name of Scan definition.");
	      return false;
	}
	
	EVO_SignalHeader* header = NULL;
	EV_HeaderId header_id = GetScanSubsetPinRecordSignalHeaderId(scan_header_index);
	if (header_id.Valid())  {
	    
	    // Destroy the old signal header so that it can be recreated later.
	    header = header_id.GetHeader();
	    header->Clear();   // Clear old version of header if necessary.
	}
	else   {
	    // Create the name of the SubsetPins Header
	    const char* header_ext = "__sh";
	    EVO_TIPattern* tipat  = patlv->GetParentObj();
	    if (tipat == NULL) return false;
	    const char* domain_name = tipat->GetDomainName(domain_index);
	    int domain_name_len = (domain_name != NULL) ? strlen(domain_name) : 0;

	    int header_name_len = strlen(pattern_name.c_str()) + strlen(scan_subset_name) + strlen(header_ext) + domain_name_len + 3;
	    char* header_name = new char[header_name_len + 1];
	    if (domain_name_len > 0)
		sprintf(header_name, "%s__%s_%s%s", domain_name, pattern_name.c_str(), scan_subset_name, header_ext);
	    else
		sprintf(header_name, "%s_%s%s", pattern_name.c_str(), scan_subset_name, header_ext);
	    
	    // create the Subset Pin SignalHeader object

	    header = NEW_BASESHARED_OBJECT EVO_SignalHeader(header_name, patlv);
	    header->SetUserName(scan_subset_name);
	    delete[] header_name;
	}
	
	// Get the number of pin records in the header definition
	int num_records = GetNumScanSubsetPinRecords(scan_header_index);
	for (int rec_index = 0; rec_index < num_records; rec_index++) {
	    
	    int scan_chain_length = GetScanSubsetPinRecordLength(scan_header_index, rec_index);
	    SignalHeaderScanFillMode fillmode = GetScanSubsetPinRecordFillMode(scan_header_index, rec_index);
	    const char* fillalias = GetScanSubsetPinRecordFillAlias(scan_header_index, rec_index);
	    
#if defined(STAND_ALONE)
	    EV_Pgid scan_pgid =   GetScanSubsetPinPgid(scan_header_index, rec_index);
#else
	    const char* rec_pin_list = GetScanSubsetPinRecordPins(scan_header_index, rec_index);
	    const EV_Pgid scan_pgid = EV_CURTP->ev_GetCachedPgid();
	    scan_pgid.Copy( PatternLVSupportUtil::ConvertPinListStringToPins(rec_pin_list));
	    if (scan_pgid.Valid() == false) {
		// error invalid pin list specified for scan signal header
		tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_4_STR", 0, EV_NS(pattern_name.c_str()), line_number,
				 "Invalid Pin List in Scan definition: '", EV_NS(scan_subset_name), "': Pins = ", EV_NS(rec_pin_list));
		return false;
	    }
	    
#endif // defined(STAND_ALONE)
	    
	    int num_pins = 0;
	    int* pins = scan_pgid.GetPinList(num_pins);
	    for (int pin_index = 0; pin_index < num_pins; pin_index++) {
		int ipin = pins[pin_index];
		int rec_status = header->AddScanData(ipin, scan_chain_length, fillalias, fillmode, FALSE);

		if (rec_status != 0)
		{

		    EV_Pgid scan_pgid(ipin);

		    if (status == -1)
		        tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_3_STR", 0, EV_NS(pattern_name.c_str()), line_number,
					 "Cannot add pin to existing Scan definition: ", EV_NS(scan_subset_name), "'.");
		    else 
		        tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_5_STR", 0, EV_NS(pattern_name.c_str()), line_number,
					 "Duplicate pin in Scan definition: '", EV_NS(scan_subset_name), "': Pin = '", EV_NS(scan_pgid.GetName()), "'.");
		}
		status |= rec_status;
	    }
	}

	status |= header->SignalDefinitionComplete(); // Always returns 0.
	if (status != 0)
	    return false;
	

	header_id = header->GetHeaderId();

#if !defined(STAND_ALONE)
	pinSupDataPtr->UpdateSeparators(header);
	EV_HeaderIdArray* ltogshids = (EV_HeaderIdArray*)patlv->GetLtoGSHIds();
	if (ltogshids != NULL) {
	    int headeridv = (int)header_id;
	    int localid = ltogshids->FindValue(headeridv);
	    if (localid == -1)
		(*ltogshids)[ltogshids->LargestDefined()+1] = header_id;
	}
	
#endif //!defined(STAND_ALONE)

	bool bstatus = SetScanSubsetPinRecordSignalHeaderId(scan_header_index, header_id);
	ScanSubsetDirties[scan_header_index] = false;
    }
	
    return resync_status;
}



//------------------------------------------------------------------------------
// Object dumper
//------------------------------------------------------------------------------
void EVP_ScanSupportData::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sDebugDump of EVP_ScanSupportData:\n", EV_NS(Indent(indent)));
    fprintf(file, "%sNumPins = %d\n", EV_NS(Indent(indent + 1)), NumPins);
    fprintf(file, "%sMaxPgid = %d\n", EV_NS(Indent(indent + 1)), MaxPgid);
    fprintf(file, "%sNumBackgroundVectors = %d\n", EV_NS(Indent(indent + 1)), NumBackgroundVectors);
    fprintf(file, "%sDefaultDefined = %d\n", EV_NS(Indent(indent + 1)), DefaultDefined);
    fprintf(file, "%sBackgroundVecData.LargestDefined() + 1 = %d\n", EV_NS(Indent(indent + 1)), BackgroundVecData.LargestDefined() + 1);
    fprintf(file, "%sVectorIds.LargestDefined() + 1 = %d\n", EV_NS(Indent(indent + 1)), VectorIds.LargestDefined() + 1);
    fprintf(file, "%sBackgroundStrIndex.LargestDefined() + 1 = %d\n", EV_NS(Indent(indent + 1)), BackgroundStrIndex.LargestDefined() + 1);

    int numBackgroundStrIndex = BackgroundStrIndex.LargestDefined() + 1;
    for (int ii = 0; ii < numBackgroundStrIndex; ii++) {
        fprintf(file, "%sBackgroundStrIndex[%d] = %d\n", EV_NS(Indent(indent + 2)), ii, (int)(BackgroundStrIndex[ii]));
    }

    fprintf(file, "%sNumBackgroundStrings = %d\n", EV_NS(Indent(indent + 1)), NumBackgroundStrings);
    for (int ii = 0; ii < NumBackgroundStrings; ii++) {
        fprintf(file, "%s[%d] BackgroundIds = \"%s\", BackgroundVecStr = \"%s\"\n", EV_NS(Indent(indent + 2)), ii, EV_NS(GetBackgroundId(ii)), EV_NS(GetBackgroundString(ii)));
    }

    int num_gwids = DomainGwidIds.LargestDefined() + 1;
    fprintf(file, "%sDomainGwidIds.LargestDefined() + 1 = %d\n", EV_NS(Indent(indent + 1)), num_gwids);
    for (int ii = 0; ii < num_gwids; ii++) {
        fprintf(file, "%s[%d] = %d\n", EV_NS(Indent(indent + 2)), ii, GetDomainGwidId(ii));
    }

    int num_patselects = DomainPSelIds.LargestDefined() + 1;
    fprintf(file, "%sDomainPSelIds.LargestDefined() + 1 = %d\n", EV_NS(Indent(indent + 1)), num_patselects);
    for (int ii = 0; ii < num_patselects; ii++) {
        fprintf(file, "%s[%d] = %d\n", EV_NS(Indent(indent + 2)), ii, GetDomainPSelId(ii));
    }

    int num_directions = DomainDirIds.LargestDefined() + 1;
    fprintf(file, "%sDomainDirIds.LargestDefined() + 1 = %d\n", EV_NS(Indent(indent + 1)), num_directions);
    for (int ii = 0; ii < num_directions; ii++) {
        fprintf(file, "%s[%d] = %d\n", EV_NS(Indent(indent + 2)), ii, GetDomainDirId(ii));
    }

    int num_scan_subset_recs = GetNumScanSubsetRecords();
    fprintf(file, "%sNumScanSubset = %d\n", EV_NS(Indent(indent + 1)), num_scan_subset_recs);
    for (int rec_index = 0; rec_index < num_scan_subset_recs; ++rec_index) {
        fprintf(file, "%s[%d] Name = %s\n", EV_NS(Indent(indent + 2)), rec_index, EV_NS(GetScanSubsetRecordName(rec_index)));
        int num_scan_subset_pins = GetNumScanSubsetPinRecords(rec_index);
        for (int index = 0; index < num_scan_subset_pins; ++index) {
            fprintf(file, "%s[%d] Pins: %s, Length: %d, Fill: %d, Alias: %s, SignalHeaderId: %d\n",
                    EV_NS(Indent(indent + 3)), index, EV_NS(GetScanSubsetPinRecordPins(rec_index, index)), GetScanSubsetPinRecordLength(rec_index, index),
                    (int)GetScanSubsetPinRecordFillMode(rec_index, index), EV_NS(GetScanSubsetPinRecordFillAlias(rec_index, index)), static_cast<int>(GetScanSubsetPinRecordSignalHeaderId(rec_index)));
        }
    }

    int num_lookup_pins = ScanIdToCellId.LargestDefined();
    for (int pin = 0; pin < num_lookup_pins; pin++) {
	int num_scanids = ScanIdToCellId[pin].LargestDefined()+1;
	if (num_scanids == 0)
	    fprintf (file, "%sScanIdToCellId[%d] = NULL \n", EV_NS(Indent(indent + 2)), pin);
	else {
	    fprintf (file, "%sScanIdToCellId[%d] = ", EV_NS(Indent(indent + 2)), pin);
	    for (int index = 0; index < num_scanids; index++) 
		fprintf (file, "%d = %d, ",  index, ScanIdToCellId[pin][index]);
	    fprintf(file, "\n");
	}
    }
    fprintf(file, "\n");
}


//=======================================================================================================
//=======================================================================================================
// Sub Object data  methods
//=======================================================================================================
//=======================================================================================================


//====================================================================================
//====================================================================================

EVP_ScanData::
EVP_ScanData():
  BaseSharedObject(),
  ScanHeaderIds(BASE_SHARED_SHMINFO, 1, 0), 
  NumScanPins(0),   
  NumScanVectors(BASE_SHARED_SHMINFO, 0)

{
}

EVP_ScanData::
~EVP_ScanData()
  
{
}


//====================================================================================
//====================================================================================
EVP_IncrementalEditSupport::
EVP_IncrementalEditSupport():
  BaseSharedObject(),
  LVFileTransactionCount(0),
  PinDirtyBits(BASE_SHARED_SHMINFO, 0,1,0),
  PeriodLTSADirtyBits(BASE_SHARED_SHMINFO, 0, 1, 0),
  WSDataSize(0),                   
  WSTransactionCount(0) 
{
}

EVP_IncrementalEditSupport::
~EVP_IncrementalEditSupport()
  
{
}

//====================================================================================
//====================================================================================
EVP_TriggerRefData::
EVP_TriggerRefData():
  BaseSharedObject(),
  TriggerRefIds(BASE_SHARED_SHMINFO, -1, 10, 50),
#if defined (STAND_ALONE)
  SyncRefUsages(BASE_SHARED_SHMINFO, -1, 1, 0, 1, 0)
#else
  SyncRefUsages(BASE_SHARED_SHMINFO, -1, 1, 0, 1, 0),
  TriggerRefSet()
#endif
  
{
}
EVP_TriggerRefData::
~EVP_TriggerRefData()
  
{
}


//====================================================================================

struct EVP_PinReferenceTypeNameArrayStruct {
    UTL_ReferenceType RefType;
    const char*       RefName;
} EVP_PinReferenceTypeNameArray[] = {    // Must be in sync with enum PinReferenceType (defined in UTLCommonPatTypes.h)
    { UTL_PAT_REF_DSPSend, "DSPSend" },
    { UTL_PAT_REF_RegSend, "RegSend" },
    { UTL_PAT_REF_Capture, "Capture" },
    { UTL_PAT_REF_Align, "Align" }
};

// -----------------------------------------------------------------------------
// Static method to return the number of the PinReference type names
// -----------------------------------------------------------------------------
int PatternLV::
GetNumPinReferenceTypeNames()
{
    return (sizeof(EVP_PinReferenceTypeNameArray) / sizeof (EVP_PinReferenceTypeNameArray[0]));
}

// -----------------------------------------------------------------------------
// Static method to return the index name of the PinReference
// -----------------------------------------------------------------------------
const char* PatternLV::
GetPinReferenceTypeNameByIndex(int index)
{
    if ((index >= 0) && (index < PatternLV::GetNumPinReferenceTypeNames())) {
        return (EVP_PinReferenceTypeNameArray[index].RefName);
    }
    return ("Invalid");
}

// -----------------------------------------------------------------------------
// Static method to return the name of the PinReference with the specified type
// -----------------------------------------------------------------------------
const char* PatternLV::
GetPinReferenceTypeNameByType(UTL_ReferenceType type) 
{
    for (int index = 0; index < PatternLV::GetNumPinReferenceTypeNames(); index++) {
        if (EVP_PinReferenceTypeNameArray[index].RefType == type) {
            return (EVP_PinReferenceTypeNameArray[index].RefName);
        }
    }
    return ("Invalid");
}
 
// -----------------------------------------------------------------------------
// Static method to return the type of the PinReference with the specified name
// -----------------------------------------------------------------------------
UTL_ReferenceType PatternLV::
GetPinReferenceTypeByName(const char* dtypename)
{
    if (dtypename != NULL) {
        for (int index = 0; index < PatternLV::GetNumPinReferenceTypeNames(); index++) {
            if (strcmp(dtypename, EVP_PinReferenceTypeNameArray[index].RefName) == 0) {
                return (EVP_PinReferenceTypeNameArray[index].RefType);
            }
        }
    }
    return (UTL_PAT_REF_Invalid);
}


//====================================================================================
//====================================================================================
EVP_DspSupportData::
EVP_DspSupportData():
  BaseSharedObject(),
  PinReferenceIds(BASE_SHARED_SHMINFO, -1, 1, 1),
  PinReferenceIdTypes(BASE_SHARED_SHMINFO, UTL_PAT_REF_DSPSend, 1, 1),
  PinReferencePinsString(BASE_SHARED_SHMINFO, 1, 0),
#if defined (STAND_ALONE)
  PinReferencePins(BASE_SHARED_SHMINFO, -1, 1, 1)
#else
  PinReferencePins(BASE_SHARED_SHMINFO, -1, 1, 1),
  PinReferenceConflicts(BASE_SHARED_SHMINFO, -1),
    DspConflictFlag(false),
  DspSendPins()
#endif
  
  
{
}
EVP_DspSupportData::
~EVP_DspSupportData()
  
{
}

void EVP_DspSupportData::
DebugDump(FILE *file, int indent) const
{
  fprintf (file, "Dump of EVP_DspSupportData\n");

  int num_defs = PinReferenceIds.LargestDefined() +1;
  for (int def_index = 0; def_index < num_defs; def_index++) {
    int pinrefidv = PinReferenceIds[def_index]; 
    PinReferenceId pinrefid(pinrefidv);
    const char* pinrefname = pinrefid.GetName();
    int pgidv = PinReferencePins[def_index];
    EV_Pgid pins(pgidv);
    const char* pinstr = pins.GetName();
    int pinreftype = PinReferenceIdTypes[def_index];
    const char* refTypeName = PatternLV::GetPinReferenceTypeNameByType((UTL_ReferenceType)pinreftype);
    const char* pinsString = PinReferencePinsString[def_index];

    fprintf (file, "%sPinReference = %s \n",  Indent(indent+1), EV_NS(pinrefname));
    fprintf (file, "%sPinReferenceIds[%d]  Id = %d (%s)\n",  Indent(indent+2), def_index, pinrefidv, EV_NS(pinrefname));
    fprintf (file, "%sPinReferenceIdTypes[%d]  Id = %d (%s)\n",  Indent(indent+2), def_index, pinreftype, EV_NS(refTypeName));
    fprintf (file, "%sPinReferencePins[%d]  Id = %d (%s), (%s)\n",  Indent(indent+2), def_index, pinreftype, EV_NS(pinstr), EV_NS(pinsString));
    fprintf (file, "\n");

  }
#if !defined(STAND_ALONE)
  fprintf (file, "%sDspSendPins = %d \n",  Indent(indent+1), (int)DspSendPins);
#endif // !defined(STAND_ALONE)
    
  fprintf (file, "\n");
}


#if !defined(STAND_ALONE)

void EVP_DspSupportData::
SetDspSendPins(EV_Pgid sendPins)
{
    if (sendPins.Valid ()) {
	// Input is valid Pin or PinGroup
	if (sendPins.IsPin()) { // Input is a Pin
	    if (DspSendPins.IsGroup())
		DspSendPins.Copy(sendPins);
	    else
		DspSendPins = sendPins;
        }
	else { // Input is a PinGroup
	    if (sendPins.NumPins() == 1) { // Input is a PinGroup, but has only single pin
		if (DspSendPins.IsGroup())
		    DspSendPins.Copy(sendPins);
		else
		    DspSendPins = sendPins.GetPin(0);
            }
	    else { // Input is a PinGroup and has more than one pin
		if (DspSendPins.Valid() == FALSE || DspSendPins.IsPin())
		    DspSendPins.Allocate();
		
		DspSendPins.Copy(sendPins);
            }
        }
    }
    else { // Input is invalid
	if (DspSendPins.Valid())  {
	    if (DspSendPins.IsGroup())
		ev_PG_Deallocate (DspSendPins);
	    DspSendPins.Zap ();
        }
    }
}



//====================================================================================
//====================================================================================
EVP_PatternLoadData::
EVP_PatternLoadData():
  BaseSharedObject(),
  Location(0),                               // initialize the pattern location
  LoaderStatus (EVP_PatternStale | EVP_InitialLoad),
  check_skip_loading(EVP_PatternStale),
  force_pattern_reload(EVP_Synced),
  PhysicalAddr(0) 
  
{
}

EVP_PatternLoadData::
~EVP_PatternLoadData()
{
}


#endif // !defined(STAND_ALONE)


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

EVP_PinAliasMapSupportData::
EVP_PinAliasMapSupportData(PatternLV* parent_ptr) :
    BaseSharedObject(),
    ParentPtr(parent_ptr),
    PinAliasMapNames(BASE_SHARED_SHMINFO, 1, 0),
    PinAliasMapPins(BASE_SHARED_SHMINFO, 1, 0),
#if defined(STAND_ALONE)
    PinAliasMapPgids(BASE_SHARED_SHMINFO, -1, 0),
#endif
    DefaultAliasMap(),
    PerPinAliasMapObj()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

EVP_PinAliasMapSupportData::
~EVP_PinAliasMapSupportData()
{
    // Intentionally left blank
    if (!DefaultAliasMap.IsNull()) {
        DefaultAliasMap.free();
    }
}

// ---------------------------------------------------------------------------

int EVP_PinAliasMapSupportData::
GetNumPinAliasMapRecords() const
{
    int largest = PinAliasMapNames.LargestDefined() + 1;
    if (largest < PinAliasMapPins.LargestDefined() + 1) {
        largest = PinAliasMapPins.LargestDefined() + 1;
    }
    return (largest);
}

// ---------------------------------------------------------------------------

const char* EVP_PinAliasMapSupportData::
GetPinAliasMapName(int index) const
{
    const char* alias_map_name = NULL;
    if ((index >= 0) && (index < GetNumPinAliasMapRecords())) {
        alias_map_name = PinAliasMapNames[index];
    }
    return (alias_map_name);
}

// ---------------------------------------------------------------------------

bool EVP_PinAliasMapSupportData::
SetPinAliasMapName(int index, const char* pin_alias_map_name)
{
    bool status = false;
    if (index >= 0) {
        status = true;
        PinAliasMapNames.Submit(index, pin_alias_map_name);
    }
    return (status);
}

// ---------------------------------------------------------------------------

const char* EVP_PinAliasMapSupportData::
GetPinAliasMapPins(int index) const
{
    const char* pin_list = NULL;
    if ((index >= 0) && (index < GetNumPinAliasMapRecords())) {
        pin_list = PinAliasMapPins[index];
    }
    return (pin_list);
}

// ---------------------------------------------------------------------------

bool EVP_PinAliasMapSupportData::
SetPinAliasMapPins(int index, const char* pin_list)
{
    bool status = false;
    if (index >= 0) {
        status = true;
        PinAliasMapPins.Submit(index, pin_list);
    }
    return (status);
}

#if defined(STAND_ALONE)
bool        EVP_PinAliasMapSupportData::
SetPinAliasMapPgids(int index, EV_Pgid pgid)
{
   bool status = false;
    if (index >=0) {
	status = true;
	PinAliasMapPgids[index] = (int)pgid; 
    }
    return status;
}


#else



// ---------------------------------------------------------------------------

bool EVP_PinAliasMapSupportData::
InsertPinAliasMapRec(int index)
{
    bool status = false;
    if (index >= 0) {
        status = true;
        PinAliasMapNames.Skootch(index);
        PinAliasMapPins.Skootch(index);
    }
    return (status);
}

// ---------------------------------------------------------------------------

bool EVP_PinAliasMapSupportData::
DeletePinAliasMapRec(int index)
{
    bool status = false;
    if ((index >= 0) && (index < GetNumPinAliasMapRecords())) {
        status = true;
        PinAliasMapNames.Squeeze(index);
        PinAliasMapPins.Squeeze(index);
    }
    return (status);
}

#endif // defined(STAND_ALONE)


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

const char* EVP_PinAliasMapSupportData::
GetDefaultAliasMapName() const
{
    return DefaultAliasMap.dref();
}


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
bool EVP_PinAliasMapSupportData::
SetDefaultAliasMapName(const char* alias_map_name)
{
    bool status = false;
    if (alias_map_name) {
	status = true;
	DefaultAliasMap.strcpy(alias_map_name, BASE_SHARED_SHMINFO);
    }
    return status;
}


PatternLV* EVP_PinAliasMapSupportData::
GetParent() const
{
    return (ParentPtr.dref());
}



void AddAncestorToObj(BaseStatusObj* obj, BaseStatusObj* new_anc)
{
    if (obj == NULL || new_anc == NULL) return;
#if !defined(STAND_ALONE)
    int num_ancestors = obj->NumAncestors();
    bool anc_found = false;
    for (int aindex = 0; aindex < num_ancestors && anc_found == false; aindex++) {
	BaseStatusObj* anc = obj->GetAncestor(aindex);
	if (anc == new_anc)
	    anc_found = true;
    }
    if (anc_found == false)
	obj->AddAncestor(new_anc);
#endif
}

// ---------------------------------------------------------------------------
// Create the PerPinAliasMap object from the contents of the DefaultAliasMap
// string, and PerPinAliasMap strings.
// ---------------------------------------------------------------------------

bool EVP_PinAliasMapSupportData::
ResyncPerPinAliasMaps()
{
	PatternLV* parentlv = GetParent();
	if (parentlv == NULL) return false;

	EVO_TIPattern* tipat = parentlv->GetParentObj();
	if (tipat == NULL) return false;

	EVP_PinSupportData* pinSupDataPtr = parentlv->GetPinSupportData();
	if (pinSupDataPtr == NULL) return false;

#if !defined(STAND_ALONE)
	const char* pin_list = pinSupDataPtr->GetDefaultPinList();
	// Create a pgid from this pin expression and add the alias map for those pins.
	EV_Pgid lvpins =  PatternLVSupportUtil::ConvertPinListStringToPins(pin_list);
#else
	EV_Pgid lvpins = pinSupDataPtr->GetDefaultPinListPgid();
#endif 

	PerPinAliasMapObj.DefinePins(lvpins);
	const char* default_alias_map = GetDefaultAliasMapName();
	UNO_AliasMap* aliasMap =   (UNO_AliasMap *)TR_FindSymbol(default_alias_map, EV_ALIAS_MAP);
	if (aliasMap == NULL) return false;
	int default_aliasmapid = aliasMap->GetId();

	// add the TIPattern object to the AliasMap ancestor list if it does not already exist.
	AddAncestorToObj(aliasMap, tipat);

	bool status = PerPinAliasMapObj.SetDefaultAliasMap(default_aliasmapid);
	if (status == false) return status;


	int num_per_pin_maps =  GetNumPinAliasMapRecords();
	int pin_name_num =0;
	for (int map_index = 0; map_index < num_per_pin_maps; map_index++) {
		const char* alias_map_name = GetPinAliasMapName(map_index);
		UNO_AliasMap* PinAliasMap =   (UNO_AliasMap *)TR_FindSymbol(alias_map_name, EV_ALIAS_MAP);
		if (PinAliasMap == NULL) return false;
		AddAncestorToObj(PinAliasMap, tipat);
		int pin_aliasmapid = PinAliasMap->GetId();
#if !defined(STAND_ALONE)
		const char* pin_group_name = GetPinAliasMapPins(map_index);
		// Create a pgid from this pin expression and add the alias map for those pins.
		EV_Pgid pins =  PatternLVSupportUtil::ConvertPinListStringToPins(pin_group_name);
#else
		EV_Pgid pins = EV_Pgid(PinAliasMapPgids[map_index]);
#endif

		int num_pins = 0;
		int* pin_list = pins.GetPinList(num_pins);
		for (int pin_index = 0; pin_index < num_pins; pin_index++) {
			status = PerPinAliasMapObj.SetPinAliasMap(pin_list[pin_index], pin_aliasmapid);
		}
	}

#if defined(STAND_ALONE)
        PerPinAliasMapObj.CreateCache();
        EVP_PatternGroup* pg_ptr= parentlv->GetPGPtr();
        status = pg_ptr->UpdateAliasMaps(parentlv);
#endif // defined(STAND_ALONE)

	return status;
}



// ---------------------------------------------------------------------------

void EVP_PinAliasMapSupportData::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sDebugDump of EVP_PinAliasMapSupportData:\n", EV_NS(Indent(indent)));
    int num_recs = GetNumPinAliasMapRecords();
    fprintf(file, "%sNumPinAliasMapRecords = %d\n", EV_NS(Indent(indent + 1)), num_recs);
    for (int index = 0; index < num_recs; index++) {
        fprintf(file, "%s[%d] Name=%s, Pins=%s\n", EV_NS(Indent(indent + 1)), index, EV_NS(GetPinAliasMapName(index)), EV_NS(GetPinAliasMapPins(index)));
    }
    fprintf(file, "%s\n", EV_NS(Indent(indent)));
}



//**************************************************************************************************
//
//  Class: EVP_PinSupportData
//
//**************************************************************************************************


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::EVP_PinSupportData
//
//  Description:
//
//  Class Constructor.
//
//-----------------------------------------------------------------------------

EVP_PinSupportData::
EVP_PinSupportData(PatternLV* parent_ptr) :
    BaseSharedObject(),
    ParentPtr(parent_ptr),
    FileName(),
    PinList(),
    PinListSignalHeaderId(-1),
    PinListDirty(static_cast<int>(false)),
    PinUsagePins(BASE_SHARED_SHMINFO, 1, 0),
    PinUsageDigitalTypes(BASE_SHARED_SHMINFO, 1, 0),
    SubsetPinNames(BASE_SHARED_SHMINFO, 1, 0),
    SubsetPinPins(BASE_SHARED_SHMINFO, 1, 0),
    SubsetPinSignalHeaderIds(BASE_SHARED_SHMINFO, -1, 1, 0),
    SubsetPinDirties(BASE_SHARED_SHMINFO, 0, 1, 0),
    BusNames(BASE_SHARED_SHMINFO, 1, 0),
    BusPins(BASE_SHARED_SHMINFO, 1, 0),
    BusRadixes(BASE_SHARED_SHMINFO, 0, 1, 0),             // Defaults to  0 to indicate invalid Radix
    BusDirties(BASE_SHARED_SHMINFO, 0, 1, 0),
    DataRatios(BASE_SHARED_SHMINFO, -1, 1, 0),           // Defaults to -1 to indicate invalid DataRatio
    DataRatioPins(BASE_SHARED_SHMINFO, 1, 0),
    PerPinDataRatios(BASE_SHARED_SHMINFO, 0, 1, 0),
    PerPinDigitalTypeUsages(BASE_SHARED_SHMINFO, 0, 1, 0),
#if !defined(STAND_ALONE)
    HeaderSeparators(BASE_SHARED_SHMINFO, -1, 1, 0)
#else
    HeaderSeparators(BASE_SHARED_SHMINFO, -1, 1, 0),
    PinListPgid(-1),
    PinListLineNumber(-1),
    PinUsagePgids(BASE_SHARED_SHMINFO, -1, 1, 0),
    SubsetPinPgids(BASE_SHARED_SHMINFO, -1, 1, 0),
    SubsetPinLineNumbers(BASE_SHARED_SHMINFO, -1, 1, 0),
    BusPgids(BASE_SHARED_SHMINFO, -1, 1, 0),
    BusLineNumbers (BASE_SHARED_SHMINFO, 0, 1, 0),
    DataRatioPgids(BASE_SHARED_SHMINFO, -1, 1, 0)
#endif // STAND_ALONE

{
    // Intentionally left blank
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::~EVP_PinSupportData
//
//  Description:
//
//  Class Destructor.
//
//-----------------------------------------------------------------------------

EVP_PinSupportData::
~EVP_PinSupportData()
{
    // Intentionally left blank
    if (!PinList.IsNull()) {
        PinList.free();
    }
    if (!FileName.IsNull()) {
        FileName.free();
    }
}

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetFileName
//
//  Description:
//
//  Returns the FileName used for display error messages during compile.
//
//-----------------------------------------------------------------------------

const char* EVP_PinSupportData::
GetFileName() const
{
    return (FileName.dref());
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetFileName
//
//  Description:
//
//  Sets the file name for the pattern, used for pattern compile errors.
//
//-----------------------------------------------------------------------------

void EVP_PinSupportData::
SetFileName(const char* name)
{
    if ((name == NULL) || (*name == '\0')) 
        FileName.free();
    else
	FileName.strcpy(name, BASE_SHARED_SHMINFO);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetDefaultPinList
//
//  Description:
//
//  Returns the source syntax string for the pins of the default PinList.
//
//-----------------------------------------------------------------------------

const char* EVP_PinSupportData::
GetDefaultPinList() const
{
    return (PinList.dref());
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetDefaultPinList
//
//  Description:
//
//  Sets the source syntax string for the pins of the default PinList.
//
//-----------------------------------------------------------------------------

void EVP_PinSupportData::
SetDefaultPinList(const char* pin_list)
{
    if ((pin_list == NULL) || (*pin_list == '\0')) {
        if (!PinList.IsNull()) {
            PinListDirty = static_cast<int>(true);
            PinList.free();
        }
    }
    else {
        PinListDirty = static_cast<int>(true);
        PinList.strcpy(pin_list, BASE_SHARED_SHMINFO);
    }
}


#ifdef STAND_ALONE


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetDefaultPinListPgid
//
//  Description:
//
//  Get the pgid of the pins that are being used in the Default PinList.
//
//-----------------------------------------------------------------------------

EV_Pgid EVP_PinSupportData::
GetDefaultPinListPgid() const
{
    return static_cast<EV_Pgid>(PinListPgid);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetDefaultPinListPgid
//
//  Description:
//
//  Set the pins that are being used in the Default PinList using a pgid.
//
//-----------------------------------------------------------------------------

void  EVP_PinSupportData::
SetDefaultPinListPgid(EV_Pgid pins)
{
    PinListDirty = static_cast<int>(true);
    PinListPgid = static_cast<int>(pins);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetDefaultPinListLineNumber
//  Description:
//
//  Get the Source code Line Number for a the corresponding DefaultPinLists definition.
//
//-----------------------------------------------------------------------------

int EVP_PinSupportData::
GetDefaultPinListLineNumber() const
{
    return PinListLineNumber;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetDefaultPinListLineNumber
//
//  Description:
//
//  Specify the source code line number for the corresponding DefaultPinLists definition.
//
//-----------------------------------------------------------------------------
void EVP_PinSupportData::
SetDefaultPinListLineNumber(int lineNumber)
{
    PinListDirty = static_cast<int>(true);
    PinListLineNumber = lineNumber;
}


#endif // STAND_ALONE


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetDefaultPinListDirty
//
//  Description:
//
//  Returns whether the default PinList definition is dirty or not.
//
//-----------------------------------------------------------------------------
bool EVP_PinSupportData::
GetDefaultPinListDirty() const
{
    return static_cast<bool>(PinListDirty);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetDefaultPinListDirty
//
//  Description:
//
//  Specify whether the default PinList definition is dirty or not.
//
//-----------------------------------------------------------------------------
void EVP_PinSupportData::
SetDefaultPinListDirty(bool isDirty)
{
    PinListDirty = static_cast<int>(isDirty);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetDefaultPinListSignalHeaderId
//  Description:
//
//  Get the HeaderId that represents the SignalHeader for the default PinList.
//
//-----------------------------------------------------------------------------
EV_HeaderId EVP_PinSupportData::
GetDefaultPinListSignalHeaderId() const
{
    EV_HeaderId header_id = static_cast<EV_HeaderId>(PinListSignalHeaderId);
    return header_id;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetDefaultPinListSignalHeaderPgid
//
//  Description:
//
//  Specify the HeaderId that represents the SignalHeader for the default PinList.
//
//-----------------------------------------------------------------------------
void  EVP_PinSupportData::
SetDefaultPinListSignalHeaderId(EV_HeaderId headerId)
{
    PinListSignalHeaderId = static_cast<int>(headerId);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetNumPinUsages
//
//  Description:
//
//  Get the number of PinUsage definitions that have been stored.
//
//-----------------------------------------------------------------------------

int EVP_PinSupportData::
GetNumPinUsages() const
{
    int largest = PinUsagePins.LargestDefined() + 1;
    if (largest < PinUsageDigitalTypes.LargestDefined() + 1) {
        largest = PinUsageDigitalTypes.LargestDefined() + 1;
    }
    return (largest);
}

int EVP_PinSupportData::
GetPinUsageDigitalTypeId(int index) const
{
    return (EVP_DigitalId::GetId(GetPinUsageDigitalType(index)));
}

const char* EVP_PinSupportData::
GetPinUsageDigitalType(int index) const
{
    const char* digital_type_name = NULL;
    if ((index >= 0) && (index < GetNumPinUsages())) {
        digital_type_name = PinUsageDigitalTypes[index];
    }
    return (digital_type_name);
}

bool EVP_PinSupportData::
SetPinUsageDigitalType(int index, const char* digital_type)
{
    bool status = false;
    if (index >= 0) {
        status = true;
        PinUsageDigitalTypes.Submit(index, digital_type);
    }
    return (status);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetPinUsagePins
//
//  Description:
//
//  Get the source syntax string for the pins of the PinUsage at the specified index.
//
//-----------------------------------------------------------------------------

const char* EVP_PinSupportData::
GetPinUsagePins(int index) const
{
    const char* pin_list = NULL;
    if ((index >= 0) && (index < GetNumPinUsages())) {
        pin_list = PinUsagePins[index];
    }
    return (pin_list);
}

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetPinUsagePins
//
//  Description:
//
//  Set the source syntax string for the pins of the PinUsage at the specified index.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
SetPinUsagePins(int index, const char* pin_list)
{
    bool status = false;
    if (index >= 0) {
        status = true;
        PinUsagePins.Submit(index, pin_list);
    }
    return (status);
}



#ifdef STAND_ALONE


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetPinUsagePgid
//
//  Description:
//
//  Specify the pgid that represents the pins of a the corresponding PinUsage.
//
//-----------------------------------------------------------------------------
bool  EVP_PinSupportData::
SetPinUsagePgid(int index, EV_Pgid pins)
{
    bool status = false;
    if (index >=0) {
        status = true;
        PinUsagePgids[index] = (int)pins;
    }
    return status;
}


#else

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::DeletePinUsage
//
//  Description:
//
//  Remove the PinUsage definition at the specified index. All PinUsage definitions
//  after this index are moved up one index position.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
DeletePinUsage(int index)
{
    bool status = false;
    if ((index >= 0) && (index < GetNumPinUsages())) {
        status = true;
        PinUsagePins.Squeeze(index);
        PinUsageDigitalTypes.Squeeze(index);
    }
    return (status);
}

#endif // STAND_ALONE

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetNumSubsetPins
//
//  Description:
//
//  Get the number of SubsetPins definition being stored.
//
//-----------------------------------------------------------------------------

int EVP_PinSupportData::
GetNumSubsetPins() const
{
    int largest = SubsetPinNames.LargestDefined() + 1;
    if (largest < SubsetPinPins.LargestDefined() + 1) {
        largest = SubsetPinPins.LargestDefined() + 1;
    }
    return (largest);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetSubsetPinName
//
//  Description:
//
//  Get the name of the SubsetPins definition.
//
//-----------------------------------------------------------------------------

const char* EVP_PinSupportData::
GetSubsetPinName(int index) const
{
    const char* pin_name = NULL;
    if ((index >= 0) && (index < GetNumSubsetPins())) {
        pin_name = SubsetPinNames[index];
    }
    return (pin_name);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetSubsetPinName
//
//  Description:
//
//  Set the name of the SubsetPins definition.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
SetSubsetPinName(int index, const char* name)
{
    bool status = false;
    if ((index >= 0) && (name != NULL) && (*name != '\0')) {
        status = true;
        SubsetPinDirties[index] = static_cast<int>(true);
        SubsetPinNames.Submit(index, name);
    }
    return (status);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetSubsetPinPins
//
//  Description:
//
//  Get the source syntax string for the SubsetPins that corresponds to the index.
//
//-----------------------------------------------------------------------------

const char* EVP_PinSupportData::
GetSubsetPinPins(int index) const
{
    const char* pins = NULL;
    if ((index >= 0) && (index < GetNumSubsetPins())) {
        pins = SubsetPinPins[index];
    }
    return (pins);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetSubsetPinPins
//
//  Description:
//
//  Set the source syntax string for the SubsetPins that corresponds to the index.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
SetSubsetPinPins(int index, const char* pin_list)
{
    bool status = false;
    if ((index >= 0) && (pin_list != NULL) && (*pin_list != '\0')) {
        status = true;
        SubsetPinDirties[index] = static_cast<int>(true);
        SubsetPinPins.Submit(index, pin_list);
    }
    return (status);
}

#ifdef STAND_ALONE


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetSubsetPinPgid
//  Description:
//
//  Get the pgid that represents the pins of a the corresponding SubsetPins.
//
//-----------------------------------------------------------------------------
EV_Pgid EVP_PinSupportData::
GetSubsetPinPgid(int index) const
{
    EV_Pgid pins = EV_Pgid::NIL;

    if ((index >=0) && (index <= SubsetPinPgids.LargestDefined())) {
        pins = static_cast<EV_Pgid>(SubsetPinPgids[index]);
    }

    return pins;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetSubsetPinPgid
//
//  Description:
//
//  Specify the pgid that represents the pins of a the corresponding SubsetPins.
//
//-----------------------------------------------------------------------------
bool  EVP_PinSupportData::
SetSubsetPinPgid(int index, EV_Pgid pins)
{
    bool status = false;
    if (index >=0) {
        status = true;
        SubsetPinDirties[index] = static_cast<int>(true);
        SubsetPinPgids[index] = (int)pins;
    }
    return status;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetSubsetPinLineNumber
//  Description:
//
//  Get the Source code Line Number for a the corresponding SubsetPins definition.
//
//-----------------------------------------------------------------------------
int EVP_PinSupportData::
GetSubsetPinLineNumber(int index) const
{
    int lineNumber = -1;

    if ((index >=0) && (index <= SubsetPinLineNumbers.LargestDefined())) {
        lineNumber = SubsetPinLineNumbers[index];
    }

    return lineNumber;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetSubsetPinLineNumber
//
//  Description:
//
//  Specify the source code line number for the corresponding SubsetPins definition.
//
//-----------------------------------------------------------------------------
bool EVP_PinSupportData::
SetSubsetPinLineNumber(int index, int lineNumber)
{
    bool status = false;
    if (index >=0) {
        status = true;
        SubsetPinDirties[index] = static_cast<int>(true);
        SubsetPinLineNumbers[index] = lineNumber;
    }
    return status;
}


#endif // STAND_ALONE


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetSubsetPinDirty
//
//  Description:
//
//  Returns whether the SubsetPins definition at the given index is dirty or not.
//
//-----------------------------------------------------------------------------
bool EVP_PinSupportData::
GetSubsetPinDirty(int index) const
{
    bool isDirty = false;

    if ((index >= 0) && (index <= SubsetPinDirties.LargestDefined())) {
        isDirty = static_cast<bool>(SubsetPinDirties[index]);
    }

    return isDirty;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetSubsetPinDirty
//
//  Description:
//
//  Specify whether the SubsetPins definition at the given index is dirty or not.
//
//-----------------------------------------------------------------------------
bool EVP_PinSupportData::
SetSubsetPinDirty(int index, bool isDirty)
{
    bool status = false;

    if (index >=0) {
        status = true;
        SubsetPinDirties[index] = static_cast<int>(isDirty);
    }

    return status;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetSubsetPinSignalHeaderId
//  Description:
//
//  Get the HeaderId that represents the SignalHeader for the corresponding SubsetPins.
//
//-----------------------------------------------------------------------------
EV_HeaderId EVP_PinSupportData::
GetSubsetPinSignalHeaderId(int index) const
{
    EV_HeaderId header_id = static_cast<EV_HeaderId>(-1);

    if ((index >=0) && (index <= SubsetPinSignalHeaderIds.LargestDefined())) {
        header_id = static_cast<EV_HeaderId>(SubsetPinSignalHeaderIds[index]);
    }

    return header_id;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetSubsetPinSignalHeaderId
//
//  Description:
//
//  Specify the HeaderId that represents the SignalHeader for the corresponding SubsetPins.
//
//-----------------------------------------------------------------------------
bool  EVP_PinSupportData::
SetSubsetPinSignalHeaderId(int index, EV_HeaderId headerId)
{
    bool status = false;
    if ((index >= 0) && (static_cast<int>(headerId) >= 0)) {
        status = true;
        SubsetPinSignalHeaderIds[index] = static_cast<int>(headerId);
    }
    return status;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetNumSubsetPinSignalHeaders
//
//  Description:
//
//  Get the number of SubsetPinsSignalHeaders
//
//-----------------------------------------------------------------------------
int EVP_PinSupportData::
GetNumSubsetPinSignalHeaders() const
{
    return SubsetPinSignalHeaderIds.LargestDefined()+1;
}

#if !defined(STAND_ALONE)

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::InsertSubsetPin
//
//  Description:
//
//  Insert room for a SubsetPins definition at the specified index. All SubsetPins
//  definitions at or after this index are moved back one index position.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
InsertSubsetPin(int index)
{
    bool status = false;
    if (index >= 0) {
        status = true;
        SubsetPinNames.Skootch(index);
        SubsetPinPins.Skootch(index);
        SubsetPinSignalHeaderIds.Skootch(index);
        SubsetPinDirties.Skootch(index);
        SubsetPinDirties[index] = static_cast<int>(true);

    }
    return (status);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::DeleteSubsetPin
//
//  Description:
//
//  Remove the SubsetPins definition at the specified index. The SubsetPins
//  definitions after this index are moved up one index position.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
DeleteSubsetPin(int index)
{
    bool status = false;
    if ((index >= 0) && (index < GetNumSubsetPins())) {
        status = true;
        EV_HeaderId header_id = GetSubsetPinSignalHeaderId(index);

        if (header_id.Valid())
            EV_HeaderId::Deallocate(header_id);

        SubsetPinNames.Squeeze(index);
        SubsetPinPins.Squeeze(index);
        SubsetPinSignalHeaderIds.Squeeze(index);
        SubsetPinDirties.Squeeze(index);

    }
    return (status);
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------

struct EVP_BusRadixNameStruct {
    const char* RadixName;
    int         RadixValue;
} EVP_BusRadixNameArray[] = {
    { "Ascii",   1 },
    { "Binary",  2 },
    { "Hex",    16 }
};
static int NumBusRadixNames = sizeof(EVP_BusRadixNameArray) / sizeof(EVP_BusRadixNameStruct);

// -----------------------------------------------------------------------------
// Static method to return the number of the Radix names
// -----------------------------------------------------------------------------
int PatternLV::
GetNumRadixNames()
{
    return (NumBusRadixNames);
}

// -----------------------------------------------------------------------------
// Static method to return the radix name given the index
// -----------------------------------------------------------------------------
const char* PatternLV::
GetRadixNameByIndex(int index)
{
    if ((index >= 0) && (index < NumBusRadixNames)) {
	return (EVP_BusRadixNameArray[index].RadixName);
    }
    return ("Invalid");
}

// -----------------------------------------------------------------------------
// Static method to return the radix name for given radix value
// -----------------------------------------------------------------------------
const char* PatternLV::
GetRadixNameByValue(int radix_value)
{
    for (int index = 0; index < NumBusRadixNames; ++index) {
	if (EVP_BusRadixNameArray[index].RadixValue == radix_value) {
	    return (EVP_BusRadixNameArray[index].RadixName);
	}
    }
    return ("Invalid");
}

// -----------------------------------------------------------------------------
// Static method to return the radix value for the specified radix name
// -----------------------------------------------------------------------------
int PatternLV::
GetRadixValueByName(const char* radix_name)
{
    if ((radix_name != NULL) && (radix_name[0] != '\0')) {
	for (int index = 0; index < NumBusRadixNames; ++index) {
            if (strcmp(radix_name, EVP_BusRadixNameArray[index].RadixName) == 0) {
                return (EVP_BusRadixNameArray[index].RadixValue);
            }
	}
    }
    return (0);
}

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetNumBuses
//
//  Description:
//
//  Get the number of Bus definitions that have been stored.
//
//-----------------------------------------------------------------------------

int EVP_PinSupportData::
GetNumBuses() const
{
    int largest = BusNames.LargestDefined() + 1;
    if (largest < BusPins.LargestDefined() + 1) {
        largest = BusPins.LargestDefined() + 1;
    }

    if (largest < BusRadixes.LargestDefined() + 1) {
        largest = BusRadixes.LargestDefined() + 1;
    }
    return (largest);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetBusName
//
//  Description:
//
//  Get the name of Bus definition at the given index.
//
//-----------------------------------------------------------------------------

const char* EVP_PinSupportData::
GetBusName(int index) const
{
    const char* bus_name = NULL;
    if ((index >= 0) && (index < GetNumBuses())) {
        bus_name = BusNames[index];
    }
    return (bus_name);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetBusName
//
//  Description:
//
//  Set the name of Bus definition at the given index.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
SetBusName(int index, const char* bus_name)
{
    bool status = false;
    if ((index >= 0) && (bus_name != NULL) && (*bus_name != '\0')) {
        status = true;
        BusDirties[index] = static_cast<int>(true);
        BusNames.Submit(index, bus_name);
    }
    return (status);
}


//
// This version is for the PatternTool API, it will not allow bus
// changes if the pattern contains any vector data.
bool EVP_PinSupportData::
SetBusNameIncremental(int index, const char* bus_name)
{
    bool status = false;
    PatternLV* patLV = GetParent();
    if (patLV == NULL) return false;
    if (patLV->GetPatternSize() == 0)
    {
        SetBusName (index, bus_name);
    }
    else
    {
#if !defined(STAND_ALONE)
        ostringstream errMsg;
        errMsg << "The bus " << EV_NS(GetBusName(index)) << " cannot be modified in pattern " 
               << EV_NS(patLV->GetName()) << " because it is used by vectors within the pattern";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
#endif
    }
    return (status);
}
//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetBusPins
//
//  Description:
//
//  Get the source syntax string for the Bus Definition at the specified index.
//
//-----------------------------------------------------------------------------

const char* EVP_PinSupportData::
GetBusPins(int index) const
{
    const char* bus_pins = NULL;
    if ((index >= 0) && (index < GetNumBuses())) {
        bus_pins = BusPins[index];
    }
    return (bus_pins);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetBusPins
//
//  Description:
//
//  Set the source syntax string for the Bus Definition at the specified index.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
SetBusPins(int index, const char* bus_pin_list)
{
    bool status = false;
    if ((index >= 0) && (bus_pin_list != NULL) && (*bus_pin_list != '\0')) {
        status = true;
        BusDirties[index] = static_cast<int>(true);
        BusPins.Submit(index, bus_pin_list);
    }
    return (status);
}

//
// This version is for the PatternTool API, it will not allow bus
// changes if the pattern contains any vector data.
bool EVP_PinSupportData::
SetBusPinsIncremental(int index, const char* bus_pin_list)
{
    bool status = false;
    PatternLV* patLV = GetParent();
    if (patLV == NULL) return false;
    if (patLV->GetPatternSize() == 0)
    {
        SetBusPins (index, bus_pin_list);
    }
    else
    {
#if !defined(STAND_ALONE)
        ostringstream errMsg;
        errMsg << "The bus " << EV_NS(GetBusName(index)) << " cannot be modified in pattern " 
               << EV_NS(patLV->GetName()) << " because it is used by vectors within the pattern";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
#endif
    }    return (status);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetBusRadix
//
//  Description:
//
//  Get the radix for the Bus Definition at the specified index.
//
//-----------------------------------------------------------------------------

int EVP_PinSupportData::
GetBusRadix(int index) const
{
    if ((index >= 0) && (index < GetNumBuses())) {
        return (BusRadixes[index]);
    }
    return (0);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetBusRadix
//
//  Description:
//
//  Set the radix for the Bus Definition at the specified index.
//
//  Assumption: Compiler and Incremental Pattern Editor will only use the following
//  BuxRadix values, so there is no need to check for these values here:
//  - 16: Hex
//  - 2:  Binary
//  - 1:  Alias
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
SetBusRadix(int index, int radix)
{
    bool status = false;
    if (index >= 0) {
        status = true;
        BusDirties[index] = static_cast<int>(true);
        BusRadixes[index] = radix;
    }
    return (status);
}

//
// This version is for the PatternTool API, it will not allow bus
// changes if the pattern contains any vector data.
bool EVP_PinSupportData::
SetBusRadixIncremental(int index, int radix)
{
    bool status = false;
    PatternLV* patLV = GetParent();
    if (patLV == NULL) return false;
    if (patLV->GetPatternSize() == 0)
    {
        SetBusRadix (index, radix);
    }
    else
    {
#if !defined(STAND_ALONE)
        ostringstream errMsg;
        errMsg << "The bus " << EV_NS(GetBusName(index)) << " cannot be modified in pattern " 
               << EV_NS(patLV->GetName()) << " because it is used by vectors within the pattern";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
#endif
    }
    return (status);
}

#ifdef STAND_ALONE


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetBusPgid
//
//  Description:
//
//  Get the pgid that represents the pins of a the corresponding Bus.
//
//-----------------------------------------------------------------------------

EV_Pgid EVP_PinSupportData::
GetBusPgid(int index) const
{
    EV_Pgid pins = EV_Pgid::NIL;

    if ((index >=0) && (index <= BusPgids.LargestDefined())) {
        pins = static_cast<EV_Pgid>(BusPgids[index]);
    }

    return pins;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetBusPgid
//
//  Description:
//
//  Specify the pgid that represents the pins of a the corresponding Bus.
//
//-----------------------------------------------------------------------------

bool  EVP_PinSupportData::
SetBusPgid(int index, EV_Pgid pins)
{
    bool status = false;

    if (index >=0) {
        status = true;
        BusDirties[index] = static_cast<int>(true);
        BusPgids[index] = (int)pins;
    }

    return status;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetBusLineNumber
//  Description:
//
//  Get the Source code Line Number for a the corresponding Bus definition.
//
//-----------------------------------------------------------------------------
int EVP_PinSupportData::
GetBusLineNumber(int index) const
{
    int lineNumber = -1;

    if ((index >=0) && (index <= BusLineNumbers.LargestDefined())) {
        lineNumber = BusLineNumbers[index];
    }

    return lineNumber;
}


#endif // STAND_ALONE


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetBusDirty
//
//  Description:
//
//  Returns whether the Bus definition at the given index is dirty or not.
//
//-----------------------------------------------------------------------------
bool EVP_PinSupportData::
GetBusDirty(int index) const
{
    bool isDirty = false;

    if ((index >= 0) && (index <= BusDirties.LargestDefined())) {
        isDirty = static_cast<bool>(BusDirties[index]);
    }

    return isDirty;
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetBusPinDirty
//
//  Description:
//
//  Specify whether the Bus definition at the given index is dirty or not.
//
//-----------------------------------------------------------------------------
bool EVP_PinSupportData::
SetBusDirty(int index, bool isDirty)
{
    bool status = false;

    if (index >=0) {
        status = true;
        BusDirties[index] = static_cast<int>(isDirty);
    }

    return status;
}


#if !defined(STAND_ALONE)

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::InsertBus
//
//  Description:
//
//  Make space at the specified index for a Bus definition. All bus definitions
//  at or after this index are moved back one index position.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
InsertBus(int index)
{
    bool status = false;
    if (index >= 0) {
        status = true;
        BusNames.Skootch(index);
        BusPins.Skootch(index);
        BusRadixes.Skootch(index);
        BusDirties.Skootch(index);
        BusDirties[index] = static_cast<int>(true);
    }
    return (status);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::DeleteBus
//
//  Description:
//
//  Remove the Bus definition at the specified index. The Bus definitions after
//  this index are moved up one index position.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
DeleteBus(int index)
{
    bool status = false;
    if ((index >= 0) && (index < GetNumBuses())) {
        status = true;
        BusNames.Squeeze(index);
        BusPins.Squeeze(index);
        BusRadixes.Squeeze(index);
        BusDirties.Squeeze(index);
        SetDefaultPinListDirty(true); // Mark PinList Dirty since everything needs to be re-evaluated on resync.
    }
    return (status);
}

#endif // !defined(STAND_ALONE)


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetNumDataRatios
//
//  Description:
//
//  Get the number of DataRatios that have been stored in the object.
//
//-----------------------------------------------------------------------------

int EVP_PinSupportData::
GetNumDataRatios() const
{
    int largest = DataRatios.LargestDefined() + 1;
    if (largest < DataRatioPins.LargestDefined() + 1) {
        largest = DataRatioPins.LargestDefined() + 1;
    }
    return (largest);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetDataRatioValue
//
//  Description:
//
//  Get the value of the specified data ratio.
//
//-----------------------------------------------------------------------------

int EVP_PinSupportData::
GetDataRatioValue(int index) const
{
    int ratio = 1;
    if ((index >= 0) && (index < GetNumDataRatios())) {
        ratio = DataRatios[index];
    }
    return (ratio);
}

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetDataRatioValue
//
//  Description:
//
//  Set the value of the specified data ratio.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
SetDataRatioValue(int index, int data_ratio)
{
    bool status = false;
    if (index >= 0) {
        status = true;
        DataRatios[index] = data_ratio;
    }
    return (status);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::GetDataRatioPins
//
//  Description:
//
//  Get the source syntax string for the DataRatio Definition at the specified index.
//
//-----------------------------------------------------------------------------

const char* EVP_PinSupportData::
GetDataRatioPins(int index) const
{
    const char* ratio_pins = NULL;
    if ((index >= 0) && (index < GetNumDataRatios())) {
        ratio_pins = DataRatioPins[index];
    }
    return (ratio_pins);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetDataRatioPins
//
//  Description:
//
//  Set the source syntax string for the DataRatio Definition at the specified index.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
SetDataRatioPins(int index, const char* pin_list)
{
    bool status = false;
    if (index >= 0) {
        status = true;
        DataRatioPins.Submit(index, pin_list);
    }
    return (status);
}

#if defined(STAND_ALONE)

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::SetDataRatioPgid
//
//  Description:
//
//  Specify the pgid that represents the pins of a the corresponding DataRatio.
//
//-----------------------------------------------------------------------------

bool  EVP_PinSupportData::
SetDataRatioPgid(int index, EV_Pgid pins)
{
    bool status = false;
    if (index >=0) {
	status = true;
	DataRatioPgids[index] = static_cast<int>(pins);
    }
    return status;
}

#else


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::InsertDataRatio
//
//  Description:
//
//  Make space at the specified index for a DataRation definition. All DataRatios
//  at or after this index are moved back one index prosition.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
InsertDataRatio(int index)
{
    bool status = false;
    if (index >= 0) {
        status = true;
        DataRatios.Skootch(index);
        DataRatioPins.Skootch(index);
    }
    return (status);
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::DeleteDataRatio
//
//  Description:
//
//  Remove the DataRation definition at the specified index. All DataRatios after
//  this index are moved up one index prosition.
//
//-----------------------------------------------------------------------------

bool EVP_PinSupportData::
DeleteDataRatio(int index)
{
    bool status = false;
    if ((index >= 0) && (index < GetNumDataRatios())) {
        status = true;
        DataRatios.Squeeze(index);
        DataRatioPins.Squeeze(index);
    }
    return (status);
}

#endif // STAND_ALONE


int EVP_PinSupportData::
GetPinDataRatio(int pgid) const
{
    int max_pgid = PerPinDataRatios.LargestDefined()+1;
    int pin_data_ratio = 1;
    if ((pgid >= 0) && (pgid < max_pgid)) {
        pin_data_ratio = PerPinDataRatios[pgid];
    }
    return (pin_data_ratio);
}

int*   EVP_PinSupportData::
GetPerPinDataRatios(int& max_pgid) const

{
    max_pgid = PerPinDataRatios.LargestDefined()+1;
    return PerPinDataRatios.GetArray();
}


int* EVP_PinSupportData::
GetPerPinDigitalTypeUsage(int& max_pgid) const
{
    max_pgid = PerPinDigitalTypeUsages.LargestDefined()+1;
    return PerPinDigitalTypeUsages.GetArray();
}


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::ResyncPinListData
//
//  Description:
//
//  Resync the PinList, SubsetPins, and Bus definitions to be consistent. Validates
//  PinList, SubsetPins, and Bus definitions that have been marked dirty. Creates
//  or modifies the default SignalHeader and SubsetPins SignalHeaders based on the
//  the interactions between dirty PinList, SubsetPins, and Bus defintions.
//
//-----------------------------------------------------------------------------
bool EVP_PinSupportData::
ResyncPinListData(int domain_index)
{
    bool isDefaultDirty = GetDefaultPinListDirty();

    for (int bus_idx = 0; bus_idx < GetNumBuses(); bus_idx++)
    {
        if (GetBusDirty(bus_idx))
        {
            isDefaultDirty = true;
            break;
        }
    }

    bool isSubsetDirty = isDefaultDirty;

    for (int subset_pin_idx = 0;  subset_pin_idx < GetNumSubsetPins(); subset_pin_idx++)
    {
        if (GetSubsetPinDirty(subset_pin_idx))
            isSubsetDirty = true;
    }

    if (!isSubsetDirty)
        return true;      // Nothing to do

    if (!ValidatePinListAndBuses())
        return false;       // Stop if not valid.

    PatternLV* patLV = GetParent();
    if (patLV == NULL) return false;

    bool return_status = true;
    EV_HeaderId headerId = ResyncDefaultSignalHeader(isDefaultDirty, domain_index);
    patLV->SetDefaultHeaderId(headerId);

    if (!headerId.Valid())
        return_status &= false;
    else {
        // Set Default Pin List not dirty
        SetDefaultPinListDirty(false);
    }

    for (int subset_pin_idx = 0;  subset_pin_idx < GetNumSubsetPins(); subset_pin_idx++)
    {
        headerId = ResyncSubsetPinSignalHeader(subset_pin_idx, isSubsetDirty, domain_index);
        if (!headerId.Valid())
            return_status &= false;
        else {
            // Set SubsetPins not dirty
            SetSubsetPinDirty(subset_pin_idx, false);
            const char* subset_pin_name = GetSubsetPinName(subset_pin_idx);
            if (strcmp(subset_pin_name, DefSubsetPinsName)== 0)
                patLV->SetDefaultSubsetPinsHeaderId(headerId);
        }
    }

    // Set all busses not dirty
    for (int bus_idx = 0; bus_idx < GetNumBuses(); bus_idx++)
    {
        // Set all busses not dirty
        SetBusDirty(bus_idx, false);
    }

    if (patLV->IsScanPattern()) {
        EVP_ScanSupportData* scanSupDataPtr = patLV->AllocateScanSupportData();
        if (scanSupDataPtr == NULL) return false;
        return_status &= scanSupDataPtr->ResyncScanSignalHeaders(domain_index);
    }

    return (return_status);
}

#ifdef STAND_ALONE

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::ValidateBus (STAND_ALONE only)
//
//  Description:
//
//  Validate that the Bus follows the following rules:
//
//  1. Buses do not overlap with each other.
//  2. Buses are subsets of and in compatible order with the default PinList.
//  3. Buses are subsets of and in compatible order with any SubsetPins they
//     have an intersection with.
//
//-----------------------------------------------------------------------------
bool EVP_PinSupportData::ValidateBus(int bus_idx) const
{
    bool status = true;
    int line_number = GetBusLineNumber(bus_idx);
    const char* pin_list = GetDefaultPinList();
    int num_subset_pins = GetNumSubsetPins();
    const EV_Pgid pin_list_pgid = GetDefaultPinListPgid();
    int num_buses = GetNumBuses();
    const char* name = GetFileName();

    // Check for buses with intersecting pins

    const char* bus_name = GetBusName(bus_idx);
    const char* bus_pin_list = GetBusPins(bus_idx);
    const EV_Pgid bus_pgid = GetBusPgid(bus_idx);


    // Check for bus definition being incompatible with default PinList

    if (pin_list_pgid.HasIntersection(bus_pgid) && (pin_list_pgid.CompatibleOrder(bus_pgid) == false))
    {
        tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_5_STR", 0, EV_NS(name), line_number,
                        "Invalid Bus: '", EV_NS(bus_pin_list), "' is not a subset of and in compatible order with PinList: '", EV_NS(pin_list), "'.");
        status = false;
    }

    // Check for bus definition being incompatible with SubsetPins
    PatternLV* patlv = GetParent();
    if (patlv == NULL) return false;

    for (int subset_pin_idx = 0; subset_pin_idx < num_subset_pins; subset_pin_idx++)
    {
        const char* subset_pin_list = GetSubsetPinPins(subset_pin_idx);
        const EV_Pgid subset_pin_list_pgid = GetSubsetPinPgid(subset_pin_idx);

        if (subset_pin_list_pgid.HasIntersection(bus_pgid) && (subset_pin_list_pgid.CompatibleOrder(bus_pgid) == false))
        {
	    if (patlv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT) 
            tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_5_STR", 0, EV_NS(name), line_number,
                            "Invalid Bus: '", EV_NS(bus_pin_list), "' is not a subset of and in compatible order with USeqPins: '", EV_NS(subset_pin_list), "'.");
	    else
            tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_5_STR", 0, EV_NS(name), line_number,
                            "Invalid Bus: '", EV_NS(bus_pin_list), "' is not a subset of and in compatible order with SubsetPins: '", EV_NS(subset_pin_list), "'.");
            status = false;
        }
    }

    // Check for bus intersections with previously defined buses.

    for (int old_bus_idx = 0; old_bus_idx < bus_idx; old_bus_idx++)
    {
        const char* old_bus_name = GetBusName(old_bus_idx);
        if (strcmp(old_bus_name, bus_name) == 0)
        {
            tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_3_STR", 0, EV_NS(name), line_number,
                            "Redeclaration of Bus '", EV_NS(bus_name), "' encountered. Bus names needs to be unique.");
            status = false;
            break;
        }

        const char* old_bus_pin_list = GetBusPins(old_bus_idx);
        const EV_Pgid old_bus_pgid = GetBusPgid(old_bus_idx);

        if (old_bus_pgid.HasIntersection(bus_pgid))
        {
            tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_7_STR", 0, EV_NS(name), line_number,
                             "Invalid Bus: '", EV_NS(bus_name), EV_NS(bus_pin_list), "' shares pins with existing Bus: '", 
                             EV_NS(old_bus_name), EV_NS(old_bus_pin_list), "'.");
            status = false;
        }
    }

    return status;
}

#endif // STAND_ALONE

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::ValidatePinListAndBuses
//
//  Description:
//
//  Validate that the Default PinList, Subset PinList and Bus Definitions follow
//  the following rules:
//
//  1. PinLists, SubsetPins, and Buses are formed with valid pins
//  2. SubsetPins are subsets of the Default PinList
//  3. Buses do not overlap with each other.
//  4. Buses are subsets of and in compatible order with the default PinList.
//  5. Buses are subsets of and in compatible order with any SubsetPins they
//     have an intersection with.
//  6. Buses are made up of pins that use the same AliasMap.
//
//-----------------------------------------------------------------------------
bool EVP_PinSupportData::
ValidatePinListAndBuses() const
{
    bool status = true;
    int line_number = __LINE__;
    const char* pin_list = GetDefaultPinList();
    int num_subset_pins = GetNumSubsetPins();
    const char* name =  __FILE__; //GetFileName();

#ifdef STAND_ALONE
    const EV_Pgid pin_list_pgid = GetDefaultPinListPgid();
#else
    const EV_Pgid tmp_pin_list_pgid =  PatternLVSupportUtil::ConvertPinListStringToPins(pin_list);
    if (!tmp_pin_list_pgid.Valid())
    {
        tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, EV_NS(name), line_number,
                         "Invalid (Null or Empty) PinList (Must contain valid pins)");
        return false;
    }

    const EV_Pgid pin_list_pgid = EV_CURTP->ev_GetCachedPgid();
    pin_list_pgid.Copy(tmp_pin_list_pgid);
#endif
    int num_buses = GetNumBuses();
    std::vector<EV_Pgid> old_bus_pgids(num_buses);
    std::vector<EV_Pgid> old_subset_pgids(num_subset_pins);

    // Check for SubsetPins not being a subset of default pin_list

    PatternLV* patlv = GetParent();
    if (patlv == NULL) return false;

    for (int subset_pin_idx = 0; subset_pin_idx < num_subset_pins; subset_pin_idx++)
    {
        const char* subset_pin_name = GetSubsetPinName(subset_pin_idx);
        const char* subset_pin_list = GetSubsetPinPins(subset_pin_idx);

        // NOTE: If subset_pin_list is empty, ignore that record
        if (!subset_pin_list || (*subset_pin_list == '\0'))
            continue; // with next subset_pin_idx

        for (int old_subset_pin_idx = 0; old_subset_pin_idx < subset_pin_idx; old_subset_pin_idx++)
        {
            if (strcmp(GetSubsetPinName(old_subset_pin_idx), subset_pin_name) == 0)
            {
		if (patlv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT) 
		    tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, EV_NS(name), line_number,
				     "Redeclaration of USeqPins encountered. USeqPins names needs to be unique.");
		else

		    tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, EV_NS(name), line_number,
				     "Redeclaration of SubsetPins encountered. SubsetPins names needs to be unique.");
                status = false;
                break;
            }
        }

#ifdef STAND_ALONE
        const EV_Pgid subset_pin_list_pgid = GetSubsetPinPgid(subset_pin_idx);
#else
        const EV_Pgid temp_subset_pin_list_pgid =  PatternLVSupportUtil::ConvertPinListStringToPins(subset_pin_list); // No pgid copy required since subset_pin_list_pgids are always compared with copied bus_pgids
	const EV_Pgid subset_pin_list_pgid = EV_CURTP->ev_GetCachedPgid();
	subset_pin_list_pgid.Copy(temp_subset_pin_list_pgid);

#endif
        if (!subset_pin_list_pgid.Valid())
        {
	    if (patlv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT) 
		tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, EV_NS(name), line_number,
				 "Invalid USeqPins (Must contain valid pins)");
		else
		tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, EV_NS(name), line_number,
				 "Invalid SubsetPins (Must contain valid pins)");
            return false;
        }


	old_subset_pgids[subset_pin_idx] = subset_pin_list_pgid;
        if (!(subset_pin_list_pgid <= pin_list_pgid)) //  Subset_pin_list must be an improper subset of pin_list
        {
	    if (patlv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT) 
		tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_5_STR", 0, EV_NS(name), line_number,
				 "Invalid USeqPins: '", EV_NS(subset_pin_list), "' is not a subset of PinList: '", EV_NS(pin_list), "'.");
	    else
		tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_5_STR", 0, EV_NS(name), line_number,
				 "Invalid SubsetPins: '", EV_NS(subset_pin_list), "' is not a subset of PinList: '", EV_NS(pin_list), "'.");
            status = false;
        }


	// USeqPins must not overlap eachother.
	if (patlv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT) {
	    for (int old_subset_pin_idx = 0; old_subset_pin_idx < subset_pin_idx; old_subset_pin_idx++) {
		const char* old_subset_pin_name = GetSubsetPinName(old_subset_pin_idx);
		if (old_subset_pgids[old_subset_pin_idx].HasIntersection(subset_pin_list_pgid)) {
			
		    EV_String error_msgd;
		    error_msgd.sprintf("Invalid USeqPins: '%s ' shares pins with existing USeqPins: ' %s '.", EV_NS(subset_pin_name), EV_NS(old_subset_pin_name));
		    
		    tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, EV_NS(name), line_number,
				     (const char*)error_msgd);
		    status = false;
		}
	    }
	}
	

    }

    // Check for buses with intersecting pins

    for (int bus_idx = 0; bus_idx < num_buses; bus_idx++)
    {
        const char* bus_name = GetBusName(bus_idx);
        const char* bus_pin_list = GetBusPins(bus_idx);

        // NOTE: If bus_pin_list is empty, ignore that record
        if (!bus_pin_list || (*bus_pin_list == '\0'))
            continue; // with next bus_idx

#ifdef STAND_ALONE
        const EV_Pgid bus_pgid = GetBusPgid(bus_idx);

        if (!bus_pgid.Valid())
        {
            tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, EV_NS(name), line_number,
                                        "Invalid Bus (Must contain valid pins).");
            return false;
        }

        line_number = GetBusLineNumber(bus_idx);
#else
        const EV_Pgid tmp_bus_pgid =  PatternLVSupportUtil::ConvertPinListStringToPins(bus_pin_list);

        if (!tmp_bus_pgid.Valid())
        {
            tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, EV_NS(name), line_number,
                                        "Invalid Bus (Must contain valid pins).");
            return false;
        }

        const EV_Pgid bus_pgid = EV_CURTP->ev_GetCachedPgid();
        bus_pgid.Copy(tmp_bus_pgid);
#endif
        // Check for bus definition being incompatible with default PinList

        if (pin_list_pgid.HasIntersection(bus_pgid) && (pin_list_pgid.CompatibleOrder(bus_pgid) == false))
        {
            tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_5_STR", 0, EV_NS(name), line_number,
                            "Invalid Bus: '", EV_NS(bus_pin_list), "' is not a subset of and in compatible order with PinList: '", EV_NS(pin_list), "'.");
            status = false;
        }

        // Check for bus definition being incompatible with SubsetPins

        for (int subset_pin_idx = 0; subset_pin_idx < num_subset_pins; subset_pin_idx++)
        {
            const char* subset_pin_list = GetSubsetPinPins(subset_pin_idx);
            // NOTE: If subset_pin_list is empty, ignore that record
            if (!subset_pin_list || (*subset_pin_list == '\0'))
                continue; // with next subset_pin_idx

#ifdef STAND_ALONE
            const EV_Pgid subset_pin_list_pgid = GetSubsetPinPgid(subset_pin_idx);
#else
            const EV_Pgid temp_subset_pin_list_pgid =  PatternLVSupportUtil::ConvertPinListStringToPins(subset_pin_list); // No pgid copy required since subset_pin_list_pgids are always compared with copied bus_pgids
	    const EV_Pgid subset_pin_list_pgid = EV_CURTP->ev_GetCachedPgid();
	    subset_pin_list_pgid.Copy(temp_subset_pin_list_pgid);
#endif
            if (subset_pin_list_pgid.HasIntersection(bus_pgid) && (subset_pin_list_pgid.CompatibleOrder(bus_pgid) == false))
            {
	    if (patlv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT) 
                tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_5_STR", 0, EV_NS(name), line_number,
				 "Invalid Bus: '", EV_NS(bus_pin_list), "' is not a subset of and in compatible order with USeqPins: '", EV_NS(subset_pin_list), "'.");
	    else
                tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_5_STR", 0, EV_NS(name), line_number,
				 "Invalid Bus: '", EV_NS(bus_pin_list), "' is not a subset of and in compatible order with SubsetPins: '", EV_NS(subset_pin_list), "'.");
	    status = false;
            }
        }

        // Check for bus intersections with previously defined buses.

        old_bus_pgids[bus_idx] = bus_pgid;

        for (int old_bus_idx = 0; old_bus_idx < bus_idx; old_bus_idx++)
        {
            if (strcmp(GetBusName(old_bus_idx), bus_name) == 0)
            {
                tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_3_STR", 0, EV_NS(name), line_number,
                                "Redeclaration of Bus '", EV_NS(bus_name), "' encountered. Bus names needs to be unique.");
                status = false;
                break;
            }

            const char* old_bus_pin_list = GetBusPins(old_bus_idx);
            // NOTE: If old_bus_pin_list is empty, ignore that record
            if (!old_bus_pin_list || (*old_bus_pin_list == '\0'))
                continue; // with next old_bus_idx

            if (old_bus_pgids[old_bus_idx].HasIntersection(bus_pgid))
            {
                tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_5_STR", 0, EV_NS(name), line_number,
                                "Invalid Bus: '", EV_NS(bus_pin_list), "' shares pins with existing Bus: '", EV_NS(old_bus_pin_list), "'.");
                status = false;
            }
        }

        PatternLV* patLV = GetParent();

        EVP_PinAliasMapSupportData* pinAliasMapSupportData = NULL;

        if (patLV == NULL)
        {
            tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_1_STR", 0, EV_NS(name), line_number,
                                       "Bus encountered before default AliasMap declaration. Bus is allowed only after the default AliasMap declaration.");
            status = false;
            continue;
        }

        pinAliasMapSupportData = patLV->GetPinAliasMapSupportData();
	int num_bus_pins = 0;
	int* bus_pins = bus_pgid.GetPinList(num_bus_pins);
	if (pinAliasMapSupportData) {
	    PerPinAliasMap& perPinAliasMap = pinAliasMapSupportData->GetPerPinAliasMap();

	    bool cmp_alias_map_id_set = false;
	    int cmp_alias_map_id = -1;
	    
	    for (int bus_pin_idx = 0; bus_pin_idx < num_bus_pins; bus_pin_idx++) {
		int bus_pin = bus_pins[bus_pin_idx];
		int alias_map_id = perPinAliasMap.GetAliasMapId(bus_pin);
		
		if (cmp_alias_map_id_set == false)  {
		    cmp_alias_map_id = alias_map_id;
		    cmp_alias_map_id_set = true;
		}
		else if (alias_map_id != cmp_alias_map_id)   {
		    tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_3_STR", 0, EV_NS(name), line_number,
				     "Invalid Bus: '", EV_NS(bus_pin_list), "' contains pins that are not assigned to the same AliasMap.");
		    status = false;
		    break;
		}
	    }
	}
        //
        // Check for all pins having the same data ratio
        int bus_data_ratio = -1; // init value
        for (int bus_pin_idx = 0; bus_pin_idx < num_bus_pins; bus_pin_idx++)
        {
            if (bus_pin_idx == 0)
            {
                bus_data_ratio = GetPinDataRatio(bus_pins[bus_pin_idx]);
            }
            else if (bus_data_ratio != GetPinDataRatio(bus_pins[bus_pin_idx]))
            {
                tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_3_STR", 0, EV_NS(name), line_number,
                                                "Invalid Bus: '", EV_NS(bus_pin_list), "' contains pins that have different data ratios.");
                status = false;
                break;
            }
        }
        //
        // Check for radix other than ascii on data ratio > 1
        int bus_radix = GetBusRadix(bus_idx);
        if (bus_data_ratio > 1 && bus_radix > 1)
        {
                tr_error_handler(ERR_EVERROR, PATTERN_LV, ERR_TR, "ERROR_3_STR", 0, EV_NS(name), line_number,
                                                "Invalid Bus: '", EV_NS(bus_pin_list), "' has a data ratio > 1 and a radix other than ascii.");
                status = false;
        }
    }

    return status;
}


bool EVP_PinSupportData::
ResyncPerPinData()
{
    bool retstatus = true;
    PatternLV* parentlv = GetParent();
    if (parentlv == NULL) return false;
    
    EVO_TIPattern* tipat = parentlv->GetParentObj();
    int domain_id = parentlv->GetDomainId();
    int domain_index = tipat->GetDomainIndex(domain_id);


    EV_Pgid lvpins = parentlv->GetLVPins();
    int max_pgid = (int)lvpins.Largest();
    PerPinDataRatios.PreSize(max_pgid);
    int num_lvpins = 0;

    // initalize the data ratio for all pattern pins to 1
    int* lv_pinlist = lvpins.GetPinList(num_lvpins);
    for (int pin_index = 0; pin_index < num_lvpins; pin_index++) {
	PerPinDataRatios[lv_pinlist[pin_index]] = 1;
    }

    int num_data_ratios =  GetNumDataRatios();
    if (num_data_ratios > 0) {
	SetDefaultPinListDirty(true);
	for (int index = 0; index < num_data_ratios; index++) {
	    int data_ratio = GetDataRatioValue(index);
#if !defined(STAND_ALONE)
	    const char* pin_group_name = GetDataRatioPins(index);
	    EV_Pgid pins =  PatternLVSupportUtil::ConvertPinListStringToPins(pin_group_name);
#else
	    EV_Pgid pins = EV_Pgid(DataRatioPgids[index]);
#endif
	    int largest_pin = (int)(pins.Largest()) +1;
	    PerPinDataRatios.PreSize(largest_pin);
	    int num_pins = 0;
	    int* pin_list = pins.GetPinList(num_pins);
	    for (int pin_index = 0; pin_index < num_pins; pin_index++) {
		PerPinDataRatios[pin_list[pin_index]] = data_ratio;
	    }
	}
    }
    
    PatternLV* patlv = GetParent();
    EVP_PatternGroup* pg_ptr= patlv->GetPGDomainPinsPtr();

    int num_pins =  PerPinDataRatios.LargestDefined()+1;
    int* data_ratios = PerPinDataRatios.GetArray();
    int status = 0;
    status = pg_ptr->ValidateDataRatios(patlv, domain_index, num_pins, data_ratios);
    retstatus = (status == 0);


    // resync the PinUsage information, create per pin PinUsage data
    // from the PinUsage strings.

    PinUsageDigitalTypes.PreSize(max_pgid);

    int num_pin_usages =  GetNumPinUsages();
    for (int pindex = 0; pindex < num_pin_usages; pindex++) {
	int digital_idv = GetPinUsageDigitalTypeId(pindex);

#if !defined(STAND_ALONE)
	const char* pin_group_name = GetPinUsagePins(pindex);
	EV_Pgid pins =  PatternLVSupportUtil::ConvertPinListStringToPins(pin_group_name);
#else
	EV_Pgid pins = EV_Pgid(PinUsagePgids[pindex]);
#endif
	int largest_pin = (int)(pins.Largest()) +1;
	PerPinDigitalTypeUsages.PreSize(largest_pin);
	int num_pins = 0;
	int* pin_list = pins.GetPinList(num_pins);
	for (int pin_index = 0; pin_index < num_pins; pin_index++) {
	    PerPinDigitalTypeUsages[pin_list[pin_index]] |= (0x1 << digital_idv);
	    
	}
    }
    

    num_pins =  PerPinDigitalTypeUsages.LargestDefined()+1;
    int* digital_types = PerPinDigitalTypeUsages.GetArray();
    status |= pg_ptr->UpdatePinUsage(patlv, domain_index, num_pins, digital_types);

    retstatus = (status == 0);
    return retstatus;
}


PatternLV* EVP_PinSupportData::
GetParent() const
{
    return (ParentPtr.dref());
}

void EVP_PinSupportData::
DebugDump(FILE *file, int indent) const
{

    fprintf(file, "%sDebugDump of EVP_PinSupportData:\n", EV_NS(Indent(indent)));
    fprintf(file, "%sParent = %p\n", EV_NS(Indent(indent + 1)), GetParent());//32_to_64 porting
    PatternLV* patlv = GetParent();
    if (patlv == NULL) return;

    fprintf(file, "%sPinList = \"%s\"", EV_NS(Indent(indent + 1)), EV_NS(GetDefaultPinList()));
#ifdef STAND_ALONE
    fprintf(file, ", Pgid = \"%d\", LineNumber = \"%d\"", static_cast<int>(GetDefaultPinListPgid()), GetDefaultPinListLineNumber());
#endif // STAND_ALONE
    fprintf(file, ", PinListSignalHeaderId = \"%d\", PinListDirty = \"%s\"\n", static_cast<int>(GetDefaultPinListSignalHeaderId()), (GetDefaultPinListDirty()) ? "true": "false");

    int num_pin_usages = GetNumPinUsages();
    fprintf(file, "%sNumPinUsages = %d\n", EV_NS(Indent(indent + 1)), num_pin_usages);
    for (int index = 0; index < num_pin_usages; index++) {
        fprintf(file, "%sUsagePins = \"%s\", DigitalType = \"%s\" (%d)\n", EV_NS(Indent(indent + 2)), EV_NS(GetPinUsagePins(index)), EV_NS(GetPinUsageDigitalType(index)), GetPinUsageDigitalTypeId(index));
    }
    int num_sub_pins = GetNumSubsetPins();    
    fprintf(file, "%sNumSubsetPins = %d\n", EV_NS(Indent(indent + 1)), num_sub_pins);
    for (int index = 0; index < num_sub_pins; index++) {
	if (patlv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT) 
	    fprintf(file, "%sUSeqPin = \"%s\", Pins = \"%s\"", EV_NS(Indent(indent + 2)), EV_NS(GetSubsetPinName(index)), EV_NS(GetSubsetPinPins(index)));
	else
	    fprintf(file, "%sSubsetPin = \"%s\", Pins = \"%s\"", EV_NS(Indent(indent + 2)), EV_NS(GetSubsetPinName(index)), EV_NS(GetSubsetPinPins(index)));
#ifdef STAND_ALONE
        fprintf(file, ", Pgid = \"%d\", LineNumber = \"%d\"", static_cast<int>(GetSubsetPinPgid(index)), GetSubsetPinLineNumber(index));
#endif // STAND_ALONE
	if (patlv->GetPatternType().GetPatternContent() == UTL_USEQ_PAT) 
	    fprintf(file, ", USeqPinSignalHeaderId = \"%d\", USeqPinDirty = \"%s\"\n", static_cast<int>(GetSubsetPinSignalHeaderId(index)), (GetSubsetPinDirty(index)) ? "true": "false");
	else
	    fprintf(file, ", SubsetPinSignalHeaderId = \"%d\", SubsetPinDirty = \"%s\"\n", static_cast<int>(GetSubsetPinSignalHeaderId(index)), (GetSubsetPinDirty(index)) ? "true": "false");
    }
    int num_buses = GetNumBuses();
    fprintf(file, "%sNumBuses = %d\n", EV_NS(Indent(indent + 1)), num_buses);
    for (int index = 0; index < num_buses; index++) {
        fprintf(file, "%sBus = \"%s\", Pins = \"%s\", Radix = %d", EV_NS(Indent(indent + 2)), EV_NS(GetBusName(index)), EV_NS(GetBusPins(index)), GetBusRadix(index));
#ifdef STAND_ALONE
        fprintf(file, ", Pgid = \"%d\", LineNumber = \"%d\"", static_cast<int>(GetBusPgid(index)), GetBusLineNumber(index));
#endif // STAND_ALONE
        fprintf(file, "\n");
    }
    int num_ratio = GetNumDataRatios();
    fprintf(file, "%sNumDataRatios = %d\n", EV_NS(Indent(indent + 1)), num_ratio);
    for (int index = 0; index < num_ratio; index++) {
        fprintf(file, "%sDataRatio = %d, Pins = \"%s\"\n", EV_NS(Indent(indent + 2)), GetDataRatioValue(index), EV_NS(GetDataRatioPins(index)));
    }
    int num_pins = PerPinDataRatios.LargestDefined()+1;
    fprintf(file, "%sPerPinDataRatios num pins -= %d\n", EV_NS(Indent(indent + 1)), num_pins);
    for (int index = 0; index < num_pins; index++) {
        fprintf(file, "%sPerPinDataRatio[%d] = %d \n", EV_NS(Indent(indent + 2)), index, PerPinDataRatios[index]);
    }
    
}



#if !defined(STAND_ALONE)

void  EVP_PinSupportData::
UpdateSeparators(EVO_SignalHeader* header)
{
    if (header == NULL) return;
    int sh_headerid = (int)header->GetHeaderId();
    const PatternLV* pattern_lv = GetParent();
    if (pattern_lv == NULL) return;
    const EV_HeaderIdArray* ltogshids = pattern_lv->GetLtoGSHIds();
    if (ltogshids == NULL) return;
    int localid = ltogshids->FindValue(sh_headerid);
    if (localid >= 0) {
	ByteArray& sh_separators = HeaderSeparators[localid];
	int8* pin_separators = sh_separators.GetArray();
	if (pin_separators != NULL) {
	    int num_signal_recs  = sh_separators.LargestDefined() +1;
	    int num_sh_recs = header->GetNumSignals();
            bool spaceOnNextPin = false;
            for (int rec_index = 0, pin_index = 0; rec_index < num_sh_recs; rec_index++, pin_index++) {
                BaseSignalHeaderRec *rec = header->GetSignalHeaderRec(rec_index);
                if (rec && rec->GetType() == EV_SIGNAL_HEADER_BUS_REC)
                {
                    // to keep the pins in sync when we encounter a bus, advance the pin index
                    // by the number of pins in the bus (-1 because the for loop will still increment it)
                    SignalHeaderBusRec *brec = (SignalHeaderBusRec *)rec;
                    pin_index += brec->GetPgid().NumPins() - 1;
                    spaceOnNextPin = true; // insert a space after a bus
                }
                else
                {
                    if (pin_separators[pin_index] != 0 || spaceOnNextPin) 
                        header->InsertSeparatorI(rec_index);
                    else
                        header->RemoveSeparatorI(rec_index);
                    spaceOnNextPin = false;
                }
            }
	}
    }
}

#endif // !defined(STAND_ALONE)


//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::ResyncDefaultSignalHeader
//
//  Description:
//
//  Build or Rebuild the default SignalHeader using the default PinList and Bus
//  information that is stored in this object.
//
//-----------------------------------------------------------------------------
EV_HeaderId EVP_PinSupportData::
ResyncDefaultSignalHeader(bool isDirty, int domain_index)
{
    EV_HeaderId header_id = -1;                                       // Default to header Id undefined

#ifdef STAND_ALONE
    int line_number = GetDefaultPinListLineNumber();
#else
    int line_number = -1;
#endif

    const char* pin_list = GetDefaultPinList();
#ifdef STAND_ALONE
    const EV_Pgid pin_list_pgid = GetDefaultPinListPgid();
#else
    const EV_Pgid pin_list_pgid = EV_CURTP->ev_GetCachedPgid();
    pin_list_pgid.Copy( PatternLVSupportUtil::ConvertPinListStringToPins(pin_list));
#endif
    EVO_SignalHeader* header = NULL;


    if (!pin_list_pgid.Valid())
        return header_id;

    header_id = GetDefaultPinListSignalHeaderId();
    int local_headerid  = -1;
    const PatternLV* pattern_lv = GetParent();


    if (header_id.Valid())
    {
        if (!isDirty)   // Do nothing to the Header definition. It exists and has not changed.
            return header_id;

        // Destroy the old signal header so that it can be recreated later.

        header = header_id.GetHeader();
        header->Clear();   // Clear Data in the default header.
    }
    else
    {
        // Create the header name
        const PatternLV* pattern_lv = GetParent();
        const char* pattern_name = pattern_lv->GetName();
	EVO_TIPattern* tipat  = pattern_lv->GetParentObj();
	if (tipat == NULL) return false;
	const char* domain_name = tipat->GetDomainName(domain_index);

        const char* header_ext = "__sh";
	int domain_name_len = (domain_name != NULL) ? strlen(domain_name) : 0;
        int header_name_len = strlen(pattern_name) + strlen(header_ext) + domain_name_len +10;
        char* header_name = new char[header_name_len + 1];
	if (domain_name_len > 0)
	    sprintf(header_name, "%s__%s_PinList%s", domain_name, pattern_name, header_ext);
	else
	    sprintf(header_name, "%s_PinList%s", pattern_name, header_ext);

        // create the SignalHeader object

        header = NEW_BASESHARED_OBJECT EVO_SignalHeader(header_name, pattern_lv);
	header->SetUserName("PinList");
#if !defined(STAND_ALONE)
	header->AddAncestor(pattern_lv);
#endif
        delete [] header_name;
    }

    int status = 0;
    int num_pins = 0;
    bool pin_separator = false;

    EV_Pgid* pins = reinterpret_cast<EV_Pgid*>(pin_list_pgid.GetPinList(num_pins));

    if (isDirty)
    {

        // Re-Create the Header using Bus Definitions presently defined.

        int num_buses = GetNumBuses();

        for (int pin_idx = 0; pin_idx < num_pins; pin_idx++)
        {
            EV_Pgid pin = pins[pin_idx];
	    int data_ratio = GetPinDataRatio((int)pin);
            int bus_idx = 0;

            for (; bus_idx < num_buses; bus_idx++)
            {
                const char* bus_pin_list = GetBusPins(bus_idx);
#ifdef STAND_ALONE
                const EV_Pgid bus_pgid = GetBusPgid(bus_idx);
#else
                const EV_Pgid bus_pgid =  PatternLVSupportUtil::ConvertPinListStringToPins(bus_pin_list); // No need to copy yet since bus_pgids are only compared to pin_list_pgids
#endif
                if (bus_pgid.HasIntersection(pin))
                {
                    const char* bus_name = GetBusName(bus_idx);
                    const char* header_name = header->GetName();
                    int bus_radix = GetBusRadix(bus_idx);
                    int bus_separator = 1;

                    if (pin_idx == 0)
                        bus_separator = 0;
#ifdef STAND_ALONE
                    status |= header->AddBus(bus_name, bus_pgid, bus_radix, bus_separator, data_ratio);
#else
                    EV_Pgid perm_bus_pgid;
                    perm_bus_pgid.Allocate();                                                     // Allocate permanent pgid
                    perm_bus_pgid.Copy(bus_pgid);                                                 // Copy temp pgid to permanent pgid
                    status |= header->AddBus(bus_name, perm_bus_pgid, bus_radix, bus_separator, data_ratio);
#endif
                    pin_idx += bus_pgid.NumPins() - 1;
		    pin_separator = true;
                    break;
                }
            }

            if (bus_idx == num_buses)
	    {
                status |= header->AddSignal(pin, pin_separator, data_ratio);
		pin_separator = false;
	    }
        }
    }
    else
    {
        // Initial Creation of Header with no bus definitions

        for (int pin_idx = 0; pin_idx < num_pins; pin_idx++)
        {
            EV_Pgid pin = pins[pin_idx];
	    int data_ratio = GetPinDataRatio((int)pin);
            status |= header->AddSignal(pin, false, data_ratio);
        }
    }

    status |= header->SignalDefinitionComplete();

    if (status != 0) {
        return header_id;
    }

    header_id = header->GetHeaderId();
#if !defined(STAND_ALONE)
    UpdateSeparators(header);
    EV_HeaderIdArray* ltogshids = (EV_HeaderIdArray*)pattern_lv->GetLtoGSHIds();
    if (ltogshids != NULL) {
	int headeridv = (int)header_id;
	int localid = ltogshids->FindValue(headeridv);
	if (localid == -1)
	    (*ltogshids)[ltogshids->LargestDefined()+1] = header_id;
    }
    

#endif //!defined(STAND_ALONE)

    // add only the Pattern signal header to the object.
    SetDefaultPinListSignalHeaderId(header_id);
    return header_id;
}

//-----------------------------------------------------------------------------
//
//  EVP_PinSupportData::ResyncSubsetPinsSignalHeader
//
//  Description:
//
//  Build or Rebuild the Subset SignalHeader using the SubsetPin and Bus
//  information stored in this object.
//
//-----------------------------------------------------------------------------

EV_HeaderId EVP_PinSupportData::
ResyncSubsetPinSignalHeader(int index, bool isDirty, int domain_index) 
{
    EV_HeaderId header_id = -1;                                // Default to header Id undefined

#ifdef STAND_ALONE
    int   line_number = GetSubsetPinLineNumber(index);
#else
    int   line_number = -1;
#endif

    EV_HeaderId default_header_id = GetDefaultPinListSignalHeaderId();

    if (!default_header_id.Valid())
        return header_id;

    const char* subset_pin_name = GetSubsetPinName(index);
    const char* pin_list = GetSubsetPinPins(index);
    // NOTE: If subset_pin_list is empty, ignore that record
    if (!pin_list || (*pin_list == '\0'))
        return header_id;

    EVO_SignalHeader* header = NULL;
    header_id = GetSubsetPinSignalHeaderId(index);

    if (header_id.Valid())
    {
        if (!isDirty)   // Do nothing to the Header definition. It exists and has not changed.
            return header_id;

        // Destroy the old signal header so that it can be recreated later.

        header = header_id.GetHeader();
        header->Clear();   // Clear old version of header if necessary.
    }
    else
    {
        // Create the name of the SubsetPins Header
        const PatternLV* pattern_lv = GetParent();
        const char* pattern_name = pattern_lv->GetName();
	EVO_TIPattern* tipat  = pattern_lv->GetParentObj();
	if (tipat == NULL) return false;
	const char* domain_name = tipat->GetDomainName(domain_index);
	int domain_name_len = (domain_name != NULL) ? strlen(domain_name) : 0;
        const char* header_ext = "__sh";
        int header_name_len = strlen(pattern_name) + strlen(subset_pin_name) + strlen(header_ext) + domain_name_len +3;
        char* header_name = new char[header_name_len + 1];
	if (domain_name_len != 0) 
	    sprintf(header_name, "%s__%s_%s%s", domain_name, pattern_name, subset_pin_name, header_ext);
	else
	    sprintf(header_name, "%s_%s%s", pattern_name, subset_pin_name, header_ext);
;
        // create the Subset Pin SignalHeader object

        header = NEW_BASESHARED_OBJECT EVO_SignalHeader(header_name, pattern_lv);
	header->SetUserName(subset_pin_name);
	
        delete[] header_name;
    }

    int status = 0;

#ifdef STAND_ALONE
    const EV_Pgid pin_list_pgid = GetSubsetPinPgid(index);
#else
    const EV_Pgid pin_list_pgid = EV_CURTP->ev_GetCachedPgid();
    pin_list_pgid.Copy( PatternLVSupportUtil::ConvertPinListStringToPins(pin_list));
#endif
    int num_pins = 0;
    EV_Pgid* pins = reinterpret_cast<EV_Pgid*>(pin_list_pgid.GetPinList(num_pins));
    bool pin_separator = false;

    if (isDirty)
    {
        // Re-Create the Header using Bus Definitions presently defined.

        int num_buses = GetNumBuses();

        for (int pin_idx = 0; pin_idx < num_pins; pin_idx++)
        {
            EV_Pgid pin = pins[pin_idx];
	    int data_ratio = GetPinDataRatio((int)pin);
            int bus_idx = 0;

            for (; bus_idx < num_buses; bus_idx++)
            {
                const char* bus_pin_list = GetBusPins(bus_idx);
#ifdef STAND_ALONE
                const EV_Pgid bus_pgid = GetBusPgid(bus_idx);
#else
                const EV_Pgid bus_pgid =  PatternLVSupportUtil::ConvertPinListStringToPins(bus_pin_list); // No need to copy since bus_pgid only compared with Subpins pgid.
#endif
                if (!bus_pgid.Valid())
                    return header_id;

                if (bus_pgid.HasIntersection(pin))
                {
                    const char* bus_name = GetBusName(bus_idx);
                    const char* header_name = header->GetName();
                    int bus_radix = GetBusRadix(bus_idx);
                    int bus_separator = 1;

                    if (pin_idx == 0)
                        bus_separator = 0;
#ifdef STAND_ALONE
                    status |= header->AddBus(bus_name, bus_pgid, bus_radix, bus_separator, data_ratio);
#else
                    EV_Pgid perm_bus_pgid;
                    perm_bus_pgid.Allocate();                                                     // Allocate permanent pgid
                    perm_bus_pgid.Copy(bus_pgid);                                                 // Copy temp pgid to permanent pgid
                    status |= header->AddBus(bus_name, perm_bus_pgid, bus_radix, bus_separator, data_ratio);
#endif
                    pin_idx += bus_pgid.NumPins() - 1;
		    pin_separator = true;
                    break;
                }
            }

            if (bus_idx == num_buses) 
	    {
                status |= header->AddSignal(pin, pin_separator, data_ratio);
		pin_separator = false;
	    }
        }
    }
    else
    {
        // Initial Creation of Header with no bus definitions

        for (int pin_idx = 0; pin_idx < num_pins; pin_idx++)
        {
            EV_Pgid pin = pins[pin_idx];
	    int data_ratio = GetPinDataRatio((int)pin);
            status |= header->AddSignal(pin, false);
        }
    }

    status |= header->SignalDefinitionComplete();

    if (status != 0)
        return header_id;

    // Add only the Pattern signal header ID to the patternLV object.
    header_id = header->GetHeaderId();

#if !defined(STAND_ALONE)
    UpdateSeparators(header);
    const PatternLV* patlv = GetParent();
    EV_HeaderIdArray* ltogshids = (EV_HeaderIdArray*)patlv->GetLtoGSHIds();
    if (ltogshids != NULL) {
	int headeridv = (int)header_id;
	int localid = ltogshids->FindValue(headeridv);
	if (localid == -1)
	    (*ltogshids)[ltogshids->LargestDefined()+1] = header_id;
    }
    
#endif //!defined(STAND_ALONE)

    SetSubsetPinSignalHeaderId(index, header_id);
    return header_id;
}


//====================================================================================
// Class   : EVP_DataRatioResolvedData
// Purpose : class to store the Resolved DataRatio information. This includes
//           the number of data ratios, the data ratio values and the pins which
//           use the data ratio.  This infomration is obtained using the per pin data ratio.
//====================================================================================

EVP_DataRatioResolvedData::
EVP_DataRatioResolvedData() :
    min_data_ratio(1),
    max_data_ratio(1)
{
}

EVP_DataRatioResolvedData::
~EVP_DataRatioResolvedData()
{
}

bool EVP_DataRatioResolvedData::
ReSync(int num_pins, int* data_ratios, bool pinHwAttr)
{

    vector<int> new_data_ratios;
    new_data_ratios.assign (data_ratios, data_ratios+num_pins);
    int num_orig_pins = per_pin_data_ratios.size();
    if ((num_orig_pins == num_pins && new_data_ratios == per_pin_data_ratios )) return false;

#if !defined(STAND_ALONE)
    if (EV_CURTP -> GetAdapterboardValid() == 0) {
	return false;
    }

#endif

    if (num_orig_pins != 0) {
	// only the pins that are not 0 in the data_ratio_to_pins against the
	// new_data_ratios vector, if they are all the same we are done, otherwise we need
	// to recreate the resolved data. This data is stored per domain, the data_ratios
	// passed in are a merged version for all the domains.
	std::vector<int>::iterator driter;
	int pin_index = 0;
	bool resolve_need = false;
	for (driter = per_pin_data_ratios.begin(); driter != per_pin_data_ratios.end() && resolve_need == false; driter++) {
	    if (pin_index < num_pins && *driter > 0 && (*driter != data_ratios[pin_index]
#if !defined(STAND_ALONE)
							
#endif // !defined(STAND_ALONE)
							))
		resolve_need = true;
	    pin_index++;
	}
	if (resolve_need == false && num_pins == num_orig_pins) return false;
    }

    int num_pins_obj = num_pins;


    // recreate the data based on the data_ratios passed in.
    per_pin_data_ratios.clear();
    unique_data_ratios.clear();
    data_ratio_to_pins.clear();
#if !defined(STAND_ALONE)
    data_ratio_to_pinml.clear();
#endif

    min_data_ratio = max_data_ratio = 1;
    if (data_ratios == NULL) return false;
    
    vector<int> sparse_pin_ratios;
    for (int pin = 0; pin < num_pins_obj; pin++) {
	int pin_data_ratio = data_ratios[pin];
	// only resolve pins that are part of this domiain, those are the pins that a non zero
	if (data_ratios[pin] > 0) {
	    map<int, vector<int> >::iterator data_ratio_to_pin_it = data_ratio_to_pins.find(pin_data_ratio);
	    if (data_ratio_to_pin_it == data_ratio_to_pins.end()) {
		vector<int> pins_used;
		pins_used.push_back(pin);
		int num_sparse_pin_ratios = sparse_pin_ratios.size();
		if (pin_data_ratio >= num_sparse_pin_ratios)
		    sparse_pin_ratios.resize(pin_data_ratio+1);
		sparse_pin_ratios[pin_data_ratio]  = pin_data_ratio;
		data_ratio_to_pins[pin_data_ratio] = pins_used;
	    }
	    else {
		data_ratio_to_pin_it->second.push_back(pin);
	    }
	}
    }
    
    per_pin_data_ratios = new_data_ratios;


    vector<int>::iterator sparse_it;
#if !defined(STAND_ALONE)
    bool hw_attrs_empty = true;
#endif // !defined(STAND_ALONE)
    for (sparse_it = sparse_pin_ratios.begin(); sparse_it != sparse_pin_ratios.end(); sparse_it++) {
	int dr  = *sparse_it;
	if (dr != 0) {
	    unique_data_ratios.push_back(dr);

#if !defined(STAND_ALONE)
	    // temporary comment out until I can get the PinML to compile or use an IPinML

	    // create the PinML object for this data ratio 
	    vector<int>& pinlist =  data_ratio_to_pins[dr];
	    vector<int>::iterator pinlist_iter;
	    UTL::PinML pinml_pins;
	    for (pinlist_iter = pinlist.begin(); pinlist_iter != pinlist.end(); pinlist_iter++) {
		EV_Pgid pin_pgid(*pinlist_iter);
		const char* pin_name = pin_pgid.GetName();
		if (pin_name != NULL)
		    pinml_pins += pin_name;
	    }
	    data_ratio_to_pinml[dr] = pinml_pins;

#endif // !defined(STAND_ALONE)

	}
    }
    min_data_ratio = *std::min_element(unique_data_ratios.begin(), unique_data_ratios.end());
    max_data_ratio = *std::max_element(unique_data_ratios.begin(), unique_data_ratios.end());

    return true;
}

int EVP_DataRatioResolvedData::
GetNumDataRatios() const
    
{
    return unique_data_ratios.size();
}

int EVP_DataRatioResolvedData::
GetDataRatio(int index) const
    
{
    if (index < 0 || index >= unique_data_ratios.size()) return 0;
    return unique_data_ratios[index];
}
vector<int> EVP_DataRatioResolvedData::
GetPins(int index) const
    
{
    EVP_DataRatioResolvedData* ptr = (EVP_DataRatioResolvedData*)this;
    static vector <int> empty_pins;
    if (index < 0 || index >= unique_data_ratios.size()) return empty_pins;
    int data_ratio = unique_data_ratios[index];
    vector<int>& pinlist =  ptr->data_ratio_to_pins[data_ratio];
    return pinlist;
}

std::vector<unsigned int> EVP_DataRatioResolvedData::
GetUniqueDataRatios() const
{
    return unique_data_ratios;
}

#if !defined(STAND_ALONE) 


UTL::PinML EVP_DataRatioResolvedData::
GetPinML(int data_ratio) const
{
    EVP_DataRatioResolvedData* ptr = (EVP_DataRatioResolvedData*)this;
    UTL::PinML pinml_pins;
    std::map<int, UTL::PinML>::const_iterator dr_to_pinml_it;
    dr_to_pinml_it = data_ratio_to_pinml.find(data_ratio);
    if (dr_to_pinml_it == data_ratio_to_pinml.end())
      return pinml_pins;

    return dr_to_pinml_it->second;
}

#endif // !defined(STAND_ALONE)

//============================================================================================================
//============================================================================================================
#if defined(PHASE_EXEC_LIB) || defined(STAND_ALONE)

using namespace std;


EVP_MicroInstTable::
EVP_MicroInstTable()
{
}

EVP_MicroInstTable::
~EVP_MicroInstTable()
{
}
int EVP_MicroInstTable::
GetNumMicroInstrs() const
{
    return MicroIdData.size();
}

const UTLPatternMicroInstrData* EVP_MicroInstTable::
GetMicroInstData(int microid) const
{
    const UTLPatternMicroInstrData* microdata = NULL;
    if (microid >= 0 && microid < MicroIdData.size())
	microdata = MicroIdData[microid];
    return microdata;
}

int EVP_MicroInstTable::
AddMicroInst(const UTLPatternMicroInstrData& micro_instr, int micro_instid)
{
    map<UTLPatternMicroInstrData, int>::iterator micro_inst_itr = MicoInstrsLookup.find(micro_instr);
    if (micro_inst_itr == MicoInstrsLookup.end()) {

	if (micro_instid >= MicroIdData.size())
	    MicroIdData.resize(micro_instid+1);

	pair<map<UTLPatternMicroInstrData, int>::iterator, bool> mapit;
	mapit = MicoInstrsLookup.insert(pair<UTLPatternMicroInstrData, int>(micro_instr, micro_instid));
	MicroIdData[micro_instid] = (UTLPatternMicroInstrData*)&mapit.first->first;

    }
    else
	micro_instid = micro_inst_itr->second;

    return micro_instid;
}

void EVP_MicroInstTable::
DebugDump() const
{
    int num_microids = GetNumMicroInstrs();
    printf ("MicroTable contains %d instructions\n", num_microids);
    for (int microid = 0; microid < num_microids; microid++) {
	const UTLPatternMicroInstrData* micro_data = GetMicroInstData(microid);
	if (micro_data != NULL) {
	    printf ("MicroTable[%d] = \n", microid);
	    micro_data->DebugDump();  
	}
	else
	    printf ("MicroTable[%d] = NULL \n", microid);
	printf ("\n");
    }
    printf ("\n");
}


//------------------------------------------------------------------------------------
EVP_MicroInstDataManager* EVP_MicroInstDataManager::m_instance = NULL;

EVP_MicroInstDataManager::
EVP_MicroInstDataManager()
{
    // Intentionally left blank
}

EVP_MicroInstDataManager::
~EVP_MicroInstDataManager()
{
}

// returns singleton instance
EVP_MicroInstDataManager * EVP_MicroInstDataManager::
Instance() 
{
    if (m_instance == NULL) {
        m_instance = new EVP_MicroInstDataManager();
    }
    return m_instance;
}

void EVP_MicroInstDataManager::
RemoveMicroInstTable(int patlvid)
{
   EVP_MicroInstTable* inst_table = NULL;
   map<int, EVP_MicroInstTable*>::iterator microit = MicroInstTables.find(patlvid);
   if (microit != MicroInstTables.end()) {
       inst_table = microit->second;
       delete inst_table;
       MicroInstTables.erase(microit);
   }
}


// get PatternExec instance for pId, or create one if necessary
EVP_MicroInstTable* EVP_MicroInstDataManager::
GetMicroInstTable(int patlvid)
{
    EVP_MicroInstTable* inst_table = NULL;
    map<int, EVP_MicroInstTable*>::iterator microit = MicroInstTables.find(patlvid);
    if (microit == MicroInstTables.end()) {
	inst_table = new EVP_MicroInstTable();
	MicroInstTables[patlvid] = inst_table;
    }
    else
	inst_table = microit->second;

    return inst_table; 
}

#endif

// ---------------------------------------------------------------------------
// Class VM_PatDataPerDataRatio definition
// ---------------------------------------------------------------------------

VM_PatDataPerDataRatio::VM_PatDataPerDataRatio() :
    m_PatDataPerDataRatio()
{
    // Intentionally left blank 
}






// ---------------------------------------------------------------------------

VM_PatDataPerDataRatio::VM_PatDataPerDataRatio(EVP_BaseID id) :
    m_PatDataPerDataRatio()
{
    EVP_BaseID Id(id);
    EVP_ID_Type id_type = Id.GetType();
    if (id_type == EVP_ID_DOMAIN_GWID) {
        EVP_DomainGWID DGWID(id.GetID());
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int> id_vector = DGWID.GetData();
        if (id_vector.size() > 0) {
            std::vector<unsigned int>::const_iterator iter = id_vector.begin();
            unsigned int num_slices = *iter; ++iter;
            if (iter == id_vector.end()) return;
            for (int si = 0; ((si < num_slices) && (iter != id_vector.end())); ++si) {
                UTLDigitalSlice slice(*iter); ++iter;
                int slice_data_ratio = slice.GetDataRatio();
                m_PatDataPerDataRatio.resize(slice_data_ratio + 1);
                Vector2dInt& PatDataForDataRatio = m_PatDataPerDataRatio[slice_data_ratio];
                PatDataForDataRatio.resize(slice_data_ratio); // Let it also have dataRatio Vector1dInt for each data ratio phase
                for (int dr_phase = 0; ((dr_phase < slice_data_ratio) && (iter != id_vector.end())); ++dr_phase) {
                    EVP_IdGWID gwidId(*iter); ++iter;
                    PatDataForDataRatio[dr_phase] = gwidId.GetData();
                }
            }
        }
    }
    else if (id_type == EVP_ID_DOMAIN_PSELID) {
        EVP_DomainPSelId DPSelId(id.GetID());
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int> id_vector = DPSelId.GetData();
        if (id_vector.size() > 0) {
            std::vector<unsigned int>::const_iterator iter = id_vector.begin();
            unsigned int num_slices = *iter; ++iter;
            if (iter == id_vector.end()) return;
            for (int si = 0; ((si < num_slices) && (iter != id_vector.end())); ++si) {
                UTLDigitalSlice slice(*iter); ++iter;
                int slice_data_ratio = slice.GetDataRatio();
                m_PatDataPerDataRatio.resize(slice_data_ratio + 1);
                Vector2dInt& PatDataForDataRatio = m_PatDataPerDataRatio[slice_data_ratio];
                PatDataForDataRatio.resize(slice_data_ratio); // Let it also have dataRatio Vector1dInt for each data ratio phase
                for (int dr_phase = 0; ((dr_phase < slice_data_ratio) && (iter != id_vector.end())); ++dr_phase) {
                    EVP_PSELId pselId(*iter); ++iter;
                    PatDataForDataRatio[dr_phase] = pselId.GetData();
                }
            }
        }
    }
    else if (id_type == EVP_ID_DOMAIN_DIRID) {
        EVP_DomainDirId DDirId(id.GetID());
        // Data: { NumSlices, DigSliceM, DRm_Id1, DRm_Id2, ..., DRm_IdM, DigSliceN, DRn_Id1, DRn_Id2, ..., DRn_IdN, ... }
        std::vector<unsigned int> id_vector = DDirId.GetData();
        if (id_vector.size() > 0) {
            std::vector<unsigned int>::const_iterator iter = id_vector.begin();
            unsigned int num_slices = *iter; ++iter;
            if (iter == id_vector.end()) return;
            for (int si = 0; ((si < num_slices) && (iter != id_vector.end())); ++si) {
                UTLDigitalSlice slice(*iter); ++iter;
                int slice_data_ratio = slice.GetDataRatio();
                m_PatDataPerDataRatio.resize(slice_data_ratio + 1);
                Vector2dInt& PatDataForDataRatio = m_PatDataPerDataRatio[slice_data_ratio];
                PatDataForDataRatio.resize(slice_data_ratio); // Let it also have dataRatio Vector1dInt for each data ratio phase
                for (int dr_phase = 0; ((dr_phase < slice_data_ratio) && (iter != id_vector.end())); ++dr_phase) {
                    EVP_IdDir dirId(*iter); ++iter;
                    PatDataForDataRatio[dr_phase] = dirId.GetData();
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------

VM_PatDataPerDataRatio::VM_PatDataPerDataRatio(const VM_PatDataPerDataRatio& other) :
    m_PatDataPerDataRatio(other.m_PatDataPerDataRatio)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

VM_PatDataPerDataRatio& VM_PatDataPerDataRatio::operator=(const VM_PatDataPerDataRatio& other)
{
    m_PatDataPerDataRatio = other.m_PatDataPerDataRatio;
    return (*this);
}

// ---------------------------------------------------------------------------

VM_PatDataPerDataRatio::~VM_PatDataPerDataRatio()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
// Presizes the data container to have individual Vector1dInt for each phase of
// of the DataRatio. Each Vector1dInt is presized to to have num_columns elements.
// Each num_column elements will be preset the PatData to -1.
// ---------------------------------------------------------------------------
void VM_PatDataPerDataRatio::PreSize(const std::vector<unsigned int>& data_ratios, int num_columns)
{
    int max_data_ratio = (data_ratios.size() > 0) ? *std::max_element(data_ratios.begin(), data_ratios.end()) : 0;
    m_PatDataPerDataRatio.resize(max_data_ratio + 1);
    for (std::vector<unsigned int>::const_iterator drIter = data_ratios.begin(); drIter != data_ratios.end(); ++drIter) {
        unsigned int dataRatio = *drIter;
        if (dataRatio >= 1) {
            Vector2dInt& PatDataForDataRatio = m_PatDataPerDataRatio[dataRatio];
            PatDataForDataRatio.resize(dataRatio); // Let it also have dataRatio Vector1dInt for each data ratio phase
            for (int drPhase = 0; drPhase < dataRatio; ++drPhase) {
                PatDataForDataRatio[drPhase].resize(num_columns);
                int *pat_data = PatDataForDataRatio[drPhase].data();
                if (pat_data != NULL) {
                    memset(pat_data, -1, sizeof(int) * num_columns);
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Clears all the memory allocated by the object
// ---------------------------------------------------------------------------
void VM_PatDataPerDataRatio::Clear()
{
    // Note: No need to clear individual rows/columns, since clear also removes all its rows/column vector
    m_PatDataPerDataRatio.clear();
}

int VM_PatDataPerDataRatio::GetMaxDataRatios() const
{
    return ((m_PatDataPerDataRatio.size() == 0) ? 0 : m_PatDataPerDataRatio.size() - 1);
}

const Vector2dInt& VM_PatDataPerDataRatio::GetPatDataRatioVector(int data_ratio) const
{
    if ((data_ratio >= 0) && (data_ratio < m_PatDataPerDataRatio.size())) {
        return (m_PatDataPerDataRatio[data_ratio]);
    }
    static const Vector2dInt empty2DArray;
    return (empty2DArray);
}

const Vector1dInt& VM_PatDataPerDataRatio::GetPatDataVector(int data_ratio, int phase) const
{
    if (((data_ratio >= 0) && (data_ratio < m_PatDataPerDataRatio.size())) &&
        ((phase >= 0) && (phase < m_PatDataPerDataRatio[data_ratio].size()))) {
        return (m_PatDataPerDataRatio[data_ratio][phase]);
    }
    static const Vector1dInt empty1DArray;
    return (empty1DArray);
}

bool VM_PatDataPerDataRatio::SetPatData(int data_ratio, int phase, int pin, int value)
{
    if (((data_ratio >= 0) && (data_ratio < m_PatDataPerDataRatio.size())) &&
        ((phase >= 0) && (phase < m_PatDataPerDataRatio[data_ratio].size())) &&
        ((pin >= 0) && (pin < m_PatDataPerDataRatio[data_ratio][phase].size()))) {
        m_PatDataPerDataRatio[data_ratio][phase][pin] = value;
        return (true);
    }
    return (false);
}

int VM_PatDataPerDataRatio::GetPatData(int data_ratio, int phase, int pin) const
{
    if (((data_ratio >= 0) && (data_ratio < m_PatDataPerDataRatio.size())) &&
        ((phase >= 0) && (phase < m_PatDataPerDataRatio[data_ratio].size())) &&
        ((pin >= 0) && (pin < m_PatDataPerDataRatio[data_ratio][phase].size()))) {
        return (m_PatDataPerDataRatio[data_ratio][phase][pin]);
    }
    return (-1);
}

// ---------------------------------------------------------------------------
// Debug information of the DataContainer
// ---------------------------------------------------------------------------
void VM_PatDataPerDataRatio::DebugDump(FILE *fp, int indent, const char* name) const
{
    if (fp != NULL) {
        fprintf (fp, "%sDebugDump of VM_PatDataPerDataRatio (Name: %s)\n", BaseSharedObject::Indent(indent), name);
        fprintf (fp, "%sm_PatDataPerDataRatio.size() = %ld\n", BaseSharedObject::Indent(indent+1), m_PatDataPerDataRatio.size());
        int row1_index = 0;
        for (Vector3dIntConstIter iter1 = m_PatDataPerDataRatio.begin(); iter1 != m_PatDataPerDataRatio.end(); ++iter1, ++row1_index) {
            const Vector2dInt& PatDataForDataRatio = *iter1;
            // fprintf (fp, "%s[%d]: PatDataForDataRatio.size() = %d\n", BaseSharedObject::Indent(indent+1), row1_index, PatDataForDataRatio.size());
            int row2_index = 0;
            for (Vector2dIntConstIter iter2 = PatDataForDataRatio.begin(); iter2 != PatDataForDataRatio.end(); ++iter2, ++row2_index) {
                const Vector1dInt& PatDataForDataRatioPhase = *iter2;
                fprintf (fp, "%s[%d:%d]: PatDataForDataRatioPhase.size() = %ld { ", BaseSharedObject::Indent(indent+2), row1_index, row2_index, PatDataForDataRatioPhase.size());
                for (Vector1dIntConstIter iter3 = PatDataForDataRatioPhase.begin(); iter3 != PatDataForDataRatioPhase.end(); ++iter3) {
                    if (iter3 != PatDataForDataRatioPhase.begin()) {
                        fprintf (fp, ", ");
                    }
                    fprintf (fp, "%d", *iter3);
                }
                fprintf (fp, " }\n");
            }
        }
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Class EVP_PerSliceIdSupport definition
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

EVP_PerSliceIdSupport::
EVP_PerSliceIdSupport() :
    m_PerSliceIdSet(BASE_SHARED_SHMINFO, -1, 1, 0, 8, 0),
    m_IdUsageCount(BASE_SHARED_SHMINFO, 0, 8),
    m_LIdToGIdLookup(BASE_SHARED_SHMINFO, -1, 8)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

EVP_PerSliceIdSupport::
~EVP_PerSliceIdSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

void EVP_PerSliceIdSupport::
SetDataSliceIdSet(int data_ratio, const Vector1dInt& slice_ids)
{
    if (data_ratio >= 0) {
        int slice_ids_size = slice_ids.size();
        IntArray& m_slice_ids = m_PerSliceIdSet[data_ratio];
        m_slice_ids.PreSize(slice_ids_size);
        int* m_slice_id_array = m_slice_ids.GetArray();
        const int* slice_ids_array = slice_ids.data();
        memcpy(m_slice_id_array, slice_ids_array, sizeof(int)*slice_ids_size);
    }
}

// ---------------------------------------------------------------------------

const IntArray& EVP_PerSliceIdSupport::
GetDataSliceIdSet(int data_ratio) const
{
    if (data_ratio >= 0) {
        return (m_PerSliceIdSet[data_ratio]);
    }
    static IntArray emptyArray(BASE_SHARED_SHMINFO, -1);
    return (emptyArray);
}

// ---------------------------------------------------------------------------

void EVP_PerSliceIdSupport::
SetIdUsageCount(const Vector1dInt& id_usage)
{
    int id_usage_size = id_usage.size();
    m_IdUsageCount.PreSize(id_usage_size);
    int* m_id_usaeg_count_array = m_IdUsageCount.GetArray();
    const int* id_usage_array = id_usage.data();
    memcpy(m_id_usaeg_count_array, id_usage_array, sizeof(int)*id_usage_size);
}

// ---------------------------------------------------------------------------

const IntArray& EVP_PerSliceIdSupport::
GetIdUsageCount() const
{
    return (m_IdUsageCount);
}

// ---------------------------------------------------------------------------

void EVP_PerSliceIdSupport::
SetLocalToGlobalIdLookup(const Vector1dInt& l2g_id_lookup)
{
    int l2g_id_lookup_size = l2g_id_lookup.size();
    m_LIdToGIdLookup.PreSize(l2g_id_lookup_size);
    int* m_lidtogidlookup_array = m_LIdToGIdLookup.GetArray();
    const int* l2g_id_lookup_array = l2g_id_lookup.data();
    memcpy(m_lidtogidlookup_array, l2g_id_lookup_array, sizeof(int)*l2g_id_lookup_size);
}

// ---------------------------------------------------------------------------

const IntArray& EVP_PerSliceIdSupport::
GetLocalToGlobalIdLookup() const
{
    return (m_LIdToGIdLookup);
}

// ---------------------------------------------------------------------------

std::vector<unsigned int> EVP_PerSliceIdSupport::
GetDataRatiosUsage() const
{
    std::vector<unsigned int> DRUsageVector;
    int max_data_ratio = m_PerSliceIdSet.LargestDefined() + 1;
    for (int data_ratio = 0; data_ratio < max_data_ratio; ++data_ratio) {
        if (!m_PerSliceIdSet.IsNull(data_ratio)) {
            DRUsageVector.push_back(data_ratio);
        }
    }
    return (DRUsageVector);
}

// ---------------------------------------------------------------------------

bool EVP_PerSliceIdSupport::
HasDataRatioUsage(int data_ratio) const
{
    if ((data_ratio >= 0) && (data_ratio < m_PerSliceIdSet.GetSize())) {
        return (m_PerSliceIdSet.IsNull(data_ratio) ? false : true);
    }
    return (false);
}

// ---------------------------------------------------------------------------

int EVP_PerSliceIdSupport::
GetLocalId(int global_id) const
{
    return (m_LIdToGIdLookup.FindValue(global_id));
}

// ---------------------------------------------------------------------------

int EVP_PerSliceIdSupport::
GetGlobalId(int local_id) const
{
    int global_id = -1;
    if ((local_id >= 0) && (local_id < m_LIdToGIdLookup.GetSize())) {
        global_id = m_LIdToGIdLookup[local_id];
    }
    return (global_id);
}

// ---------------------------------------------------------------------------

int EVP_PerSliceIdSupport::
GetGlobalIdUsage(int global_id) const
{
    int global_id_usage = 0;
    int local_id = GetLocalId(global_id);
    if (local_id >= 0) {
        global_id_usage = m_IdUsageCount[local_id];
    }
    return (global_id_usage);
}

// ---------------------------------------------------------------------------
// Adds the global_id for the given data_ratio and returns local_id.
// Returns -1, if unable to add the global_id (e.g., data_ratio not valid).
// ---------------------------------------------------------------------------
int EVP_PerSliceIdSupport::
AddDataRatioId(int data_ratio, int global_id, int usage)
{
    if (data_ratio >= 0) {
        // Make sure the global_id is in LIdToGIdLookup
        int local_id = m_LIdToGIdLookup.FindValue(global_id);
        if (local_id == -1) {
            // New global id, add to the list and increment its usage count
            local_id = m_LIdToGIdLookup.StickIt(global_id);
            m_IdUsageCount[local_id] = usage;
        }
        else {
            // Already present in the list, increment its usage count
            m_IdUsageCount[local_id] += usage;
        }
        // Make sure the global_id is also added to the PerSliceIdSet
        IntArray& dataRatioIdSet = m_PerSliceIdSet[data_ratio];
        int drSetIndex = dataRatioIdSet.FindValue(global_id);
        if (drSetIndex == -1) {
            dataRatioIdSet.StickIt(global_id);
        }
        // Returns the local_id back
        return (local_id);
    }
    return (-1);
}

// ---------------------------------------------------------------------------
// Remvoes the global_id for the given data_ratio and returns local_id.
// Returns -1, if unable to remove the global_id (e.g., data_ratio not valid).
// ---------------------------------------------------------------------------
int EVP_PerSliceIdSupport::
RemoveDataRatioId(int data_ratio, int global_id, int usage)
{
    if (data_ratio >= 0 && global_id != -1)  {
        // Find the global_id is in LIdToGIdLookup
        int local_id = m_LIdToGIdLookup.FindValue(global_id);
        if (local_id == -1) {
            return (false);
        }
        else {
            // Reduce its usage count (if no longer used, remove it from te the PerSliceIdSet
            if (m_IdUsageCount[local_id] > 0) {
                m_IdUsageCount[local_id] -= usage;
                if (m_IdUsageCount[local_id] <= 0) {
                    // Last reference removed, hence remvoe it from the PerSliceIdSet
                    IntArray& dataRatioIdSet = m_PerSliceIdSet[data_ratio];
                    int drSetIndex = dataRatioIdSet.FindValue(global_id);
                    if (drSetIndex != -1) {
                        dataRatioIdSet.Squeeze(drSetIndex);
                    }
                    else {
                        return (false);
                    }
                }
            }
            else {
                return (false);
            }
        }
        return (true);
    }
    return (false);
}

// ---------------------------------------------------------------------------
// Changes the old_local_id with new_global_id for the given data_ratio.
// Returns -1, if unable to remove the old_local_id, or fails to add new_global_id (e.g., data_ratio not valid).
// Returns new_local_id, on success.
// ---------------------------------------------------------------------------
int EVP_PerSliceIdSupport::
ChangeDataRatioId(int data_ratio, int old_local_id, int new_global_id)
{
    int old_global_id = -1;
    if (old_local_id >= 0)
	old_global_id = m_LIdToGIdLookup[old_local_id];
    if (old_global_id != new_global_id) {
        // First remove the old_global_id
        if (RemoveDataRatioId(data_ratio, old_global_id, 1) == -1)
            return (-1);
        // Second add the new_global_id
        if (AddDataRatioId(data_ratio, new_global_id, 1) == -1)
            return (-1);
    }
    // Returns the local_id back
    return (GetLocalId(new_global_id));
}

// ---------------------------------------------------------------------------

void EVP_PerSliceIdSupport::
DebugDump(FILE* fp, int indent) const
{
    if (fp != NULL) {
        fprintf(fp, "%sDebugDump of EVP_PerSliceIdSupport (this=%p):\n", EV_NS(Indent(indent)), this);//32_to_64 porting
        int num_slices = m_PerSliceIdSet.LargestDefined() + 1;
        if (num_slices == 0) return;
        for (int si = 0; si < num_slices; ++si) {
            if (m_PerSliceIdSet.IsNull(si) == false) {
                const IntArray& sliceIdSet = m_PerSliceIdSet[si];
                int num_slice_data = sliceIdSet.LargestDefined() + 1;
                fprintf(fp, "%sUniqueIdSet [Data Ratio = %d] = { ", EV_NS(Indent(indent+1)), si);
                for (int sdi = 0; sdi < num_slice_data; ++sdi) {
                    if (sdi > 0) {
                        fprintf(fp, ", ");
                        if (sdi % 8 == 0) fprintf(fp, "\n%s ", EV_NS(Indent(indent+9)));
                    }
                    fprintf(fp, "%2d:0x%08x", sdi, sliceIdSet[sdi]);
                }
                fprintf(fp, " }\n");
            }
        }
        int num_ltog_count = m_LIdToGIdLookup.LargestDefined() + 1;
        if (num_ltog_count > 0) {
            fprintf(fp, "%sLtoGLookup = { ", EV_NS(Indent(indent+1)));
            for (int lgi = 0; lgi < num_ltog_count; ++lgi) {
                if (lgi > 0) {
                    fprintf(fp, ", ");
                    if (lgi % 8 == 0) fprintf(fp, "\n%s   ", EV_NS(Indent(indent+4)));
                }
                fprintf(fp, "%2d:0x%08x", lgi, m_LIdToGIdLookup[lgi]);
            }
            fprintf(fp, " }\n");
        }
        int num_usage_count = m_IdUsageCount.LargestDefined() + 1;
        if (num_usage_count > 0) {
            fprintf(fp, "%sUsage =      { ", EV_NS(Indent(indent+1)));
            for (int ui = 0; ui < num_usage_count; ++ui) {
                if (ui > 0) {
                    fprintf(fp, ", ");
                    if (ui % 8 == 0) fprintf(fp, "\n%s   ", EV_NS(Indent(indent+4)));
                }
                fprintf(fp, "%2d:%-10d", ui, m_IdUsageCount[ui]);
            }
            fprintf(fp, " }\n");
        }
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
