/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include "EV_FlexFileApps.h"
#include "EV_FlexFileIO.h"
#include "mtplib/mtp_boolean.h"

#include <memory>
#include <iostream>

class VIntArray;
class VInt2dArray;

// ===============================================================================================================
// The following macros are used in the FlexRead methods. These macros allow the exiting code to check for an
// error in the decompression, and abort the FlexRead with an error status. 
// ===============================================================================================================



#define FLReadInt8(data) FLreadInt8(data); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadInt16(data) FLreadInt16(data); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadInt32(data) FLreadInt32(data); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadInt64(data)  FLreadInt64(data); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadFloat(data) FLreadFloat(data); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadDouble(data) FLreadDouble(data); if(fileio->GetBlockSize() == -1) return -1;

#define FLReadInt8Array(data, num_elements) FLreadInt8Array(data, num_elements); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadInt16Array(data, num_elements) FLreadInt16Array(data, num_elements); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadInt32Array(data, num_elements) FLreadInt32Array(data, num_elements); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadInt64Array(data, num_elements) FLreadInt64Array(data, num_elements); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadFloatArray(data, num_elements) FLreadFloatArray(data, num_elements); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadDoubleArray(data, num_elements) FLreadDoubleArray(data, num_elements); if(fileio->GetBlockSize() == -1) return -1;


#define FLReadString(str, buf_len) FlReadString (str, buf_len, false); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadStringCB(str, buf_len) FlReadString (str, buf_len, true); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadVIntArray(data) FlReadVIntArray(data); if(fileio->GetBlockSize() == -1) return -1;
#define FLInitVIntArray(data) FlInitVIntArray(data); if(fileio->GetBlockSize() == -1) return -1;
#define FLReadVInt2dBlock(data) FlReadVInt2dBlock(data); if(fileio->GetBlockSize() == -1) return -1;
#define FLInitVInt2dBlock(data) FlInitVInt2dBlock(data); if(fileio->GetBlockSize() == -1) return -1;



const char* GetSectionName(EVf_Section_ID);

class EVf_FlexFile;
class EVf_Section
{
public:

  // --------------------------------------------------------------------
  // Constructor for EVf_Section object. wr_mode specifies whether the
  // data in this section should be written with () or without 
  // compression
  // --------------------------------------------------------------------
  EVf_Section(EVf_Section_ID section_id, EVf_WriteMode wr_mode = EVf_DefaultWriteMode); 


  // --------------------------------------------------------------------
  // Constructor for EVf_Section object (used by internal objects, TOC, VTOC 
  // etc. wr_mode specifies whether the data in this section should be written 
  // with () or without  compression
  // --------------------------------------------------------------------
  EVf_Section(EVf_Section_ID section_id, std::shared_ptr<std::iostream> fp, EVf_FlexFile* ff,
	      EVf_WriteMode wr_mode = EVf_DefaultWriteMode); 
  
  // --------------------------------------------------------------------
  // Destructor for EVf_Section object
  // --------------------------------------------------------------------
  virtual ~EVf_Section();

  

  // --------------------------------------------------------------------
  // Returns the contents of the user defined Value1 data member
  // --------------------------------------------------------------------
  int GetValue1() const;


  // --------------------------------------------------------------------
  // Returns the contents of the user defined Value2 data member
  // --------------------------------------------------------------------
  int GetValue2() const;
  

  // --------------------------------------------------------------------
  // Returns the Write mode for this section
  // --------------------------------------------------------------------
  EVf_WriteMode GetWriteMode() { return write_mode; }

  //=================================================================
  //     Methods to retrieve section object data
  //=================================================================
  
  // --------------------------------------------------------------------
  // Returns a string with the name of the Section (SectionID type)
  // --------------------------------------------------------------------
  const char* GetSectionName() const;

  // --------------------------------------------------------------------
  // Returns the SectionID for this section.
  // --------------------------------------------------------------------
  EVf_Section_ID GetSectionId() const;

  // --------------------------------------------------------------------
  // Returns the disk size for this section (user_data size + EVf_Section
  // size.
  // --------------------------------------------------------------------
  int GetSectionSize() const;

  // --------------------------------------------------------------------
  // Returns the disk size for this section (user_data size only)
  // --------------------------------------------------------------------
  int GetDataSize() const;

  // --------------------------------------------------------------------
  // Returns number of unused bytes of disk space for this section
  // --------------------------------------------------------------------
  int GetUnusedBytes() const;

  // --------------------------------------------------------------------
  // Sets the contents of the user defined Value1 data member
  // --------------------------------------------------------------------
  void SetValue1(int);

  // --------------------------------------------------------------------
  // Sets the contents of the user defined Value2 data member
  // --------------------------------------------------------------------
  void SetValue2(int);
  

  // The EVf_FlexTest class is used for testing the flexfile object. 
  // it will have access to all the data members of this object so
  // it can verify propper operation of the object.
  friend class EVf_FlexTest;

  // --------------------------------------------------------------------
  // Reads the User Data contents from the file.
  // --------------------------------------------------------------------
  virtual int FlexRead();

  // --------------------------------------------------------------------
  // Returns the revision number of the section
  // --------------------------------------------------------------------
  int GetSectionRevision();


  // --------------------------------------------------------------------
  // This method is called after all the data in a pin section has been read.
  // (pin data is stored contiguously on the disk so seeks do not have to be
  // done between pins). This method checks to see if there is extra data on 
  // the disk that needs to be read to finish the section (The deflate method 
  // will occasionally  write a couple of extra bytes on the disk). This should
  // be called with EXTREME caution, it should only be used by methods that read
  // pin data directly off the disk durring pattern load. These functions directly
  // access the data on the disk using FLRead after calling ReadPinDataHeader.
  // --------------------------------------------------------------------
  void FLFinshSectionRead();

  // --------------------------------------------------------------------
  // Access to the parent flex file
  // --------------------------------------------------------------------
  EVf_FlexFile *GetFlexFile ();


  // --------------------------------------------------------------------
  // Write an Int8 to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteNInt8(signed char data) { return fileio->FLWriteNInt8(data); }
  
  // --------------------------------------------------------------------
  // Write an Int16 to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file .
  // --------------------------------------------------------------------
  int FLWriteNInt16(short data) { return fileio->FLWriteNInt16(data); }

  // --------------------------------------------------------------------
  // Write an Int32 to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file .
  // --------------------------------------------------------------------
  int FLWriteNInt32(int data) { return fileio->FLWriteNInt32(data); }
  
  // --------------------------------------------------------------------
  // Write an int64_t to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file .
  // --------------------------------------------------------------------
  int FLWriteNInt64(int64_t data) { return fileio->FLWriteNInt64(data); }
  
  // --------------------------------------------------------------------
  // Write an float to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file .
  // --------------------------------------------------------------------
  int FLWriteNFloat(float data) { return fileio->FLWriteNFloat(data); }
  
  // --------------------------------------------------------------------
  // Write an double to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file .
  // --------------------------------------------------------------------
  int FLWriteNDouble(double data) { return fileio->FLWriteNDouble(data); }


  // --------------------------------------------------------------------
  // Write an Int8 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteInt8(signed char data) { return fileio->FLWriteInt8(data); }

  // --------------------------------------------------------------------
  // Write an Int16 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteInt16(short data) { return fileio->FLWriteInt16(data); }

  // --------------------------------------------------------------------
  // Write an Int32 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteInt32(int data) { return fileio->FLWriteInt32(data); }

  // --------------------------------------------------------------------
  // Write an int64_t to the flex file based on the compression mode. Returns
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteInt64(int64_t data) { return fileio->FLWriteInt64(data); }

  // --------------------------------------------------------------------
  // Write an float to the flex file based on the compression mode. Returns
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteFloat(float data) { return fileio->FLWriteFloat(data); }

  // --------------------------------------------------------------------
  // Write an double to the flex file based on the compression mode. Returns
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteDouble(double data) { return fileio->FLWriteDouble(data); }
  

  //======================================================================================
  // Write Array methods
  //======================================================================================

  // --------------------------------------------------------------------
  // Write an array of Int8s to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteNInt8Array(signed char* data, int num_elements) { return fileio->FLWriteNInt8Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Write an array of Int16s to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteNInt16Array(short* data, int num_elements) { return fileio->FLWriteNInt16Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Write an array of Int32s to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteNInt32Array(int* data, int num_elements) { return fileio->FLWriteNInt32Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Write an array of int64_ts to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteNInt64Array(int64_t* data, int num_elements) { return fileio->FLWriteNInt64Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Write an array of floats to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteNFloatArray(float* data, int num_elements) { return fileio->FLWriteNFloatArray(data, num_elements); }

  // --------------------------------------------------------------------
  // Write an array of doubles to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteNDoubleArray(double* data, int num_elements) { return fileio->FLWriteNDoubleArray(data, num_elements); }

  // --------------------------------------------------------------------
  // Write an array of Int8s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of signed chars. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  int FLWriteInt8Array(const signed char* data, int num_elements) { return fileio->FLWriteInt8Array(data, num_elements); }
  
  // --------------------------------------------------------------------
  // Write an array of Int16s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of shorts. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  int FLWriteInt16Array(short* data, int num_elements) { return fileio->FLWriteInt16Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Write an array of Int16s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of shorts. The return value is the number of bytes written 
  // to the file. Data written will always be in BigEndian format.
  // --------------------------------------------------------------------
  int FLWriteInt16Array_Native(short* data, int num_elements) { return fileio->FLWriteInt16Array_Native(data, num_elements); }

  // --------------------------------------------------------------------
  // Write an array of Int32s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of ints. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  int FLWriteInt32Array(int* data, int num_elements) { return fileio->FLWriteInt32Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Write an array of int64_ts to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of int64_ts. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  int FLWriteInt64Array(int64_t* data, int num_elements) { return fileio->FLWriteInt64Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Write an array of floats to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of floats. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  int FLWriteFloatArray(float* data, int num_elements) { return fileio->FLWriteFloatArray(data, num_elements); }

  // --------------------------------------------------------------------
  // Write an array of doubles to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of doubles. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  int FLWriteDoubleArray(double* data, int num_elements) { return fileio->FLWriteDoubleArray(data, num_elements); }



  //======================================================================================
  // Flex file read methods, each method is for a specific data type. This
  // is required so the proper byte swapping can be done before writing the
  // data based on the CPU architecture the file is created for.
  //======================================================================================


  //======================================================================================
  // Read simple type methods
  //======================================================================================


  // --------------------------------------------------------------------
  // Read uncompressed signed char from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  int FLReadNInt8 (signed char& data) { return fileio->FLReadNInt8(data); }

  // --------------------------------------------------------------------
  // Read uncompressed short from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  int FLReadNInt16 (short& data) { return fileio->FLReadNInt16(data); }

  // --------------------------------------------------------------------
  // Read uncompressed int from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
   int FLReadNInt32 (int& data) { return fileio->FLReadNInt32(data); }

  // --------------------------------------------------------------------
  // Read uncompressed int64_t from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
   int FLReadNInt64 (int64_t& data) { return fileio->FLReadNInt64(data); }

  // --------------------------------------------------------------------
  // Read uncompressed float from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
   int FLReadNFloat (float& data) { return fileio->FLReadNFloat(data); }

  // --------------------------------------------------------------------
  // Read uncompressed double from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  int FLReadNDouble (double& data) { return fileio->FLReadNDouble(data); }



  // --------------------------------------------------------------------
  // Read an signed char from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadInt8 (signed char& data) { return fileio->FLreadInt8(data); }

  // --------------------------------------------------------------------
  // Read an short from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadInt16 (short& data) { return fileio->FLreadInt16(data); }

  // --------------------------------------------------------------------
  // Read an int from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadInt32 (int& data) { return fileio->FLreadInt32(data); }

  // --------------------------------------------------------------------
  // Read an int64_t from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadInt64 (int64_t& data) { return fileio->FLreadInt64(data); }

  // --------------------------------------------------------------------
  // Read an float from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadFloat (float& data) { return fileio->FLreadFloat(data); }

  // --------------------------------------------------------------------
  // Read an double from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadDouble (double& data) { return fileio->FLreadDouble(data); }


  //======================================================================================
  // Read array methods
  //======================================================================================

  // --------------------------------------------------------------------
  // Read an an array of uncompressed signed chars from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLReadNInt8Array (signed char* data, int num_elements) { return fileio->FLReadNInt8Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Read an an array of uncompressed shorts from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLReadNInt16Array (short* data, int num_elements) { return fileio->FLReadNInt16Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Read an an array of uncompressed ints from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLReadNInt32Array (int* data, int num_elements) { return fileio->FLReadNInt32Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Read an an array of uncompressed int64_ts from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLReadNInt64Array (int64_t* data, int num_elements) { return fileio->FLReadNInt64Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Read an an array of uncompressed floatss from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLReadNFloatArray (float* data, int num_elements) { return fileio->FLReadNFloatArray(data, num_elements); }

  // --------------------------------------------------------------------
  // Read an an array of uncompressed doubles from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLReadNDoubleArray (double* data, int num_elements) { return fileio->FLReadNDoubleArray(data, num_elements); }

  // --------------------------------------------------------------------
  // Read an an array of signed chars from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadInt8Array (signed char* data, int num_elements) { return fileio->FLreadInt8Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Read an an array of shorts from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadInt16Array (short* data, int num_elements) { return fileio->FLreadInt16Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Read an an array of shorts from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file. Data read will always be
  // in BigEndian format.
  // --------------------------------------------------------------------
  int FLreadInt16Array_Native (short* data, int num_elements) { return fileio->FLreadInt16Array_Native(data, num_elements); }

  // --------------------------------------------------------------------
  // Read an an array of ints from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadInt32Array (int* data, int num_elements) { return fileio->FLreadInt32Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Read an an array of int64_ts from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadInt64Array (int64_t* data, int num_elements) { return fileio->FLreadInt64Array(data, num_elements); }

  // --------------------------------------------------------------------
  // Read an an array of floats from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadFloatArray (float* data, int num_elements) { return fileio->FLreadFloatArray(data, num_elements); }

  // --------------------------------------------------------------------
  // Read an an array of doubles from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadDoubleArray (double* data, int num_elements) { return fileio->FLreadDoubleArray(data, num_elements); }


  // --------------------------------------------------------------------
  // Returns the Cpu Architecture this file was created for.
  // --------------------------------------------------------------------
  EVf_FileArch GetFileArch();

  // --------------------------------------------------------------------
  // Sets write mode : use with extreme caution
  // --------------------------------------------------------------------
  void SetWriteMode(EVf_WriteMode wr_mode);


protected:

  EVf_WriteMode   write_mode;     // How to write the data to the file (normal, compressed) 

  std::shared_ptr<std::iostream> file_ptr; // used by FLWrite and FLRead to write to the flex file
  EVf_FlexFile*   flexfile;            // pointer to the parent flexfile object
  EVf_FlexFileIO* fileio;              // object used to read/write flex file data


  //=================================================================
  //     Virtual functions
  //=================================================================
  
  // --------------------------------------------------------------------
  // Write the user data contents to the file.
  // --------------------------------------------------------------------
  virtual int FlexWrite();



  // --------------------------------------------------------------------
  // Displays the contents of the user data
  // --------------------------------------------------------------------
  virtual void DebugDump(FILE* fp=stderr, unsigned int indent = 0) const ;

  // --------------------------------------------------------------------
  // returns a string which represents the user data object, used by the
  // DebugDump method.
  // --------------------------------------------------------------------
  virtual const char* Id() const;

  //=================================================================
  //    File I/O functions
  //=================================================================
  
  
  // --------------------------------------------------------------------
  // Reads the size information for the VIntArray from the
  // flex file, and Initializes the elements to 0.
  // --------------------------------------------------------------------
  // 32_to_64_porting
  int FlInitVIntArray(VIntPtrArray* data);

  // --------------------------------------------------------------------
  // Read the VIntArray from the flex file. Returns the
  // number of bytes read.
  // --------------------------------------------------------------------
  int FlReadVIntArray(VIntArray* data);

  // --------------------------------------------------------------------
  // Read the VInt2dArray from the flex file. Returns the
  // number of bytes read.
  // --------------------------------------------------------------------
  int FlReadVInt2dArray(VInt2dArray* data);

  // --------------------------------------------------------------------
  // Reads a string from the flex file. If the file is an older revision
  // (2 or less) the string is padded to a 4 byte boundry. If buffer size
  // == -1, the string buffer will be created also.
  // --------------------------------------------------------------------
  int FlReadString(char*& data, int buffer_sizea, bool createBuffer);
  
  // --------------------------------------------------------------------
  // Reads the size information for the VInt2dArray from
  // the flex file and initializes the data elements to 0.
  // Returns the number of bytes read.
  // --------------------------------------------------------------------
  int FlInitVInt2dArray(VInt2dArray* data);

  // --------------------------------------------------------------------
  // Read the VInt2dArray from the flex file. Returns the
  // number of bytes read. (this array must be of the format 
  // where all the columns are the same size)
  // --------------------------------------------------------------------
  int FlReadVInt2dBlock(VInt2dArray* data);

  // --------------------------------------------------------------------
  // Reads the size information for the VInt2dArray from
  // the flex file and initializes the data elements to 0.
  // Returns the number of bytes read.(this array must be 
  // of the format where all the columns are the same size)
  // --------------------------------------------------------------------
  // 32_to_64_porting
  int FlInitVInt2dBlock(VIntPtr2dArray* data);

  // --------------------------------------------------------------------
  // Writes the size information for the VIntArray to the
  // flex file. Returns the number of bytes that were 
  // written.
  // --------------------------------------------------------------------
  // 32_to_64_porting
  int FLWriteVIntArraySizes(VIntPtrArray* data);

  // --------------------------------------------------------------------
  // Writes a VIntArray to the flex file. Returns the
  // number of bytes that were written.
  // --------------------------------------------------------------------
  int FLWriteVIntArray(VIntArray* data);

  // --------------------------------------------------------------------
  // Writes a VInt2dArray to the flex file. Returns the
  // number of bytes that were written.
  // --------------------------------------------------------------------
  int FLWriteVInt2dArray(VInt2dArray* data);

  // --------------------------------------------------------------------
  // Writes the size information for the VInt2dArray to the
  // flex file. Returns the number of bytes that were 
  // written.
  // --------------------------------------------------------------------
  int FLWriteVInt2dArraySizes(VInt2dArray* data);

  // --------------------------------------------------------------------
  // Writes a VInt2dArray to the flex file. Returns the
  // number of bytes that were written.(this array must be of the format 
  // where all the columns are the same size)
  // --------------------------------------------------------------------
  int FLWriteVInt2dBlock(VInt2dArray* data);

  // --------------------------------------------------------------------
  // Writes the size information for the VInt2dArray to the
  // flex file. Returns the number of bytes that were 
  // writte.(this array must be of the format where all the columns 
  // are the same size)
  // --------------------------------------------------------------------
  // 32_to_64_porting
  int FLWriteVInt2dBlockSizes(VIntPtr2dArray* data);
  




  //=================================================================
  //    internal functions
  //=================================================================


  // --------------------------------------------------------------------
  // Returns the Offset (Seek key) in the file where this section is
  // located.
  // --------------------------------------------------------------------
  bytes GetOffset() const;
  
  // --------------------------------------------------------------------
  // Sets the offset (seek key) for this section in the file.
  // --------------------------------------------------------------------
  void SetOffset(int at);
  
  // --------------------------------------------------------------------
  // Sets the disk_data_size data member. This is the total disk size in
  // bytes that are used by this section (size of user data + size of 
  // EVf_Section data that is written to the file).
  // --------------------------------------------------------------------
  void SetSectionSize(int sz);

  // --------------------------------------------------------------------
  // Sets the number of unused bytes in this section
  // --------------------------------------------------------------------
  void SetUnusedBytes(int unb) { unused_bytes = unb; }

  // --------------------------------------------------------------------
  // Initializes the section size and block_size to 0.
  // --------------------------------------------------------------------
  void InitSectionSize();

  void InitBlockSize();

  // --------------------------------------------------------------------
  // Returns the block size
  // --------------------------------------------------------------------
  int GetBlockSize();

  // --------------------------------------------------------------------
  // Update the size of this section, also update the unused_bytes section
  // of the free list. For example, if the section size was 200 (size of 
  // section on disk) and the new size is 300 (size of block available),
  // the unused_bytes will be incremented by 100.
  // --------------------------------------------------------------------
  void UpdateSectionSize(int new_size);

  // --------------------------------------------------------------------
  // Returns the size of the header section that is written to the disk.
  // This is the size of the EVf_Section::FlexWrite data. The data includes
  // the section_id, disk_data_size, value1, value2 and unused_bytes.
  // --------------------------------------------------------------------
  static int  GetBaseSectionSize();

  // --------------------------------------------------------------------
  // Sets the AutoInit flag in the section. This will cause the inflateEnd
  // to be automatically called by the destructor if it is required.
  // --------------------------------------------------------------------
  void SetAutoInit() { auto_init = TRUE; }

  // --------------------------------------------------------------------
  // Reset Zlib compression buffer.
  // --------------------------------------------------------------------
  void InflateReset() { fileio->InflateReset(); }
  
 friend class EVf_FlexFile;
 friend class EVf_FlexToc;
 friend class EVf_FlexVToc;

private:
  
  
  //    This structure forms the sections header & is partially written to disk.
  //    The order of the 1st 4 items is important. The EVf_Section::FlexRead() and 
  //    FlexWrite() methods read and write these 8 values, one at a time (!), via
  //    fwrite, in the order showen below. Each value is 4 bytes on the Sun.
  //      
  //    For special purposes like the pattern loader, you can fread() them in. On the
  //    Sun the 4 values fall contigiously. 

  EVf_Section_ID    section_id;     // id of this section
  int               disk_data_size; // number of bytes in block for this section
  int               value1;         // A users value 
  int               value2;         // A users value 
  bytes             offset;         // location of this section in the file (seek key) 
  int               unused_bytes;   // number of unused bytes in the block for this section
  int               auto_init;      // TRUE if the compression was automatically initialized
                                    // the destructor will call inflateEnd if needed.


private:

  // --------------------------------------------------------------------
  // Sets a pointer to the compression object. This is called from the 
  // FlexFile object after it has created the buffers for compression/decompression.
  // Only the buffers that are required (based on the mode) will be created.
  // I.E., if in ReadOnly mode, only the decompression buffer will be created.
  // --------------------------------------------------------------------
  void InitializeCompressionObjs(z_stream* comp_buffer, char* decompress_buffer, 
				 char* compress_buffer, int size) 
  { 
    fileio->InitializeCompressionObjs(comp_buffer, decompress_buffer, compress_buffer, size);
  }

  // --------------------------------------------------------------------
  // Initialize the object to compress the section. This will be 
  // called by the SubmitSection method of the Toc, prior to calling
  // the FlexWrite Method.
  // --------------------------------------------------------------------
  void InitCompression () { fileio->InitCompression(); }


  // --------------------------------------------------------------------
  // Initialize the decompression buffer prior to decompressing a
  // Flex file section. This method is called by the RetrieveSection
  // method of the Toc object, prior to calling the FlexRead method.
  // --------------------------------------------------------------------
  void InitDecompression () { fileio->InitDecompression(); }


  // --------------------------------------------------------------------
  // Compresses the data in buffer, and then writes it to the
  // flex file. Returns the number of uncompressed bytes that
  // were written.
  // --------------------------------------------------------------------
  int WriteCompressedData (const void* buffer, int buffer_len) { return fileio->WriteCompressedData(buffer, buffer_len); }

  // --------------------------------------------------------------------
  // Flushes the rest of the compressed data to the file. 
  // This will be called automatically in the SubmitSection method
  // of the Toc object, after the FlexWrite method is called.
  // --------------------------------------------------------------------
  int FlushCompressedData () { return fileio->FlushCompressedData(); }
  
  // --------------------------------------------------------------------
  // Reads buffer_size (uncompressed bytes) from the file. This is
  // done by decompressing the block and returning the requested
  // number of bytes from the decompressed buffer.
  // --------------------------------------------------------------------
  int ReadCompressedData (char* buffer, int buffer_size) { return fileio->ReadCompressedData(buffer, buffer_size); }


  // --------------------------------------------------------------------
  // Sets the FilePtr data member of the EVf_Section object.
  // --------------------------------------------------------------------
  void SetFilePtr(std::shared_ptr<std::iostream> fileid) { file_ptr = fileid; }

  // --------------------------------------------------------------------
  // Sets the flexfile data member of the object
  // --------------------------------------------------------------------
  void SetFlexFileObj(EVf_FlexFile* ff);

  // --------------------------------------------------------------------
  // Writes the section to the specified file offset, if the offset is -1
  // the section will be written at the end of the file. If replace is TRUE,
  // and offset >= 0, section will be writen at offset, if replace is FALSE,
  // will attempt to fit section in free space, or update header at offset.
  // Returns the size of the section data actually written
  // --------------------------------------------------------------------
  int WriteSection(int replace, int& offset, EVf_UpdateMode update_mode, int force_write = FALSE);

  // --------------------------------------------------------------------
  // Preforms the Write/Update of the section to the flex file. This method
  // calls WriteSection, updates the freelist, modifies unused_bytes, total_bytes.
  // --------------------------------------------------------------------
  int FLWriteSection (int section_exists,  EVf_UpdateMode update_mode, int writing_toc = FALSE);

  // --------------------------------------------------------------------
  // writes the section header info to the offset contained in the section.
  // --------------------------------------------------------------------  
  void UpdateSectionHeader(EVf_UpdateMode update_mode, int force_write = FALSE);
  
  

};
inline void              EVf_Section::SetValue1(int n)          { value1 = n; };
inline int               EVf_Section::GetValue1() const         { return value1; };
inline void              EVf_Section::SetValue2(int v)          { value2 = v; };
inline int               EVf_Section::GetValue2() const         { return value2; };
inline const char*       EVf_Section::Id() const                { return "EVf_Section"; };
inline void              EVf_Section::SetSectionSize(int sz)    { disk_data_size = sz; };
inline void              EVf_Section::InitSectionSize()         { disk_data_size = 0;};
inline void              EVf_Section::InitBlockSize()           { fileio->InitBlockSize();};
inline int               EVf_Section::GetBlockSize()            { return fileio->GetBlockSize(); };
inline void              EVf_Section::SetOffset(int at)         { offset = at; };
inline bytes             EVf_Section::GetOffset() const         { return offset; };
inline EVf_Section_ID    EVf_Section::GetSectionId() const      { return section_id; };
inline int               EVf_Section::GetSectionSize()const     { return disk_data_size; };
inline int               EVf_Section::GetUnusedBytes()const     { return unused_bytes; };
inline const char*       EVf_Section::GetSectionName() const    { return ::GetSectionName(section_id);};
inline EVf_FlexFile *	   EVf_Section::GetFlexFile ()		        { return flexfile; };





 







