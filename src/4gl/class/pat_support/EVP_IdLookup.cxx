//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: EVP_IdLookup.cxx
// Created: Aug 11, 1997
// Description:
//

#ifndef EVP_IDLOOKUP_HXX
#include <EVP_IdLookup.hxx>
#endif

#ifndef TR_TYPEDEFS
#endif 

#ifndef _MEMORY_H
#include <memory.h>
#endif

#define BIGPRIME 3355493

#if defined (STAND_ALONE)
EVP_BaseID EVP_NullBaseID;
#endif // #if defined (STAND_ALONE)


//==============================================================================
//  This is the base class for a unique integer id which represents an array of byte
//  Data (or two integers). A number of methods are provied to access data that 
//  is represented by this id.  The object can be used in two modes: in data array 
//  mode, the  Id represents an array of bytes; in two integer mode, the object 
//  represents two integers. The modes can not be mixed within the same 
//  EVP_IDLookupTable, that is a EVP_LookupTable can contain arrays of bytes or
//  two integers, not both.
//==============================================================================

// ---------------------------------------------------------------------------
// Default EVP_BaseID constructor (create invalid EVP_BaseID)
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_BaseID_INLINES
EVP_BaseID::EVP_BaseID(): ID(EVP_ID_Invalid) {}
#endif

// ---------------------------------------------------------------------------
// EVP_BaseID constructor (create an EVP_BaseID based on the 32 bit id)
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_BaseID_INLINES
EVP_BaseID::EVP_BaseID(int new_id): ID(new_id) {}
#endif

// ---------------------------------------------------------------------------
// EVP_BaseID constructor (create an EVP_BaseID based on the id_index and type)
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_BaseID_INLINES
EVP_BaseID::EVP_BaseID(int id_index, EVP_ID_Type id_type) {  parts.id_type = id_type;  parts.id_index = id_index;  }
#endif

  // ---------------------------------------------------------------------------
// Destructs the EVP_BaseID object (just removes the memory used by the ID, does
// not affet the contents of the EVP_IDLookupData, or the EVP_IDLookupTable.
// ---------------------------------------------------------------------------
EVP_BaseID::~EVP_BaseID() {}


// ---------------------------------------------------------------------------
// Copy constructor, create a EVP_BaseID from another one.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_BaseID_INLINES
EVP_BaseID::EVP_BaseID(const EVP_BaseID& obj): ID(obj.ID) {}
#endif



// ---------------------------------------------------------------------------
// Returns the 32 bit ID.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_BaseID_INLINES
int EVP_BaseID::GetID() const {   return ID; }
#endif


// ---------------------------------------------------------------------------
// Returns the index portion of the ID, this is the 24 bit integer part of
// the EVP_BaseID.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_BaseID_INLINES
int EVP_BaseID::GetIdIndex() const { return parts.id_index; }
#endif


// ---------------------------------------------------------------------------
// copy the EVP_BaseD to this one.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_BaseID_INLINES
EVP_BaseID& EVP_BaseID::operator=(const EVP_BaseID& obj) { ID = obj.ID;  return *this; }
#endif


// ---------------------------------------------------------------------------
// Return the Type of this ID
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_BaseID_INLINES
EVP_ID_Type EVP_BaseID::GetType() const {  return (EVP_ID_Type)  parts.id_type; }
#endif


// ---------------------------------------------------------------------------
// Return TRUE if this ID is valid, FALSE if not valid.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_BaseID_INLINES
boolean EVP_BaseID::Valid() const {  return boolean(ID != EVP_ID_Invalid);}
#endif

// ---------------------------------------------------------------------------
// Check to see if the specified EVP_BaseID is equal to this one.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_BaseID_INLINES
int EVP_BaseID::operator==(const EVP_BaseID &other) const {  return boolean(ID == other.ID);}
#endif

// ---------------------------------------------------------------------------
// Check to see if the specified EVP_BaseID is not equal to this one
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_BaseID_INLINES
int EVP_BaseID::operator!=(const EVP_BaseID &other) const {  return  boolean (ID != other.ID); }
#endif

//----------------------------------------------------------------------------
// Cast the type into a 32 bit int (type is in upper 4 bits)
//----------------------------------------------------------------------------
#ifndef EVP_DO_EVP_BaseID_INLINES
EVP_BaseID::operator int() const {  return GetID();}
#endif






//===========================================================================================================
//===========================================================================================================

//==============================================================================
//  This class contains an array of bytes, or two integers, the hash code for 
//  those bytes and the number of bytes.  This class should only be used with 
//  the EVP_IDLookupTable and EVP_BaseID, and inherited classes.
//==============================================================================


// ---------------------------------------------------------------------------
// Construct the data object from the array of data, and generate its hash
// code signature.
// ---------------------------------------------------------------------------
EVP_IDLookupData::
EVP_IDLookupData(int size, const void* data, int usage):
  
  BaseSharedObject(),   
  Signature(0),         // The hash code signature for the user data
  Usage(usage),         // Contains the number of times this ID has been used
  DataSize(size),       // Contains the number of bytes of user data
  Data1(0),             // Not used in Byte Array mode
  Data2(0),             // Not used in Byte Array mode
  ByteData( BASE_SHARED_SHMINFO )
{
   ByteData.PreSize( size - 1 );
   void* i_data = ByteData.GetArray();
   tr_assert( i_data != NULL );
   memcpy(i_data, data, size * sizeof(int8));
  // now generate the hash code for the user data
  Signature = CreateSignature(data, size);
}

  // ---------------------------------------------------------------------------
// Constructs the data object from the two integers. No hash code is computed
// in this mode, the two integers are stored in the object.
// ---------------------------------------------------------------------------
EVP_IDLookupData::
EVP_IDLookupData(unsigned32 data1, unsigned32 data2, int usage):

  BaseSharedObject(),   
  Id(),
  Signature(0),        // Signature is not used in two integer mode
  Usage(usage),        // Contains the number of times this ID has been used
  DataSize(-1),        // Data size of -1, is used for two integer mode
  Data1(data1),        // Integer 1 for two integer mode
  Data2(data2),        // Integer 2 for two integer mode
  HashIndex(-1),
  SubIndex(-1),
  ByteData( BASE_SHARED_SHMINFO )           // Not used in two integer mode
  
{
}


  // ---------------------------------------------------------------------------
// Destruct the contents of the Array if the object is being used in data
// array mode.
// ---------------------------------------------------------------------------
EVP_IDLookupData::
~EVP_IDLookupData()
  
{
   ByteData.Zap();
}





//-------------------------------------------------------------------------
// Generate Hash code, creates the hash code for an array of bytes.
//-------------------------------------------------------------------------
unsigned32 EVP_IDLookupData::
CreateSignature(const void* data, int size) 
  
{
  unsigned32 signature = 0;
  for (int index = 0; index < size; index++)
       signature = ((signature * 158) + ((int8*)data)[index]) % BIGPRIME;
  return signature;
}

// ---------------------------------------------------------------------------
// Returns pointer to the data, and the size of the data in bytes.
// ---------------------------------------------------------------------------

const void* EVP_IDLookupData::
GetData(int& data_size) const 

{  
  data_size = DataSize;
  if (DataSize == -1) return NULL;

  return ByteData.GetArray(); 
}

// ---------------------------------------------------------------------------
// Returns the two integers contained in this object. If the object is not
// in two integer mode, the return status will be non zero.
// ---------------------------------------------------------------------------

int EVP_IDLookupData:: 
GetData(unsigned32& data1, unsigned32& data2) const 
{  
  if (DataSize != -1) 
    return -1; 
  data1 = Data1; 
  data2 = Data2;  
  return 0;
}

// ---------------------------------------------------------------------------
// Returns the Hash code value for the data (only valid for byte array mode,
// in two integer mode, this value will always be 0.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
unsigned32 EVP_IDLookupData::GetSignature() const {  return Signature;}
#endif

// ---------------------------------------------------------------------------
// Returns the ID for this data
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
const EVP_BaseID& EVP_IDLookupData::GetID() const { return Id; }
#endif

// ---------------------------------------------------------------------------
// Returns the Usage count for this object
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
int EVP_IDLookupData::GetUsageCount() const { return Usage; }
#endif


// ---------------------------------------------------------------------------
// Check to see if the data in the object is equal to data1, data2. This
// method is only valid if the object is in two integer mode.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
int EVP_IDLookupData::Equal(unsigned32 data1, unsigned32 data2) const {  return (data1 == Data1 && data2 == Data2);}
#endif

// ---------------------------------------------------------------------------
// Returns the size of the user data. In two integer mode this will return -1.
// Otherwise the actual data size will be returned.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
int EVP_IDLookupData::GetDataSize() const { return DataSize; }
#endif

// ---------------------------------------------------------------------------
// Returns TRUE if object is in ByteArray mode
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
int EVP_IDLookupData::ByteArrayMode() { return (DataSize > 0); }
#endif
  
// ---------------------------------------------------------------------------
// Returns TRUE if object is in TwoInteger mode
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
int EVP_IDLookupData::TwoIntegerMode() { return (DataSize == -1); }
#endif

// ---------------------------------------------------------------------------
// Increments the Usage count for this object
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
void EVP_IDLookupData::IncUsage(int inc) { Usage += inc; }
#endif

// ---------------------------------------------------------------------------
// Decrements the Usage count for this object
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
int EVP_IDLookupData::DecUsage(int inc) { if (Usage != 0) { Usage -= inc; } return Usage; }
#endif


// ---------------------------------------------------------------------------
// Check to see if the data in the object is the same as the data parameter.
// This method is only valid if the object is in Byte Array mode.
// ---------------------------------------------------------------------------
int EVP_IDLookupData::
Equal (const void* data, int size) const
  
{
  if (data == NULL) return FALSE;
  if (size != DataSize) return FALSE;

  void* Data = ByteData.GetArray();
  if (Data == NULL) return FALSE;

  return (memcmp(data, Data, DataSize) == 0);
}

// ---------------------------------------------------------------------------
// returns a pointer to the data object, if the object is in ByteArray mode.
// Otherwise NULL is returned.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES

const void* EVP_IDLookupData:: 
GetByteArrayData() const 

{ 
  if (DataSize > 0) 
    return ByteData.GetArray(); 
  else 
    return NULL; 
}
#endif


// ---------------------------------------------------------------------------
// Set the ID for this object
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
void EVP_IDLookupData::SetID(const EVP_BaseID& new_id) { Id = new_id; }
#endif

// ---------------------------------------------------------------------------
// Sets the Location for this data in the HashTable.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
void EVP_IDLookupData::SetHashLocation(int index, int sub_index) { HashIndex = index; SubIndex = sub_index; }
#endif

// ---------------------------------------------------------------------------
// Returns the main index to the Hash Table
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
int EVP_IDLookupData::GetHashIndex() { return HashIndex; }
#endif

// ---------------------------------------------------------------------------
// Returns the sub index to the Hash Table
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupData_INLINES
int EVP_IDLookupData::GetHashSubIndex() { return SubIndex; }
#endif


//===========================================================================================================
//===========================================================================================================


//==============================================================================
// This class is used to generate a unique id from the user supplied array of
// bytes It will also generate a unique id for two integers. A EVP_IDLookupTable
// must contain the same type of data for all elements (i.e., all elements in
// the table must be two integers, or all elements must be arrays of bytes.
//==============================================================================

// ---------------------------------------------------------------------------
// Default Constructor (used to initalize arrays of EVP_IDLookupTable objects).
// ---------------------------------------------------------------------------
EVP_IDLookupTable::
EVP_IDLookupTable():

  BaseSharedObject(),   
  IdType(EVP_ID_FirstID),
  IdToData(BASE_SHARED_SHMINFO, 100,100),
  MaxId(-1),
  NumIds(0),
  Replace(),
  Cache(FALSE),
  CachedHashTable(NULL),
  CachedBucketMaxItem(NULL),
  CachedBucketSize(NULL),
  NumDataIds(0),
  CachedIdToData(NULL)
  
{
  // The contents of this shmptr does not mater. The shmptr value is used Durring
  // the change data methods to mark the DataID as having been modified. Then when
  // the new data is submited, the Submit method will return the ID that had is
  // shmptr set to Replace.

#if !defined (STAND_ALONE)
  Replace = *new(BASE_SHARED_SHMINFO) EVP_IDLookupData((unsigned32)0, (unsigned32)0);
#else
  Replace = *new EVP_IDLookupData((unsigned32)0, (unsigned32)0);
#endif // !defined (STAND_ALONE)

}


// ---------------------------------------------------------------------------
// Constructor 
// ---------------------------------------------------------------------------
EVP_IDLookupTable::
EVP_IDLookupTable(EVP_ID_Type type):

  BaseSharedObject(),   
  IdType(type),
  IdToData(BASE_SHARED_SHMINFO, 100,100),
  MaxId(-1),
  NumIds(0),
  Replace(),
  Cache(FALSE),
  CachedHashTable(NULL),
  CachedBucketMaxItem(NULL),
  CachedBucketSize(NULL),
  NumDataIds(0),
  CachedIdToData(NULL)
 
{
  // The contents of this shmptr does not mater. The shmptr value is used Durring
  // the change data methods to mark the DataID as having been modified. Then when
  // the new data is submited, the Submit method will return the ID that had is
  // shmptr set to Replace.
#if !defined (STAND_ALONE)
  Replace = *new(BASE_SHARED_SHMINFO) EVP_IDLookupData((unsigned32)0, (unsigned32)0);
#else
  Replace = *new EVP_IDLookupData((unsigned32)0, (unsigned32)0);
#endif //!defined (STAND_ALONE)
}


  // ---------------------------------------------------------------------------
// Destructor, removes all data elements from the table and destructs
// the contents of the data also.
// ---------------------------------------------------------------------------
EVP_IDLookupTable::
~EVP_IDLookupTable()
  
{
  // loop through all the hash buckets and destruct the data
  for (int index = 0; index < EVP_ID_TableSize; index++)
    {
    int num_items = HashTable[index].GetSize();
    // delete all the data contained in this bucket
    for (int bindex = 0; bindex < num_items; bindex++)
      {
	EVP_IDLookupData* data = GetSMHashTableData(index, bindex);
	if (data != NULL)
	  delete data;
      }

    HashTable[index].Zap();
    }

  IdToData.Zap();
  delete Replace.dref();
  DisableCache();
}


//-------------------------------------------------------------------------
// Returns a unique id (integer) that represents the two input parameters.
//-------------------------------------------------------------------------
const EVP_BaseID& EVP_IDLookupTable::
GetID (unsigned32 data1, unsigned32 data2, int& hash_index, int& sub_index, int inc_usage)
  
{

  // The object is operating in two integer mode. use the data1 and data2
  // values as the indexes to a 2d array which contains the list of 
  // matches for these values

  // make sure the maximum x value is EVP_ID_TableXSize  -1;
  int x_axis = data1 % EVP_ID_TableXSize;
  
  // make sure the maximum x value is EVP_ID_TableYSize  -1;
  int y_axis = data2 % EVP_ID_TableYSize;
  int index =  y_axis * EVP_ID_TableXSize + x_axis;
  
  // get the number of data elements that match this lookup code
  int num_matches = GetSizeOfHashTableBucket(index);
  
  int match = FALSE;
  for (int mindex = 0; mindex < num_matches && match == FALSE; mindex++)
    {
      EVP_IDLookupData* lookup_data = GetHashTableData(index, mindex);
      if (lookup_data != NULL)
	{
	  match = lookup_data->Equal(data1, data2);
	  if (match)
	    {
	      const EVP_BaseID& return_id = lookup_data->GetID();
	      if (inc_usage)
		lookup_data->IncUsage();
	      hash_index = index;
	      sub_index = mindex;
	      return return_id;
	    }
	}
    }
  

return EVP_NullBaseID;
}

//-------------------------------------------------------------------------
// Returns a unique id (integer) that represents the pointer to bytes
//-------------------------------------------------------------------------
const EVP_BaseID& EVP_IDLookupTable::
GetID (const void* data, int data_size, int& hash_index, int& sub_index, int inc_usage)
  
{
  
  unsigned32 hash = EVP_IDLookupData::CreateSignature(data, data_size);
  int index =  hash % EVP_ID_TableSize;
      
  // get the number of data elements that match this lookup code
  int num_matches = GetSizeOfHashTableBucket (index);
      
  int match = FALSE;
  for (int mindex = 0; mindex < num_matches && match == FALSE; mindex++)
    {
      EVP_IDLookupData* lookup_data = GetHashTableData(index, mindex);
      if (lookup_data != NULL)
	{
	  if (lookup_data->GetSignature() == hash)
	    {
	      match = lookup_data->Equal(data, data_size);
	      if (match)
		{
		  const EVP_BaseID& return_id = lookup_data->GetID();
		  if (inc_usage)
		    lookup_data->IncUsage();
		  hash_index = index;
		  sub_index = mindex;
		  return return_id;
		}
	    }
	}
    }
  
  
  return EVP_NullBaseID;
}


//-------------------------------------------------------------------------
// Returns the first available location for a new ID
//-------------------------------------------------------------------------
int EVP_IDLookupTable::
GetNextIdLocation(int replace) 
  
{
  int index = 0;
  if (replace == FALSE)
    {
      for (index = 0; index <= MaxId && !IdToData[index].IsNull(); index++);
      if (index <= MaxId)
	return index;
      else
	{
	  MaxId++;
	  return MaxId;
	}
    }
  else
    {
    for (index = 0; index <= MaxId && IdToData[index] != Replace; index++);
    if (index <= MaxId)
      return index;
    else 
      return -1;
    }
  
}


//-------------------------------------------------------------------------
// Returns a unique id (integer) that represents the two input parameters.
//-------------------------------------------------------------------------
const EVP_BaseID& EVP_IDLookupTable::
Submit (unsigned32 data1, unsigned32 data2, int usage, int replace)
  
{
  int hash_index_outer=0;
  int sub_index = 0;
  
  // Get the ID for these integers, TRUE, if found increment the usage count
  const EVP_BaseID& found_id = GetID(data1, data2, hash_index_outer, sub_index, TRUE);
  if (found_id.Valid())
    return found_id;
  else
    {
      // This is a new set of two integers, need to create a new data object 
      // and a new id for it
#if !defined (STAND_ALONE)
      EVP_IDLookupData* lookup_data = new(BASE_SHARED_SHMINFO) EVP_IDLookupData(data1, data2);
#else
      EVP_IDLookupData* lookup_data = new  EVP_IDLookupData(data1, data2);
#endif // !defined (STAND_ALONE)

      lookup_data->IncUsage(usage -1);
      int data_id = GetNextIdLocation(replace);
      EVP_BaseID id = EVP_BaseID(data_id, IdType);
      
      // set the id of the new object
      lookup_data->SetID(id);
      
      // Get the location in the hash table to place this new data object.
      int x_axis = data1 % EVP_ID_TableXSize;
      int y_axis = data2 % EVP_ID_TableYSize;
      int hash_index =  y_axis * EVP_ID_TableXSize + x_axis;

      // Add the object to the hash table
      int num_elements = GetMaxItemInHashTableBucket(hash_index) + 1;
      SetHashTableData(hash_index, num_elements, lookup_data);

      
      // Add the new id to the IdToData table
      SetIdToData(data_id, lookup_data);
      
      // set the location of the EVP_IDLookupData in the HashTable
      lookup_data->SetHashLocation(hash_index, num_elements);
      NumIds++;

      const EVP_BaseID& new_id = lookup_data->GetID();
      return new_id;
    }
}

//-------------------------------------------------------------------------
// Returns a unique id (integer) that represents the pointer to bytes
//-------------------------------------------------------------------------
const EVP_BaseID& EVP_IDLookupTable::
Submit (const void* data, int data_size, int usage, int replace)
  
{
  int hash_index_outer=0;
  int sub_index =0;

  // Get the ID for this byte array, TRUE, if found increment the usage count
  const EVP_BaseID& found_id =  GetID(data, data_size, hash_index_outer, sub_index, TRUE);
  if (found_id.Valid())
    return found_id;
  else
    {
      // This is a new ByteArray, need to create a new id for it
#if !defined (STAND_ALONE)
      EVP_IDLookupData* lookup_data = new(BASE_SHARED_SHMINFO) EVP_IDLookupData(data_size, data);
#else     
      EVP_IDLookupData* lookup_data = new EVP_IDLookupData(data_size, data);
#endif // !defined (STAND_ALONE)

      lookup_data->IncUsage(usage -1);
      int data_id = GetNextIdLocation(replace);
      EVP_BaseID id = EVP_BaseID(data_id, IdType);
      
      // set the id of the new object
      lookup_data->SetID(id);
      
      // Get the location in the hash table to place this new data object.
      int hash_index =  lookup_data->GetSignature() % EVP_ID_TableSize;

      // Add the object to the hash table
      int num_elements = GetMaxItemInHashTableBucket(hash_index) + 1;
      SetHashTableData(hash_index, num_elements, lookup_data);

      // Add the new id to the IdToData table
      SetIdToData(data_id, lookup_data);

      // set the location of the EVP_IDLookupData in the HashTable
      lookup_data->SetHashLocation(hash_index, num_elements);
      NumIds++;

      const EVP_BaseID& new_id = lookup_data->GetID();
      return new_id;
    }
}


//-------------------------------------------------------------------------
// Free the ID used by the specified data values so it can be reused. Returns
// the new usage count on success, -1 if there was an error.
//-------------------------------------------------------------------------
int EVP_IDLookupTable::
UnSubmit(const EVP_BaseID& id, int hash_index, int sub_index, int usage, int replace)
{
  EVP_IDLookupData* lookup_data = GetHashTableData(hash_index, sub_index);
  if (lookup_data == NULL) return -1;
  
  int new_usage = lookup_data->DecUsage(usage);
  if (new_usage == 0)
    {
      // remove the reference to the data from the hash table 
      HashTable[hash_index][sub_index].SetNull();
      HashTable[hash_index].Squeeze(sub_index);
      if (Cache)
	UpdateHashTableCache(hash_index);
      
      // destruct the data 
      delete  lookup_data;
      
      // update the SubIndex in the remaining objects at this hash index
      int num_elements = GetMaxItemInHashTableBucket(hash_index) + 1;
      for (int ix = sub_index; ix < num_elements; ix++)
	{
	   EVP_IDLookupData* lookup_data_inner = GetHashTableData(hash_index, ix);
	   if (lookup_data_inner != NULL)
	     lookup_data_inner->SetHashLocation(hash_index, ix);
	}

      
      // free the id, for reuse
      if (replace == FALSE)
	{
	IdToData[id.GetIdIndex()].SetNull();
	
	if (MaxId == id.GetIdIndex())
	  MaxId--;
	}
      else
	IdToData[id.GetIdIndex()] = Replace;

      NumIds--;
    }

  return new_usage;
}

//-------------------------------------------------------------------------
// Free the ID used by the specified data values so it can be reused. Returns
// the new usage count on success, -1 if there was an error.
//-------------------------------------------------------------------------
int EVP_IDLookupTable::
UnSubmit (unsigned32 data1, unsigned32 data2, int)
  
{
  int hash_index=0;
  int sub_index = 0;

  EVP_BaseID id = GetID(data1, data2, hash_index, sub_index);
  if (id.Valid())
    return UnSubmit(id, hash_index, sub_index);
  else
    return -1;
}

//-------------------------------------------------------------------------
// Free the specified ID for reuse with other new data. Returns
// the new usage count on success, -1 if there was an error.
//-------------------------------------------------------------------------
int EVP_IDLookupTable::
UnSubmit (const EVP_BaseID& id, int usage)

{
  if (id.Valid())
    {
      EVP_IDLookupData* lookup_data = GetIdToDataContents(id.GetIdIndex());
      if (lookup_data == NULL) return -1;

      return 	UnSubmit(id, lookup_data->GetHashIndex(), lookup_data->GetHashSubIndex(), usage);
    }
  return -1;
}

//-------------------------------------------------------------------------
// Decrement the Usage count directly. Returns
// the new usage count on success, -1 if there was an error.
//-------------------------------------------------------------------------
int EVP_IDLookupTable::
DecUsage (const EVP_BaseID& id, int usage)

{
  int new_usage = -1;
  if (id.Valid())
    {
      EVP_IDLookupData* lookup_data = GetIdToDataContents(id.GetIdIndex());
      if (lookup_data == NULL) return -1;
      new_usage = lookup_data->DecUsage(usage);
    }
  return new_usage;
}

//-------------------------------------------------------------------------
// returns the data represented by the index; The size of the data array
// is also returned. The byte array is returned as a void* which then 
// should be casted to a pointer the to user data object.
//-------------------------------------------------------------------------
const void* EVP_IDLookupTable::
GetData(const EVP_BaseID& id, int& data_size) const
  
{
  // make sure this table is for the correct id type
  if (id.GetType() != IdType) return NULL;

  EVP_IDLookupData* lookup_data = GetIdToDataContents(id.GetIdIndex());
  if (lookup_data == NULL) return NULL;
  return lookup_data->GetData(data_size);
}

//-------------------------------------------------------------------------
// returns the data represented by the index This is for the special case
// of creating an ID from two integers. This method returns the two integers
// in the data1 and data2 parameters. The return value is the status of the
// method. Return value of 0 means the method was successfull, a non 0 return
// value means the data is invalid (this could happen if the index supplied
// is for data that contains more than two integers.
//-------------------------------------------------------------------------
int   EVP_IDLookupTable::
GetData(const EVP_BaseID& id, unsigned32& data1, unsigned32& data2) const
  
{
  // make sure this table is for the correct id type
  if (id.GetType() != IdType) return -1;

  EVP_IDLookupData* lookup_data = GetIdToDataContents(id.GetIdIndex());
  if (lookup_data == NULL) return -1;

  return lookup_data->GetData(data1, data2);
}

// -------------------------------------------------------------------------
//  Returns the number of IDS used.
// -------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupTable_INLINES
int EVP_IDLookupTable::GetNumberOfIds() const {  return NumIds;}
#endif

// -------------------------------------------------------------------------
//  Returns the number of the Maximum ID
// -------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupTable_INLINES
int EVP_IDLookupTable::GetMaxIds() const {  return MaxId;}
#endif

// ---------------------------------------------------------------------------
// Return the Type of this IDLookupTable
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupTable_INLINES
EVP_ID_Type EVP_IDLookupTable:: GetType() { return IdType; }
#endif



// ---------------------------------------------------------------------------
// Initialize the size of the IdToData array. This is used by the IDLookupTableData
// class which is used to read and write the table.
// ---------------------------------------------------------------------------
void EVP_IDLookupTable::PreSize(int max_id) { IdToData[max_id].SetNull(); MaxId = max_id; }

// ---------------------------------------------------------------------------
// This causes the next Sumbit(with replace TRUE) to return an ID with the value 
// that is specified in the id_value parameter. This call is by the IDLookupTableData 
// when reading data from the file. This is done so the same IDs can be maintained 
// (including having holes of ids that were not used). Do not use !!!
// ---------------------------------------------------------------------------
void EVP_IDLookupTable::SetNextID (int id_value) { IdToData[id_value] = Replace; }

//===================================================================================
// The following methods are used to access the HashTable and IdToData data members.
// If Cache is TRUE, the data will be read from the virtual memory cache. 
// This caching is being done to speed up pattern compile time (it is only enabled 
// when patterns are being compiled.
//===================================================================================

// ---------------------------------------------------------------------------
// Update the contents of the virtual memory cache for the specified hash
// index.
// ---------------------------------------------------------------------------
void EVP_IDLookupTable::
UpdateHashTableCache(int hash_index)
{
  if (CachedHashTable[hash_index] != NULL)
    delete[] CachedHashTable[hash_index];
  
  EVP_IDLookupDataArray& bucket = HashTable[hash_index];
  int bucket_size = bucket.GetSize();
  int max_item = bucket.LargestDefined();
  CachedBucketMaxItem[hash_index] = max_item;
  CachedBucketSize[hash_index] = bucket_size;
  
  EVP_IDLookupData** cached_bucket = NULL;
  if (bucket_size > 0)
    {
      cached_bucket = new EVP_IDLookupData*[bucket_size];
      for (int item = 0; item < bucket_size; item++)
	cached_bucket[item] = (EVP_IDLookupData*)bucket[item].dref();
    }
  
  CachedHashTable[hash_index] = cached_bucket;
  
}

// ---------------------------------------------------------------------------
// Update the contents of the CacheIdToData virtual memory array based on 
// the contents of the IdToData object.
// ---------------------------------------------------------------------------
void EVP_IDLookupTable::
UpdateIdToDataCache()
{
  if (CachedIdToData != NULL)
    delete[] CachedIdToData;
  
  // create the cache for the IdToData array
  NumDataIds = IdToData.GetSize();
  CachedIdToData = new  EVP_IDLookupData*[NumDataIds];
  for (int data_id = 0; data_id < NumDataIds; data_id++)
    CachedIdToData[data_id] = IdToData[data_id].dref();
}


// ---------------------------------------------------------------------------
// Enable Caching of the HashTable and IdToData lookup array. This method
// sets Cache to TRUE and creates the virtual memory arrays based on the
// contents of the HashTable and IdToData data members.
// ---------------------------------------------------------------------------
void EVP_IDLookupTable::
EnableCache()
{
  if (Cache) return;

  Cache = TRUE;

  // create the cache array to represent the HashTable

  CachedBucketMaxItem = new int[EVP_ID_TableSize];
  CachedBucketSize    = new int[EVP_ID_TableSize];

  CachedHashTable = new EVP_IDLookupData**[EVP_ID_TableSize];
  memset(CachedHashTable, 0, EVP_ID_TableSize*sizeof(EVP_IDLookupData**));

  for (int hash_index = 0; hash_index < EVP_ID_TableSize; hash_index++)
      UpdateHashTableCache(hash_index);

  // create the cache for the IdToData array
  UpdateIdToDataCache();
  
}

// ---------------------------------------------------------------------------
// Disables the virtual memory cache for the HashTable and IdTodata arrays.
// This method sets Cache to FALSE and deletes all the virtual memory cache
// data arrays.
// ---------------------------------------------------------------------------
void EVP_IDLookupTable::
DisableCache()
{
  if (Cache == TRUE && CachedBucketSize != NULL && CachedHashTable != NULL)
    {
      for (int hash_index = 0; hash_index < EVP_ID_TableSize; hash_index++)
	{
	  if (CachedBucketSize[hash_index] > 0)
	    delete[] CachedHashTable[hash_index];
	}
      
      delete[] CachedHashTable;
      delete[] CachedBucketSize;
      delete[] CachedBucketMaxItem;
      delete[] CachedIdToData;
    }

  Cache = FALSE;
  CachedHashTable = NULL;
  CachedBucketSize = NULL;
  CachedBucketMaxItem = NULL;
  CachedIdToData = NULL;
  NumDataIds = 0;
}


// ---------------------------------------------------------------------------
// Returns the size of the hash bucket for the specified hash index.
// If Cache is TRUE, the value will be read from the virtual memory cache, 
// otherwise it will be read from the shared memory object.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupTable_INLINES
int EVP_IDLookupTable::GetSizeOfHashTableBucket(int hash_index) const
{  if (Cache) return CachedBucketSize[hash_index]; else return HashTable[hash_index].GetSize();}
#endif

// ---------------------------------------------------------------------------
// Returns largest used index that is contained in the hash bucket at the
// specified hash index. If Cache is TRUE, the value will be read from the
// virtual memory cache, otherwise it will be read from the shared memory
// object.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupTable_INLINES
int EVP_IDLookupTable::GetMaxItemInHashTableBucket(int hash_index) const
{  if (Cache) return CachedBucketMaxItem[hash_index]; else return HashTable[hash_index].LargestDefined();}
#endif

// ---------------------------------------------------------------------------
// Returns a pointer to the LookupData for the specified hash_index and
// bucket index. Each Hash location can contain one or more objects that
// had the same hash code, the bucket index points to one unique object.
// This method gets the data from shared memory and updates the contents
// of the cache.
// ---------------------------------------------------------------------------
EVP_IDLookupData* EVP_IDLookupTable::
GetSMHashTableData(int hash_index, int bucket_index) const
{
  EVP_IDLookupData* data = HashTable[hash_index][bucket_index].dref();
  if (Cache)
    {
      EVP_IDLookupTable* const const_ptr = (EVP_IDLookupTable* const)this;
      const_ptr->UpdateHashTableCache(hash_index);
    }
  return data;
}



// ---------------------------------------------------------------------------
// Returns a pointer to the LookupData for the specified hash_index and
// bucket index. Each Hash location can contain one or more objects that
// had the same hash code, the bucket index points to one unique object.
// If Cache is TRUE and bucket_index < NumHashItems, the virtual memory 
// cache will be used, other wise the shared memory cache will be used and
// the virtual memory cache will be updated to reflect the change.
// ---------------------------------------------------------------------------

#ifndef EVP_DO_EVP_IDLookupTable_INLINES
EVP_IDLookupData* EVP_IDLookupTable::GetHashTableData(int hash_index, int bucket_index) const
{
  return (Cache && bucket_index < CachedBucketSize[hash_index]) ? CachedHashTable[hash_index][bucket_index] : GetSMHashTableData(hash_index, bucket_index);
}
#endif

// ---------------------------------------------------------------------------
// Sets the contents of the HashTable with the specified LookupData object.
// The data is stored at the locations specified by hash_index, bucket_index.
//  This method Sets the data in shared memory and updates the contents
// of the cache.
// ---------------------------------------------------------------------------
void EVP_IDLookupTable::
SetSMHashTableData (int hash_index, int bucket_index, EVP_IDLookupData* data)
{
  HashTable[hash_index][bucket_index] = *data;
  if (Cache)
    UpdateHashTableCache(hash_index);
}

// ---------------------------------------------------------------------------
// Sets the contents of the HashTable with the specified LookupData object.
// The data is stored at the locations specified by hash_index, bucket_index.
// If Cache is TRUE and bucket_index < NumHashItems, the virtual memory 
// cache will be used, other wise the shared memory cache will be used and
// the virtual memory cache will be updated to reflect the change.
// ---------------------------------------------------------------------------
void EVP_IDLookupTable::SetHashTableData (int hash_index, int bucket_index, EVP_IDLookupData* data)
{
  if (Cache && bucket_index < CachedBucketSize[hash_index]) 
    {
      CachedHashTable[hash_index][bucket_index] = data; 

      // update the cached version of MaxItem
      if (bucket_index > CachedBucketMaxItem[hash_index])
	CachedBucketMaxItem[hash_index] = bucket_index;
    }
  else 
    SetSMHashTableData(hash_index, bucket_index, data);
}



// ---------------------------------------------------------------------------
// Sets the IdToData array for the specified data_id to point to the specified
// data object. If Cache is TRUE and data_id < NumDataIds the data will be set
// using the cached array, otherwise the shared memory array will be used and
// the contents of the cached array will be updated.
// ---------------------------------------------------------------------------
void EVP_IDLookupTable::
SetIdToData(int data_id, EVP_IDLookupData* data)
{
  if (Cache && data_id < NumDataIds)
    {
      CachedIdToData[data_id] = data; 
      IdToData[data_id] = *data;
    }
  else 
    {
      IdToData[data_id] = *data;
      if (Cache)
	UpdateIdToDataCache();
    }
}

// ---------------------------------------------------------------------------
// Returns a pointer to the LookupData that corresponds to the specified data_id.
// This data is obtained from the shared memory IdToData object, and then the
// cache updated.
// ---------------------------------------------------------------------------
EVP_IDLookupData*  EVP_IDLookupTable::
GetSMIdToDataContents(int data_id) const
{
   EVP_IDLookupData* data = NULL;
   if(( 0 <= data_id ) && ( data_id <= IdToData.LargestDefined() ))
      data = IdToData[data_id].dref();
  if (Cache)
    {
      EVP_IDLookupTable* const const_ptr = (EVP_IDLookupTable* const)this;
      const_ptr->UpdateIdToDataCache();
    }
  return data;
}


// ---------------------------------------------------------------------------
// Returns a pointer to the LookupData that corresponds to the specified data_id.
// If Cache is TRUE and data_id < NumDataIds the data will be set
// using the cached array, otherwise the shared memory array will be used and
// the contents of the cached array will be updated.
// ---------------------------------------------------------------------------
#ifndef EVP_DO_EVP_IDLookupTable_INLINES
EVP_IDLookupData* EVP_IDLookupTable::GetIdToDataContents(int data_id) const
{  return (Cache && data_id < NunDataIds) ? CachedIdToData[data_id] : return GetSMIdToDataContents(data_id);}
#endif


//-------------------------------------------------------------------------
// Displays the contents of this object
//-------------------------------------------------------------------------
void  EVP_IDLookupTable::
DebugDump(FILE* file, int indent) const
  
{
  fprintf(file, "%sEVP_IDLookupTable Dump, MaxId = %d, NumIds = %d\n", EV_NS(Indent(indent)), MaxId, NumIds);

  fprintf(file, "\n%sDump of IdToData Table\n", EV_NS(Indent(indent)));
  int index = 0;
  for (index = 0; index <= MaxId; index++)
    {
      EVP_IDLookupData* lookup_data = GetIdToDataContents(index);
      if (lookup_data == NULL) 
	fprintf(file, "\n%sID[%d] = Not Used\n", EV_NS(Indent(indent+1)), index);
      else
	{
	  if (lookup_data->TwoIntegerMode())
	    {
	      unsigned32 data1=0,data2=0;
	      lookup_data->GetData(data1, data2);
	      fprintf(file, "%sID[%d] in TwoInteger mode, data1 = %X, data2 = %X, usage count = %d \n", EV_NS(Indent(indent+1)), index, data1, data2,
		      lookup_data->GetUsageCount());
	    }
	  else
	    {
	      //const void* data = NULL;
	      int size = lookup_data->GetDataSize();
	      /*data =*/ lookup_data->GetData(size);
	      fprintf(file, "%sID[%d] in ByteArray mode, data_size = %d, usage_count = %d \n", EV_NS(Indent(indent+1)), index, size,
		      lookup_data->GetUsageCount());
	    }
	}
    }


  fprintf(file, "\n%sDump of HashTable\n", EV_NS(Indent(indent)));
  for (index = 0; index < EVP_ID_TableSize; index++)
    {
      if ( GetMaxItemInHashTableBucket(index) +1 > 0)
	fprintf(file, "%sHashTable[%d] contains %d items:\n", EV_NS(Indent(indent+1)), index,  GetMaxItemInHashTableBucket(index) +1);
    }

}
  

  
//==========================================================================
// This class is used to read and write the EVP_IDLookupTable to the 
// .cpg file  It is only used for the DNT tester.  
//==========================================================================


//------------------------------------------------------------------------
// Constructor for writing the table
//------------------------------------------------------------------------
IDLookupTableData::
IDLookupTableData(const EVP_IDLookupTable* table):

  EVf_Section(EVf_IDLookupTable_ID),
  LookupTable((EVP_IDLookupTable*) table)
  
{
}

//------------------------------------------------------------------------
// Constructor for reading the table
//------------------------------------------------------------------------
IDLookupTableData::
IDLookupTableData(EVP_IDLookupTable *table):

  EVf_Section(EVf_IDLookupTable_ID),
  LookupTable(table)
  
{
}


//------------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------------
IDLookupTableData::
~IDLookupTableData () 
  
{
}

  //------------------------------------------------------------------------
// Reads the data from the .cpg file into the EVP_IDLookupTable object (passed in
// via the constructor).  Returns number of bytes read (0 if an error occured).
//------------------------------------------------------------------------
int IDLookupTableData::
FlexRead() 
  
{
  
  int bytes_read = 0;
  EVf_Section::FlexRead();				// read flex file section header

  int max_index=0;
  bytes_read += FLReadInt32(max_index);	// read maximum id value
  int num_ids = 0;
  bytes_read += FLReadInt32(num_ids);	        // read number of ids in the table
  if (num_ids > 0)
    LookupTable->PreSize(max_index);                      // allocate space for the ids

  for (int index = 0; index < num_ids; index++)
    {
      int id_value=0, data_size=0, usage = 0;
      bytes_read += FLReadInt32(id_value);	// read id value for the following data
      bytes_read += FLReadInt32(data_size);	// read data size
      bytes_read += FLReadInt32(usage);	// read data usage count for this id
      LookupTable->SetNextID(id_value);                 // force the value of the next id

      // check to see if in TwoInteger mode (data size will be -1 in two integer mode)
      // or ByteArray Mode
      EVP_BaseID new_id;
      if (data_size == -1)
	{
	  unsigned32 data1=0,data2=0;
	  bytes_read += FLReadInt32((int32&)data1);	  // read data1 value
	  bytes_read += FLReadInt32((int32&)data2);	  // read data2 value
	  new_id = LookupTable->Submit(data1, data2, usage, TRUE); // add data to the lookup table
	}
      else
	{
	  // make room to read the byte array
	  int8* byte_array = new int8[data_size];
	  bytes_read += FLReadInt8Array(byte_array, data_size);
	  new_id =LookupTable->Submit(byte_array, data_size, usage, TRUE);
	  delete [] byte_array; 
	}
    }
  
  return bytes_read;
}

//------------------------------------------------------------------------
// Writes the data in the EVP_IDLookupTable object (passed in via the constructor)
// to the .cpg file. Returns the number of bytes that were written.
// (0 if an error occured).
//------------------------------------------------------------------------
int IDLookupTableData::
FlexWrite() 
  
{
  int bytes_written = 0;
  EVf_Section::FlexWrite();				// write the section header

  int max_index = LookupTable->GetMaxIds();
  bytes_written += FLWriteInt32(max_index);	// write the maximum id index

  int num_ids = LookupTable->GetNumberOfIds();
  bytes_written += FLWriteInt32(num_ids);	// write the number of ids


  // Read the data for each ID and write it to the data file.
  for (int index = 0; index <= max_index; index++)
    {
      EVP_IDLookupData* data = LookupTable->GetIdToDataContents(index);
      if (data == NULL) continue;
      
      int data_size = data->GetDataSize();
      int usage = data->GetUsageCount();
      bytes_written += FLWriteInt32(index);       // write the id value
      bytes_written += FLWriteInt32(data_size);   // write the data size
      bytes_written += FLWriteInt32(usage);	    // write the usage count
      if (data->TwoIntegerMode())
	{
	  unsigned32 data1=0,data2=0;
	  int status = data->GetData(data1, data2);
	  EV_ASSERT0(status == 0, "Invalid data in EVP_IDLookupTable object");
	  bytes_written += FLWriteInt32(data1);   // write the data1 value
	  bytes_written += FLWriteInt32(data2);   // write the data2 value

	}
      else
	{
	  const void* byte_array = data->GetData(data_size);      // get a pointer to the byte array
	  bytes_written += FLWriteInt8Array((int8*)byte_array, data_size);  // write the byte array
	}
    }
  
  
  return bytes_written;
}


//------------------------------------------------------------------------
// Displays the contens of the wftlookup object.
//------------------------------------------------------------------------
void IDLookupTableData::
DebugDump(FILE *, unsigned int) const 
  
{
  LookupTable->DebugDump();
}

//------------------------------------------------------------------------
// Returns a string which contains the name of the object.
//------------------------------------------------------------------------
const char* IDLookupTableData::
Id() const 
  
{
  return "EVP_IDLookupTable Data";
}
  





// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:









