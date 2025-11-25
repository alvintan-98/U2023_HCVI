//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternGroupRuntime.cxx
// Created: May 01, 2000
// Description:
//

#include <PatternGroup.hxx>
#include <unistd.h>
#include <sys/stat.h>
#include <UTL_ModelInterface.h>
#include "TIPattern.hxx"


//----------------------------------------------------------------
// Default Constructor
//----------------------------------------------------------------
EVP_PatRefReqTable::
EVP_PatRefReqTable(EVP_ExecutionMode Mode):
  
  BaseSharedObject(),
  GCellIdList(),
  CachedData(NULL),
  GCellIdUsages(),
  PinDirtyList(BASE_SHARED_SHMINFO, FALSE),
  ObjectUsageCount(1),
  GwidList(BASE_SHARED_SHMINFO, -1, 5, 5),
  GwidListUsages(BASE_SHARED_SHMINFO, -1, 5, 5)
{
  all_bit_fields = 0;
  bit_field_parts.ExecMode = Mode;
  bit_field_parts.StepSize = 4;

  if (Cache)
    CreatePatRefReqCache();  // create the virtual memory cache structure.
}

//----------------------------------------------------------------
// Destructor
//----------------------------------------------------------------
EVP_PatRefReqTable::
~EVP_PatRefReqTable()
  
{
  // remove the shared memory used for the GCellIdList
  IntPtr *gcell_data_ptr = GCellIdList.dref();
  IntPtr *usage_data_ptr = GCellIdUsages.dref();
  if (gcell_data_ptr)
    {

      for (int pin_index = 0; pin_index < bit_field_parts.NumPins; pin_index++)
	{
	  gcell_data_ptr[pin_index].free();
	  if (usage_data_ptr)
	    usage_data_ptr[pin_index].free();
	}
      
      GCellIdList.free();
      GCellIdUsages.free();
    }

  RemoveCachedData();
}


//----------------------------------------------------------------
// Setup CachedData for this PatRefReqTable object.
//----------------------------------------------------------------
void EVP_PatRefReqTable::
CreatePatRefReqCache()
{
  // create the virtual memory cache struture.
  if (CachedData == NULL)
    {
      CachedData = new EVP_PatRefTableCache;
      CachedData->GCellIdList = NULL;
      CachedData->GCellIdUsage = NULL;
      CachedData->GCellIdListSize = NULL;
      CachedData->NumGCellIdsUsed = NULL;
    }
}

//----------------------------------------------------------------
// Clears the contents of the PatRefReqTable object. Makes it the
// same as if it were just newed.
//----------------------------------------------------------------
void EVP_PatRefReqTable::
ClearContents()
{
  // leave the object alone if it is being shared
  if (ObjectUsageCount > 1) 
    {
      ObjectUsageCount--;
      return;
    }
  
  // remove the shared memory used for the GCellIdList
  IntPtr *gcell_data_ptr = GCellIdList.dref();
  IntPtr *usage_data_ptr = GCellIdUsages.dref();


  for (int pin_index = 0; pin_index < bit_field_parts.NumPins; pin_index++)
    {
      gcell_data_ptr[pin_index].free();
      if (usage_data_ptr)
	usage_data_ptr[pin_index].free();
    }

  GCellIdList.free();
  GCellIdUsages.free();
  GCellIdList = IntPtrPtr ();
  GCellIdUsages = IntPtrPtr ();
  bit_field_parts.NumPins = 0;
  PinDirtyList.Zap();
  GwidList.Zap();
  GwidListUsages.Zap();
}


//-------------------------------------------------------------------------
// This method removes the virtual memory cache data for the PatRefReqTable 
// object. This method is called after a pattern has been compiled or translated.
//-------------------------------------------------------------------------
void EVP_PatRefReqTable::
RemoveCachedData()
{
  if (CachedData != NULL && CachedData->GCellIdList != NULL)
    {
      delete[] CachedData->GCellIdList;
      delete[] CachedData->GCellIdUsage;
      delete[] CachedData->GCellIdListSize;
      delete[] CachedData->NumGCellIdsUsed;
      delete CachedData;
    }

  CachedData = NULL;
}



//----------------------------------------------------------------
// Resize the list of GCellId usages or GCellids for a pin.
// The shmptr passed in is pointer to the existing array.
// The first element of the array is the current size of the
// array (number of elements of data that it contains). The return
// value is a pointer to the new array
//----------------------------------------------------------------
int* EVP_PatRefReqTable::
ResizeList(IntPtr& list_pointer, int new_size, int default_value)
{
  // Calculate the amount of memory needed based on the step size. NOTE the formula uses the creates space
  // for the number of data elements + the size integer.
  int required_size = (new_size  <= 0) ? 0 : (((int) ((new_size) / bit_field_parts.StepSize)) + 1) * bit_field_parts.StepSize;

  // Get a pointer to the array, to get the current size of the array
  int* array = list_pointer.dref();
  int old_size = (array != NULL) ? array[0] : 0;
  if (old_size < new_size)
    {
      // expand the array
      if (old_size > 0)
      	list_pointer.realloc((required_size +1)*sizeof(int), BASE_SHARED_SHMINFO);
      else
      	list_pointer.malloc((required_size +1)*sizeof(int), BASE_SHARED_SHMINFO);
      array = list_pointer.dref();
      // intialize the new data elements.
      array[0] =  required_size;
      
      int* data_elements = &(array[1]);
      for (int index = old_size; index < required_size; index++)
	data_elements[index] = default_value;
    }

  return array;
}

//----------------------------------------------------------------
// Resizes the array of shmptrs for the GCellIdList to the make
// the array be the specified size. The arrays that this array points
// to are arrays of integers, the first element of the array is
// the size of the array.
//----------------------------------------------------------------
void EVP_PatRefReqTable::
ChangeNumPinsGCellIdList (int new_size, int set_num_pins_value)
{
  int memory_required = new_size * sizeof(IntPtr);
  
  // create space for the shmptr (pointers per pin)
  if (new_size > bit_field_parts.NumPins) 
    {
      if (bit_field_parts.NumPins == 0) 
	{
	  GCellIdList.malloc (memory_required, BASE_SHARED_SHMINFO);
	  memset (reinterpret_cast<void*>(GCellIdList.dref ()), char (0), memory_required);

	  // create the GCell virtual memory Cache arrays
	  if (Cache && CachedData != NULL)
	    {
	      // create the cache arrays for the gcellids arrays per pin
	      // and the size and number of cells used per pin
	      CachedData->GCellIdList = new int*[new_size];
              memset (CachedData->GCellIdList, char (NULL), new_size * sizeof (int *));
	      CachedData->GCellIdListSize = new int[new_size];
              memset (CachedData->GCellIdListSize, char (0), new_size * sizeof (int));
	      CachedData->NumGCellIdsUsed = new int[new_size];
              memset (CachedData->NumGCellIdsUsed, char (0), new_size * sizeof (int));
	    }

	}
      else
	{
	GCellIdList.realloc (memory_required, BASE_SHARED_SHMINFO);
	int old_pins_size = bit_field_parts.NumPins * sizeof (IntPtr);
	memset (reinterpret_cast<void*>(&(GCellIdList.dref ())[bit_field_parts.NumPins]), char (0), memory_required - old_pins_size);
	if (Cache & CachedData != NULL)
	  {
	    // create the new virtual memory arrays (the array changed size)
	    int** new_gcellid_list = new int*[new_size];
	    int* new_gcellid_list_size = new int[new_size];
	    int* new_gcellid_max_used = new int[new_size];
	    
	    // copy the data from the orignal arrays
	    memcpy(new_gcellid_list, CachedData->GCellIdList, bit_field_parts.NumPins * sizeof(int*));
	    memset (&new_gcellid_list[bit_field_parts.NumPins], char (NULL), (new_size - bit_field_parts.NumPins) * sizeof (int *));
	    memcpy(new_gcellid_list_size, CachedData->GCellIdListSize, bit_field_parts.NumPins * sizeof(int));
	    memset (&new_gcellid_list_size[bit_field_parts.NumPins], char (0), (new_size - bit_field_parts.NumPins) * sizeof (int));
	    memcpy(new_gcellid_max_used, CachedData->NumGCellIdsUsed, bit_field_parts.NumPins * sizeof(int));
	    memset (&new_gcellid_max_used[bit_field_parts.NumPins], char (0), (new_size - bit_field_parts.NumPins) * sizeof (int));
	    
	    // remove the old data, and change the pointer to point to the new data.
	    delete CachedData->GCellIdList;
	    delete CachedData->GCellIdListSize;
	    delete CachedData->NumGCellIdsUsed;

	    CachedData->GCellIdList = new_gcellid_list;
	    CachedData->GCellIdListSize = new_gcellid_list_size;
	    CachedData->NumGCellIdsUsed = new_gcellid_max_used;
	  }
	}

      if (set_num_pins_value)
	bit_field_parts.NumPins = new_size;

    }
}

//----------------------------------------------------------------
// Resizes the array of shmptrs for the GCellIdUsages to the make
// the array be the specified size.
//----------------------------------------------------------------
void EVP_PatRefReqTable::
ChangeNumPinsGCellIdUsageList (int new_size)
{
  if (CellUsageCountsAvailable() == FALSE && bit_field_parts.NumPins > new_size)
    {
      // PatRefReqTable resized already but without usage counts. Now the usage
      // counts are being added, but with less pins than the original resize. 
      // Need to change size of usage count to all pins.
      new_size = bit_field_parts.NumPins;
    }

  int memory_required = new_size * sizeof(IntPtr);
  
  // create space for the shmptr (pointers per pin)
  if (new_size > bit_field_parts.NumPins || GCellIdUsages.IsNull()) 
    {
      if (bit_field_parts.NumPins == 0 || GCellIdUsages.IsNull()) 
	{
	  GCellIdUsages.malloc (memory_required, BASE_SHARED_SHMINFO);
	  memset (reinterpret_cast<void*>(GCellIdUsages.dref ()), char (0), memory_required);
	  // create the GCell virtual memory Cache arrays
	  if (Cache && CachedData != NULL)
	    {
	      // create the cache arrays for the gcell usages arrays per pin
	      // (The size and max used arrays are created by the method that
	      // modifies the Gellid data, ChangeNumPinsGCellIdList
	      CachedData->GCellIdUsage = new int*[new_size];
	      memset (CachedData->GCellIdUsage, char (NULL), new_size * sizeof (int *));
	    }

	}
      else
	{
	  GCellIdUsages.realloc (memory_required, BASE_SHARED_SHMINFO);
	  int old_pins_size = bit_field_parts.NumPins * sizeof (IntPtr);
	  memset (reinterpret_cast<void*>(&(GCellIdUsages.dref ())[bit_field_parts.NumPins]), char (0), memory_required - old_pins_size);

	  if (Cache && CachedData != NULL)
	    {
	      // create the new virtual memory arrays (the array changed size)
	      int** new_gcellid_usage_list = new int*[new_size];
	      
	      // copy the data from the orignal arrays
	      memcpy(new_gcellid_usage_list, CachedData->GCellIdUsage, bit_field_parts.NumPins * sizeof(int*));
	      memset (&new_gcellid_usage_list[bit_field_parts.NumPins], char (NULL), (new_size - bit_field_parts.NumPins) * sizeof (int *));
	      
	      // remove the old data, and change the pointer to point to the new data.
	      delete CachedData->GCellIdUsage;
	      
	      CachedData->GCellIdUsage = new_gcellid_usage_list;
	  }
	}
      
    }
}

//----------------------------------------------------------------
// Modifies the size of the GCellIdList for the
// specified pin to the new size;
//----------------------------------------------------------------
void EVP_PatRefReqTable::
PreSizeGCellIdList(int pin, int new_size)
{
  IntPtr *gcellids = GCellIdList.dref();
  ResizeList(gcellids[pin], new_size, -1);
}

//----------------------------------------------------------------
// Modifies the size of the GCellUsages for the
// specified pin to the new size;
//----------------------------------------------------------------
void EVP_PatRefReqTable::
PreSizeGCellUsageList(int pin, int new_size)
{
  IntPtr  *gcellid_usages = GCellIdUsages.dref();
  if (gcellid_usages != NULL)
    ResizeList(gcellid_usages[pin], new_size, 0);
}

//----------------------------------------------------------------
// Modifies the size of the GCellList and GCellUsages for the
// specified pin to the new size;
//----------------------------------------------------------------
void EVP_PatRefReqTable::
ResizeGCellLists(int pin, int new_size)
{
  IntPtr *gcellids = GCellIdList.dref();
  ResizeList(gcellids[pin], new_size, -1);
  
  IntPtr  *gcellid_usages = GCellIdUsages.dref();
  if (gcellid_usages != NULL)
    ResizeList(gcellid_usages[pin], new_size, 0);

  // update the virtual memory cache 
  if (Cache && CachedData != NULL)
    {
      // update the virtual memory cache for the gcellids for this pin
      int* array = (int*)gcellids[pin].dref();
      CachedData->GCellIdList[pin] = array;
      CachedData->GCellIdListSize[pin] = array[0];
      
      // update the virtual memory cache for the usages for this pin
      if (gcellid_usages)
	{
	  int* usage_array = (int*)gcellid_usages[pin].dref();
	  CachedData->GCellIdUsage[pin] = usage_array;
	}
    }

}


//----------------------------------------------------------------
// Allocate space for num_pins of data.
//----------------------------------------------------------------

void EVP_PatRefReqTable::
Initialize(int num_pins)
  
{
  // pre size each pin to one element
  ChangeNumPinsGCellIdList(num_pins);
  ChangeNumPinsGCellIdUsageList(num_pins);

  bit_field_parts.NumPins = num_pins;
  PinDirtyList.PreSize(num_pins/32 +1);
}

//----------------------------------------------------------------
// Allocate space for num_pins of data for the GCellId list
//----------------------------------------------------------------
void  EVP_PatRefReqTable::
InitializeGCellIds(int num_pins)
{
  // pre size each pin to one element
  ChangeNumPinsGCellIdList(num_pins, TRUE);
  bit_field_parts.NumPins = num_pins;
}

//----------------------------------------------------------------
// Allocate space for num_pins of data for the GCellUsageCount list
//----------------------------------------------------------------
void  EVP_PatRefReqTable::
InitializeUsageCounts()
{
  ChangeNumPinsGCellIdUsageList(bit_field_parts.NumPins);
  PinDirtyList.PreSize(bit_field_parts.NumPins/32 +1);
}



//----------------------------------------------------------------
// Allocate space for num_pins of data.
//----------------------------------------------------------------
void EVP_PatRefReqTable::
ChangeNumPins(int num_pins)
  
{

  // resize the GCellIdList and the GCellIdUsages arrays
  ChangeNumPinsGCellIdList(num_pins);
  ChangeNumPinsGCellIdUsageList(num_pins);


  int resize_dirty_list = FALSE;
  if (num_pins/32 +1 > bit_field_parts.NumPins/32 +1)
    resize_dirty_list = TRUE;

  if (num_pins > bit_field_parts.NumPins)
    bit_field_parts.NumPins = num_pins;

  // Resize the PinDirtyList
  if (resize_dirty_list)
    PinDirtyList[num_pins/32 +1] = 0;
}



//----------------------------------------------------------------
// Returns the number of GCelids that are currently used in the
// GCellIdList for the specified pin. The method gets the number
// used  by reading the shared memory object.
//----------------------------------------------------------------
int  EVP_PatRefReqTable::
GetNumGCellIdsUsedSM(int pin) const
{
  if (pin >= bit_field_parts.NumPins) return 0;

  IntPtr  *data_ptr = GCellIdList.dref();
  int* data = (int*)data_ptr[pin].dref();
  if (data == NULL) return 0;

  // start index at the last element in the array (element 0, contains
  // the size of the array)
  int index = data[0];
  while (index >= 1 && data[index] == -1)
    index --;
    
  return index;

}



//----------------------------------------------------------------
// Returns the number of GCelids that are currently used in the
// GCellIdList for the specified pin. The method gets the number
// used  by reading from if virtual memory cache if cache is TRUE
// otherwise it reads the shared memory object.
//----------------------------------------------------------------
int EVP_PatRefReqTable::
GetNumGCellIdsUsed(int pin) const
{
  int res = (Cache && CachedData != NULL) ? CachedData->NumGCellIdsUsed[pin] : GetNumGCellIdsUsedSM(pin);
  return res;
}


//-------------------------------------------------------------------------
// Access function to the CellId array given a pin. Returns the size of
// the cellid list from the shared memory object.
//-------------------------------------------------------------------------
int EVP_PatRefReqTable::
GetGCellIdListSizeSM (int pin) const

{
  if (pin >= bit_field_parts.NumPins) return 0;

  IntPtr  *data_ptr = GCellIdList.dref();
  int* data = (int*)data_ptr[pin].dref();
  if (data == NULL) return 0;

  return data[0];
}

//-------------------------------------------------------------------------
// Access function to the CellId array given a pin. Returns the size of
// the cellid list using the cache if Cache == TRUE, otherwise uses the
// shared memory object.
//-------------------------------------------------------------------------
#ifndef EVP_DO_PatRefReqTable_INLINES
int EVP_PatRefReqTable::GetGCellIdListSize (int pin) const{  return (Cache && CachedData != NULL) ? CachedData->GCellIdListSize[pin] : GetGCellIdListSizeSM(pin);}
#endif


//----------------------------------------------------------------
// Sets the contents of the GCellId and Usage arrays for the specified
// pin and index. The method sets the values using the shared memory
// object. The index passed in is in terms of the array position in
// including the array[0] = size, ie, for the first user element index
// == 1.
//----------------------------------------------------------------
void  EVP_PatRefReqTable::
SetGCellIdSM(int pin, int index, int value, int usage)
{
  IntPtr  *gcell_data_ptr = GCellIdList.dref();
  int* gcell_data = (int*)gcell_data_ptr[pin].dref();

  IntPtr  *gcell_usage_ptr =  GCellIdUsages.dref();
  int* gcell_usages = NULL;
  if (gcell_usage_ptr)
    gcell_usages = (int*)gcell_usage_ptr[pin].dref();

  // start index at the last element in the array (element 0, contains
  // the size of the array)
  int size = (gcell_data != NULL) ? gcell_data[0] : 0;
  if (index >= size)
    {
      ResizeGCellLists(pin, index+1);
      gcell_data = (int*)gcell_data_ptr[pin].dref();
      if (gcell_usage_ptr)
	gcell_usages = (int*)gcell_usage_ptr[pin].dref();
    }

  gcell_data[index] = value;

  if (gcell_usages)
    gcell_usages[index] = usage;

  if (Cache && CachedData != NULL)
    {
      // update the num gcells used virtual memory array
      if (index > CachedData->NumGCellIdsUsed[pin])
	CachedData->NumGCellIdsUsed[pin] = index;
    }
}

//----------------------------------------------------------------
// Sets the contents of the GCellId and Usage arrays for the specified
// pin and index. The method sets the values using the the virtual memory
// cache if Cache is TRUE and index < size, otherwise the shared memory
// object is used. (index is in terms of the gcell indexes and starts
// at 0).
//----------------------------------------------------------------
void  EVP_PatRefReqTable::
SetGCellId(int pin, int index, int value, int usage)
{
  if (Cache && CachedData != NULL && index < CachedData->GCellIdListSize[pin])
    {
      CachedData->GCellIdList[pin][index+1] = value;
      CachedData->GCellIdUsage[pin][index+1] = usage;
      if (index+1 > CachedData->NumGCellIdsUsed[pin])
	CachedData->NumGCellIdsUsed[pin] = index+1;
    }
  else
    SetGCellIdSM(pin, index+1, value, usage);
}


//----------------------------------------------------------------
// Increments the usage count for the specified index. This method
// usages the shared memory usage array to increment the usages.
//----------------------------------------------------------------
void  EVP_PatRefReqTable::
IncUsageCountSM(int pin, int array_index, int usage)
{

  IntPtr  *gcell_usage_ptr =  GCellIdUsages.dref();
  int* gcell_usages = NULL;
  if (gcell_usage_ptr)
    gcell_usages = (int*)gcell_usage_ptr[pin].dref();

  if (gcell_usages)
    gcell_usages[array_index] += usage;
}

//----------------------------------------------------------------
// Increments the usage count for the specified index. This method
// usages the shared memory usage array to increment the usages.
//----------------------------------------------------------------
#ifndef EVP_DO_PatRefReqTable_INLINES
void  EVP_PatRefReqTable::IncUsageCount(int pin, int index, int usage)
{ if (Cache && CachedData != NULL) CachedData->GCellIdUsage[pin][index+1] += usage; else IncUsageCountSM(pin, index+1, usage);}
#endif

//----------------------------------------------------------------
// Returns the number of pins of data that are contained in this
// table.
// ----------------------------------------------------------------
#ifndef EVP_DO_PatRefReqTable_INLINES
int EVP_PatRefReqTable::GetNumPins() const {  return bit_field_parts.NumPins; }
#endif


//----------------------------------------------------------------
// Returns a pointer to the list of Cellids used by the specified
// pin. This is used by the Pattern Sequence and DNT_PatternLV objects.
//----------------------------------------------------------------
int* EVP_PatRefReqTable::
GetGCellIDListSM (int pin) const
  
{
  if (pin >= bit_field_parts.NumPins) return NULL;

  IntPtr  *list_ptr =  GCellIdList.dref();
  int* array = (int*)list_ptr[pin].dref();
  if (array == NULL) return NULL;

  return &array[1];
}


//----------------------------------------------------------------
// Returns a pointer to the list of Cellids used by the specified
// pin. This is used by the Pattern Sequence and PatternLV objects.
// This version reads the list from cache if Cache is TRUE, otherwise
// it uses the shared memory object.
//----------------------------------------------------------------int* EVP_PatRefReqTable::
#ifndef EVP_DO_PatRefReqTable_INLINES
int* EVP_PatRefReqTable::GetGCellIDList (int pin) const { return  (Cache && CachedData != NULL) ? &(CachedData->GCellIdList[pin][1]) :GetGCellIDListSM(pin);}
#endif

//----------------------------------------------------------------
// Returns a pointer to the list of usage counts for the Cellids 
// used by the specified pin.
//----------------------------------------------------------------
int* EVP_PatRefReqTable::
GetGCellUsageListSM (int pin) const
  
{

  if (pin >= bit_field_parts.NumPins) return NULL;

  IntPtr  *list_ptr = GCellIdUsages.dref();
  int* array = NULL;
  if (list_ptr)
    array = (int*)list_ptr[pin].dref();

  if (array == NULL) return NULL;

  return &array[1];
}

//----------------------------------------------------------------
// Returns a pointer to the list of usage counts for the Cellids 
// used by the specified pin.
//----------------------------------------------------------------
#ifndef EVP_DO_PatRefReqTable_INLINES
int* EVP_PatRefReqTable::GetGCellUsageList (int pin) const { return (Cache && CachedData != NULL) ? &(CachedData->GCellIdUsage[pin][1]) : GetGCellUsageListSM(pin); }
#endif

//----------------------------------------------------------------
// compresses the GCellList and GCellUsages  for the specified
// pin.
//----------------------------------------------------------------
void EVP_PatRefReqTable::
SqueezeGCellList(int pin, int index)
{
  int gcell_list_size = GetGCellIdListSize(pin);
  int* gcell_list = GetGCellIDList(pin);
  if (index < gcell_list_size)
    {
      int* gcell_usages = GetGCellUsageList(pin);

      for (int list_index = index; list_index < gcell_list_size -1; list_index++)
	{
	  gcell_list[list_index] = gcell_list[list_index+1];
	  if (gcell_usages)
	    gcell_usages[list_index] = gcell_usages[list_index+1];
	}

      gcell_list[gcell_list_size-1] = -1;

      if (gcell_usages)
	gcell_usages[gcell_list_size -1] = 0;

      if (Cache && CachedData != NULL)
	CachedData->NumGCellIdsUsed[pin] -= 1;
    }
}


//----------------------------------------------------------------
// Compare routine used with bsearch
//----------------------------------------------------------------
extern "C" 
{
int EVP_IntCompare (const void *ref, const void *to)
{
    return (*(int*)ref) - (*(int*)to);
}
}





// This pointer is used by the Sort compare routine because non member functions
// cannot access the class data.
//
static EVP_PatRefReqTable* PatRefReqTablePtr = NULL;
static int PatRefReqTableCurrentPin = -1;

static int *PatRefReqTableData = NULL;

extern "C"
{
int EVP_CellidCompare( const void *i1, const void* i2)
{
//  int* cellids = PatRefReqTablePtr->GetGCellIDList(PatRefReqTableCurrentPin);
//  return (cellids[*(int*)i1] - cellids[*(int*)i2]);
    return (PatRefReqTableData[*(int*)i1] - PatRefReqTableData[*(int*)i2]);
}
}

//----------------------------------------------------------------
// Sorts the contents of the object (Cellids and Usages) by the 
// Cellid value.
//----------------------------------------------------------------
#include <alloca.h>

void EVP_PatRefReqTable::
Sort(int pin)

{
  
    int num_ids = GetNumGCellIdsUsed(pin);
    if (num_ids <=1) return;

    int usage_counts_enabled = (GCellIdUsages.IsNull() == FALSE);

    int* sorted_indexes = (int *) alloca (num_ids * sizeof (int));
    PatRefReqTablePtr =this;
    PatRefReqTableCurrentPin = pin;
    PatRefReqTableData = GetGCellIDList(pin);

    // setup an array of indexes, this is what will actually be modified by 
    // qsort. This array is then used to modify the contents of the Cellids and
    // usages.
    int index = 0;
    for (index = 0; index < num_ids; index++) sorted_indexes[index] = index;
    if (PatRefReqTableData != NULL)
    	qsort(sorted_indexes, num_ids, sizeof(int), EVP_CellidCompare);

    // create a temporary array for the Cellids and the Usage counts
    int* temp_cellids = (int *) alloca (num_ids * sizeof (int));

    int* temp_usages = NULL;
    int* usages = NULL;
    if (usage_counts_enabled)
      {
	temp_usages = (int *) alloca (num_ids * sizeof (int));
	// get pointer to the usages
	usages = GetGCellUsageList(pin);
	// sort the Usages, start by copying the old values into the temp array
	memcpy (temp_usages, usages, sizeof(int)* num_ids);
      }

    // get pointer to the cellids
    int* cellids = GetGCellIDList(pin);
    
    // sort the Celids and Usages, start by copying the old values into the temp array
    memcpy (temp_cellids, cellids, sizeof(int)* num_ids);

    // modify the contents of the cellid and usage arrays
    for (index = 0; index < num_ids; index++)
      {
	cellids[index] = temp_cellids[sorted_indexes[index]]; 
	if (usage_counts_enabled)
	  usages[index] = temp_usages[sorted_indexes[index]]; 
      }
}


//----------------------------------------------------------------
// Returns the location in the list that contains the specified 
// cell id. If the cell_id is not found in the list -1 will be
// returned.
//----------------------------------------------------------------
int  EVP_PatRefReqTable::
FindGCellID(int pin, int cell_id) const
{
  int index = -1;
  int num_ids = GetNumGCellIdsUsed(pin);
  if (num_ids == 0) 
    return index;
  int* ids = GetGCellIDList(pin);
  
  if (num_ids > 1)
    {
      void *pntr = bsearch ((char *) &cell_id, (char *)ids, num_ids, sizeof (int), EVP_IntCompare);
      if (pntr != NULL)
	index = ((char *) pntr - (char *) ids) / sizeof (int);
    }
  else
    if (ids[0] == cell_id)
      index = 0;

  return index;
}


//##############################################
//----------------------------------------------------------------
// Add the specified cell id to the list of pattern reference 
// requirements for the specified pin. It the cell
// already exist the usage count for it will be incremented.
//----------------------------------------------------------------
int EVP_PatRefReqTable::
AddGCellID (int pin, int cell_id, int usage)
  
{
  if (pin >= bit_field_parts.NumPins)
    ChangeNumPins(pin+1);

  int cell_index = FindGCellID(pin, cell_id);

  // cell not found, add it to the list
  if (cell_index == -1)
    {
      // get the location for the new cell id.
      int old_num_ids = GetNumGCellIdsUsed(pin);

      // add the new cell_id and usage counts
      SetGCellId(pin, old_num_ids, cell_id, usage);

      // check to see if the ids need to be sorted.
      if (old_num_ids > 0)
	{
	  int last_id = -1;
	  int* ids = GetGCellIDList(pin);
	  last_id = ids[old_num_ids -1];
	  int* usage_counts = GetGCellUsageList(pin);
	  
	  // make sure all the ids are in order (sorted)
	  if (cell_id < last_id)
	    {
	      int cindex = 0;
	      for (cindex = 0; cindex < old_num_ids; cindex++)
		if (ids[cindex] > cell_id)
		  break;

	      for (int bindex = old_num_ids; bindex > cindex; bindex--)
		{
		  ids[bindex] = ids[bindex-1];
		  if (usage_counts)
		    usage_counts[bindex] = usage_counts[bindex-1];
		}
		
	      ids[cindex] = cell_id;
	      if (usage_counts)
		usage_counts[cindex] = usage;
	    }
	}
    }
  else
    IncUsageCount(pin, cell_index, usage);

  return cell_index;
}


//##############################################
//----------------------------------------------------------------
// Decrements the usage count for the cell_id in the Pattern 
// Reference Requirements for the specified pin. If
// the usage count is 0, the cell will be removed from the 
// requirements list. Returns the usage count of the cell (0 if
// it was removed).
//----------------------------------------------------------------
int EVP_PatRefReqTable::
RemoveGCellID (int pin, int cell_id, int& removed_reqdata, int rm_usage)
  
{
  if (pin >= bit_field_parts.NumPins) 
    return 0;

  removed_reqdata = FALSE;
  int index = FindGCellID(pin, cell_id);
  if (index == -1) return 0;

  int* usage_counts = GetGCellUsageList(pin);
  if (usage_counts)
    usage_counts[index] -= rm_usage;
  int usage = 1;
  if (usage_counts)
    {
      usage = usage_counts[index];
      if (usage <=  0)
	SqueezeGCellList(pin, index);
      
      if (usage == 0 && GetNumGCellIdsUsed(pin) == 0)
	removed_reqdata = TRUE;
    }

  return usage;
}



//----------------------------------------------------------------
// Sets the dirty flag for the specified pin.
//----------------------------------------------------------------
void EVP_PatRefReqTable::
SetPinDirty(int pin, int value_on)
{
  int word = pin >> 0x05;                     // number divided by 132 = word that contains the pin
  unsigned int mask = 0x80000000 >> (pin&0x1f);   // create pin mask (8000 shifted right number mod 32
  if (value_on)    
    PinDirtyList[word] |= mask;
  else
    PinDirtyList[word] &= ~mask;
}



//----------------------------------------------------------------
// Returns TRUE the the contents of the pin is dirty (a cell has
// been added to the pin or a cell has been removed from the pin).
// Returns FALSE otherwise.
//----------------------------------------------------------------
int EVP_PatRefReqTable::
PinDirty(int pin) const
{ 

  if (pin >= bit_field_parts.NumPins) return FALSE;

  int word = pin >> 0x005;  // pin divided by 32
  unsigned int mask = 0x80000000 >> (pin&0x1f);    // set the dirty mask to and with the int
  return ((PinDirtyList[word] & mask) != 0);
}


//-------------------------------------------------------------------------
// Displays the contents of this object
//-------------------------------------------------------------------------
void EVP_PatRefReqTable::
DebugDump(FILE* fout, int indent) const
  
{


  fprintf (fout, "%sDebugDump of EVP_PatRefReqTable, SharedUsage = %d, NumPins = %d\n", EV_NS(BaseSharedObject::Indent(indent)), ObjectUsageCount, bit_field_parts.NumPins);
  int cache_enabled = TRUE;
  EVP_IDLookupTable* lookup =  EVP_GCellID::GetGCellTableTestProg();
   if (lookup != NULL && lookup->CacheEnabled() == FALSE)
     cache_enabled = FALSE;

  int usage_counts_available = CellUsageCountsAvailable();

  for (int pin = 0; pin < bit_field_parts.NumPins; pin++)
    {
      int num_cellids = GetNumGCellIdsUsedSM(pin);
      int gcell_list_size =  GetGCellIdListSizeSM(pin);
      int num_reallocs = gcell_list_size/bit_field_parts.StepSize;

      fprintf (fout, "%spin[%d] contains %d GCellIds, Dirty = %d, Realloced %d times\n", EV_NS(BaseSharedObject::Indent(indent+1)), 
	       pin, num_cellids, PinDirty(pin), num_reallocs); 

      int* gcell_list = GetGCellIDListSM(pin);
      int* gcell_usage = NULL;
      if (usage_counts_available)
	gcell_usage = GetGCellUsageListSM(pin);

      for (int ix = 0; ix < num_cellids; ix++)
	{
	  int gcellid = gcell_list[ix];
	  int usage = 1;
	  if (usage_counts_available && gcell_usage != NULL)
	    usage = gcell_usage[ix];

	  EVP_GCellID gcell_id(gcellid);
	  fprintf(fout, "%sGCellid[%d] = %d, usage = %d \n", EV_NS(BaseSharedObject::Indent(indent+2)), ix, gcell_id.GetIdIndex(),usage);
	  if (cache_enabled == FALSE)
	    gcell_id.DebugDump(fout, indent+3, pin);
	}
    }
    fprintf(fout, "\n%sGwid List: \n", EV_NS(BaseSharedObject::Indent(indent+1)));
    int* gwids = GetGwidArray();
    int size = GetGwidListSize();
    int* gwid_usages = GetGwidUsagesArray();
    for (int j=0; j < size; j++) {
       fprintf(fout, "%sLocal GwidList[%d] = %d, usage = %d \n", EV_NS(BaseSharedObject::Indent(indent+2)), j, gwids[j], gwid_usages[j]);
    }

  fprintf(fout, "\n");

}

//-------------------------------------------------------------------------------------------------------
// Initialize the pattern group object for reading cell data from the .epf
// file. This method resizes the CellTable, and CellIdLookup data members 
// of the pattern group to prepare it to add cells from the .epf file.
//-------------------------------------------------------------------------------------------------------
void EVP_PatternGroup::
Initialize(int num_pins, EVP_TimesetLookupType ltsa_type)
{
  Cells.Initialize(num_pins, ltsa_type);
  CellIdLookup.PreSize(num_pins-1, 0);

  // Get the largest AliasMapId used  this will be the AliasTableSize used by the pattern group
  int numAliasMaps = TR_GetNumOfNames(EV_ALIAS_MAP);
  std::vector<UNO_AliasMap*> aliasMaps;
  aliasMaps.resize(numAliasMaps);
  int num_aliasmapobjs = EV_GetObjectPtrList((BaseSymbol**)aliasMaps.data(), numAliasMaps, EV_ALIAS_MAP);
  int largestId = -1;
  for (int index = 0; index < num_aliasmapobjs; index++) {
      int maxAliasId = aliasMaps[index]->GetLargestAliasId()+1;
      if (maxAliasId > AliasTableSize)
	  AliasTableSize = maxAliasId;
  }
}


/****************************************************************************/
/*                                                                          */
/****************************************************************************/

static void evp_CopyArray(ShmStringArray &arr, const ShmStringArray &ot)
{
	int num = ot.LargestDefined() + 1;
	if (num > 0) {
		arr.PreSize(num - 1);
		for (int ii = 0; ii < num; ii++)
			arr.Submit(ii, ot.Get(ii));
	}
}

static bool evp_CheckArray(ShmStringArray &arr, const ShmStringArray &ot)
{
	int num = arr.LargestDefined() + 1;
	if (ot.LargestDefined() != (num -1))
		return false;
	for (int ii = 0; ii < num; ii++) {
		const char *str = arr.Get(ii);
		const char *ostr = ot.Get(ii);
		if ((str == NULL) || (ostr == NULL))
			if (str != ostr)
				return false;
		if ((str != NULL) && (strcmp(str, ostr) != 0))
			return false;
	}
	return true;
}

static void evp_CopyArray(IntArray &arr, const IntArray &ot)
{
	int num = ot.LargestDefined() + 1;
	if (num > 0) {
		arr.PreSize(num - 1);
		memcpy(arr.GetArray(), ot.GetArray(), num * sizeof(int));
	}
}

static bool evp_CheckArray(IntArray &arr, const IntArray &ot)
{
	int num = arr.LargestDefined() + 1;
	if (ot.LargestDefined() != (num -1))
		return false;
	for (int ii = 0; ii < num; ii++)
		if (arr[ii] != ot[ii])
			return false;
	return true;
}

int EVP_PatternGroup::
AddDependent (const PatternLVPtr &load_var)
{
	int status = 0;
	int domain_index = GetDomainIndex(load_var->GetDomainId());
	if (domain_index < 0) return false;

	if (load_var->GetPatternType().GetDataRatio() == EVP_ExecuteSource) {
		EVP_PinAliasMapSupportData* alias_map_data = load_var->GetPinAliasMapSupportData();
		if (alias_map_data == NULL) {
			// UDIG Help, need to create error message for this problem
			return -1;
		}

		PerPinAliasMap& pattern_alias_map = alias_map_data->GetPerPinAliasMap();

		// We need to update AliasMaps as well if the number of pins are different.
		if (AliasMaps.GetNumPins() == 0) {

		    AliasMaps = pattern_alias_map;
		    int defaultAliasMapId = pattern_alias_map.GetDefaultAliasMapId();
		    AliasMaps.SetDefaultAliasMap(defaultAliasMapId, domain_index);
		} else if (AliasMaps.MergeAliasMaps(pattern_alias_map, domain_index, GetName()) == false) {
			return -1;
		}
	
		EVO_TIPattern *tipat = load_var->GetParentObj();
		if (tipat != NULL) {
			int ii;
			ShmStringArray &domain_names = *(tipat->GetDomainNames());
			IntArray &domain_ratios = *(tipat->GetDomainRatios());
			ShmStringArray &domain_group_names = *(tipat->GetDomainGroupNames());
			IntArray &period_ratios = *(tipat->GetPeriodRatios());
			Int2dArray &dgd_indexes = *(tipat->GetDomainGroupDomainIndexes());
			if (DomainNames.LargestDefined() < 0) {		// Transfer Domain information from TIPattern
				if (domain_names.LargestDefined() >= 0) {
					evp_CopyArray(DomainNames, domain_names);
					evp_CopyArray(DomainRatios, domain_ratios);
					evp_CopyArray(DomainGroupNames, domain_group_names);
					evp_CopyArray(DomainGroupPeriodRatios, period_ratios);
					int num = dgd_indexes.LargestDefined() + 1;
					if (num > 0) {
						(void)DomainGroupDomainIndexes[num - 1];
						for (ii = 0; ii < num; ii++)
							evp_CopyArray(DomainGroupDomainIndexes[ii], dgd_indexes[ii]);
					}
				}
			}
			else {							// Validate compatible Domain information
				if (evp_CheckArray(DomainNames, domain_names) == false)
					return -2;
				if (evp_CheckArray(DomainRatios, domain_ratios) == false)
					return -2;
				if (evp_CheckArray(DomainGroupNames, domain_group_names) == false)
					return -2;
				if (evp_CheckArray(DomainGroupPeriodRatios, period_ratios) == false)
					return -2;
                                // SPR 155394
				//bool is_good = true;
				int num = DomainGroupDomainIndexes.LargestDefined() + 1;
				if (dgd_indexes.LargestDefined() != (num - 1))
					return -2;
				for (ii = 0; ii < num; ii++)
					if (evp_CheckArray(DomainGroupDomainIndexes[ii], dgd_indexes[ii]) == false)
						return -2;
			}
		}
	}

	int num_dependents = DependentLVs.LargestDefined() +1;
	PatternLVPtr* cached_ptrs =  DependentLVs.GetArray();
	for (int count = 0; count < num_dependents; count++) {
		if (cached_ptrs[count] == load_var || cached_ptrs[count].IsNull()) {
			if (cached_ptrs[count].IsNull())
				// reuse a id that was previously removed
				DependentLVs[count] = load_var;

			return count;
		}
	}

	DependentLVs[num_dependents] = load_var;

	return num_dependents;
}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int EVP_PatternGroup::
RemoveDependent (const PatternLVPtr &load_var)
    
{
  int num_dependents = DependentLVs.LargestDefined() +1;
  for (int count = 0; count < num_dependents; count++)
    if (DependentLVs[count] == load_var) 
      {
	DependentLVs.Zap(count);
	if (DependentLVs.LargestDefined() < 0) {
		int ii;
		int num = DomainNames.LargestDefined() + 1;
		for (ii = 0; ii < num; ii++)
			DomainNames.Clear(ii);
		num = DomainGroupNames.LargestDefined() + 1;
		for (ii = 0; ii < num; ii++)
			DomainGroupNames.Clear(ii);
		DomainRatios.Zap();
		DomainGroupPeriodRatios.Zap();
		DomainGroupDomainIndexes.Zap();
	}
	return num_dependents -1;
      }

  return num_dependents;
}


/****************************************************************************/
/* Wrapper function to call tester specific version of SetAncChange         */
/****************************************************************************/
void EVP_PatternGroup::
SetAncChange__vtl(BaseStatusObj* descendent, const EVO_Status &des_status, EVO_StatusData *des_data)
 
{
  if (des_status.IsChangeBitSet(EVO_Status::ChangedSubObj)) 
    {
      if (descendent->GetType() == EV_ALIAS_MAP) 
	{
	  if  (des_data->GetType() == EVO_StatusData::SubObjChange)
	    {
	      // process aliasmap object changing from NullSymbol to actual object (not required at this time)
	    }
	  else if (des_data->GetType() == EVO_StatusData::AliasMapStatusData)
	    {
                // AliasMap has changed.
	    }
	}

      //incremental updating based on info from waveform table
      if (des_data->GetType() == EVO_StatusData::WFTableStatusData) 
	{
	}
    }
}


/****************************************************************************/
/*                                                                          */
/****************************************************************************/
void EVP_PatternGroup::
DebugDump__vtl (FILE* file, unsigned int indent, const char* selector) const

{
  EV_PWTBase::DebugDump__vtl(file, indent);
  fprintf (file, "\n");
  EVP_PatternGroup* const non_const_ptr = (EVP_PatternGroup* const)this;
  //EV_Pgid Pins = GetUserPins();
  
  fprintf (file, "%sDebugDump of EVP_PatternGroup object, selector = %s \n", EV_NS(Indent(indent)), EV_NS(selector));
  fprintf (file, "%sName = %s \n", EV_NS(Indent(indent+1)), EV_NS(GetName()));
  fprintf (file, "%sPins in pattern group: \n", EV_NS(Indent(indent+1)));

  UserPins.DebugDump(file, indent+1);
  fprintf (file, "\n");
  int index= 0;
  fprintf (file, "%sTester Type = %s: \n", EV_NS(Indent(indent+1)), EV_NS(EVP_TesterTypeName(PatternLV::GetTesterTypeBuild ())));
  fprintf (file, "%sHeaders used in pattern group: \n", EV_NS(Indent(indent+1)));
  int nheaders = (*non_const_ptr).GetNumHeaders ();
  for (index = 0; index < nheaders; index++)
    {
      EVO_SignalHeader *hdr = (*non_const_ptr).Headers[index].GetHeader();
      if (hdr != NULL)
         fprintf (file, "%sHeaders[%d] = %s (%d) \n", EV_NS(Indent(indent+2)), index,  
	       EV_NS(hdr->GetName()), (int)(*non_const_ptr).Headers[index]);
    }
  fprintf (file, "\n");


  int num_aliasmap_pins = AliasMaps.GetNumPins();
  int* rawids = AliasMaps.GetPerPinRawIds();
  fprintf (file, "\n"); 
  fprintf (file, "\n%sDumping PerPinAliasMap, num_pins = %d \n",EV_NS(Indent (indent+1)), num_aliasmap_pins );
  for (int am_pin = 0; am_pin < num_aliasmap_pins; am_pin++) {
      const UNO_AliasMap* alias_map = GetAliasMap(am_pin);
      int alias_mapid = -1;
      int raw_id = rawids[am_pin];
      if (alias_map != NULL) {
	  alias_mapid = alias_map->GetId();
      }
      fprintf (file, "%sRawId[%d] = %d, ResolvedAliasMap[%d] = %s (%d)\n", EV_NS(Indent (indent+1)), am_pin, raw_id, am_pin,
	      EV_NS(alias_map->GetName()), alias_mapid);  //SPR 161389
  }
  fprintf (file, "\n");
  //  AliasMaps.DebugDump(file, indent+1, selector);


  fprintf (file, "\n%sDumping WFTRefTable \n",EV_NS(Indent (indent+1)) );
  int num_wftrefs = EV_CURTP->Stage2()->GetWFTNameLookup().IndexAllocated();
  for (int wftrefid = 0; wftrefid < num_wftrefs; wftrefid++)
    fprintf (file, "%sWFTRef[%d] = %s \n", EV_NS(Indent (indent+2)), wftrefid, 
	     EV_NS(EV_CURTP->Stage2()->GetWFTNameLookup().GetName(wftrefid)));
    

  fprintf (file, "\n%sDumping VectorIDs \n",EV_NS(Indent (indent+1)) );

    {
	  fprintf (file, "%sDumping VectorIDs \n", EV_NS(Indent (indent+2)));
	  EVP_IDLookupTable& vectorids = EV_CURTP->Stage2()->GetVectorIDTable();
	  int num_vector_ids = vectorids.GetNumberOfIds();
	  for (int lvid = 0; lvid < num_vector_ids; lvid++)
	    {
	      fprintf (file, "%sVectorID[%d]\n", EV_NS(Indent (indent+3)), lvid);
	      EVP_VectorID vectorid(lvid, EVP_ID_VectorID);
	      vectorid.DebugDump(file, indent+4);
	    }
    }
  fprintf (file, "\n");



  fprintf (file, "\n%sDumping CellTable \n",EV_NS(Indent (indent+1)) );
  Cells.DebugDump(file, indent+2);
  fprintf (file, "\n");


  if (Cache)
    fprintf (file, "%sCache Enabled for PatternGroup\n", EV_NS(Indent(indent +2)));
  else
    fprintf (file, "%sCache Disabled for PatternGroup\n", EV_NS(Indent(indent +2)));

  fprintf (file, "%sNumDigitalSlices: %d\n", EV_NS(Indent(indent +1)), NumDigitalSlices);
  int numUserPins = 0;
  int *userPinsArray = UserPins.GetPinList(numUserPins);
  fprintf (file, "%sNumUserPins: %d\n", EV_NS(Indent(indent +1)), numUserPins);
  for (int pin_index = 0; pin_index < numUserPins; ++pin_index) {
      fprintf (file, "%s[%2d]: Pgid=%3d, PinToSliceInfo=0x%08x\n", EV_NS(Indent(indent +2)), pin_index, userPinsArray[pin_index], PinToSliceInfo[userPinsArray[pin_index]]);
  }

  fprintf (file, "\n");

#if defined(PHASE_EXEC_LIB)
  int cpgid = (int)MyCpgid;
  UTL_PatternTask(UTL_DebugDumpTimesetLookup, cpgid, indent);
#endif

}

//----------------------------------------------------------------
// 
//----------------------------------------------------------------

int EVP_PatRefReqTable::
DecrementGwidUsage(int gwid, int &usage_cnt)
{	
   int found = GwidList.FindValue(gwid);
   if (found >= 0) {
      usage_cnt = --(GwidListUsages[found]);

    //For the moment leave the list alone when the GWID usage goes to 0
    //since the local to global vector_id table doesn't clean its list up and 
    //will still reference old gwids. This code is working so I'll leave it for now.
      if (usage_cnt == 0) {
         // Remove list element and consolidate so the lists are contiguous
         int last_element = GwidList.LargestDefined();
         for (int i = found; i < last_element; i++) {
             GwidList[i] = GwidList[i+1];
             GwidListUsages[i] = GwidListUsages[i+1];
         }
         // Set last element to default value again.
         GwidList[last_element] = GwidListUsages[last_element] = -1;
      }
      return found;
   }
   else {
      return -1;
   }
}
//----------------------------------------------------------------
// This method is used with AddGwidToList typically.  The method 
// AddGwidToList either sets the usage to 1 or bumps it when we add
// to the list.  The user should pass in a value 1 less than the 
// usage count if you've called that method prior to this one 
// because you are starting with a usage count of 1 not zero.
//----------------------------------------------------------------
void EVP_PatRefReqTable::
MergeGwidIdUsages(int index, int usage_count)
{	
   if (GwidListUsages[index] == -1){
      GwidListUsages[index] = usage_count;
   }
   else {
      GwidListUsages[index] += usage_count;
   }
   int *array = GwidListUsages.GetArray();
}


//----------------------------------------------------------------
// Add a global GWID to the array but only once.  Bump the usage 
// everytime we want to add it to the list.  If it is new
// then initialize the usage list value to 1 for that element.
// Sometimes we know where we we want to add it to the list.
// Variable pos returns the position where the gwid was added in the list.
// Method returns -1 if gwid not found in list and had to be added.
// There are times we want the usage count bumped and others where
// we want it to be left alone so manageUsage allows for this.
//----------------------------------------------------------------
int EVP_PatRefReqTable::
AddGwidToList(int gwid_id, int &pos, int index, bool manageUsage)
{
   pos = index;
   int found = -1;
   // Have we specified where to add it to the list?
   if (pos != -1) {
      GwidList[pos] = gwid_id;
      GwidListUsages[pos] = 1;
      found = pos;
   }
   // Don't know anything about the list.
   else {
      found = GwidList.FindValue(gwid_id);
      if (found >= 0) {
         if (manageUsage) GwidListUsages[found]++;
         pos = found;
      }
      else {
         int loc = GwidList.LargestDefined()+1;
         GwidList[loc] = gwid_id;
         if (manageUsage) GwidListUsages[loc] = 1;
         pos = loc;
      }
   }
   return found;
}


//==============================================================================================================
//==============================================================================================================
// NOTE: The following methods are used to support reading the old style binaries. These methods
//       will be removed after one release (the first release will support the old binarys and
//       and the new binaries, by default the new binaries will be used (an environment variable 
//       will support switching from new to old binaries).
//==============================================================================================================
//==============================================================================================================




//-------------------------------------------------------------------------------------
// Returns an int that is a bit field of the sites used for the specified mode_index.
// If Site 1 is used bit 1 will be set, etc.
//-------------------------------------------------------------------------------------
#ifndef EVP_DO_PatternGroup_INLINES
int EVP_PatternGroup::GetSiteList (int pin, int mode_index) const { return Cells.GetSiteList(pin, mode_index); }
#endif



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:










