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

class EVf_FlexFile;

#include <sys/types.h>

enum EVf_WriteMode {
  EVf_WriteNormal,       // write data without compression
  EVf_WriteCompressed,   // write data compressed with zlib
  EVf_ltxzipCompressed   // write data compressed with ltxzip.
};

#define  EVf_DefaultWriteMode EVf_WriteCompressed

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.


#include <zlib.h>
#include <stdio.h>
#include <vector>
#include <fstream>
#include <memory>
#include <iostream>
#include <EV_FlexSection.h>

#define EVF_LITTLE_ENDIAN 123
#define EVF_BIG_ENDIAN 321


#define CPU_ARCHITECTURE EVF_LITTLE_ENDIAN

enum EVf_FileArch {
  EVf_BigEndian = -1,
  EVf_LittleEndian = 0,
  EVf_Native = 1
};

class ltxzip;		// forward reference

//------------------------------------------------------------------------
// This class contains methods to read and write from the flex file.
// Every file IO call for the flex file object must go through this
// object. The services provided will allow data to be written to the
// uncompressed, compressed with zlib, or compressed with ltxzip. These
// methods will also handle the byte swapping requirements to allow
// the resultant file to be CPU architechture independent.
//------------------------------------------------------------------------
class EVf_FlexFileIO {
public:
  
  //------------------------------------------------------------------------
  // Constructor for the EVf_FlexFileIO object. wr_mode specifies whether 
  // the data should be written with () or without compression
  //------------------------------------------------------------------------
    EVf_FlexFileIO (std::shared_ptr<std::iostream> fp, 
		  EVf_FlexFile* ff,
		  EVf_WriteMode wr_mode = EVf_DefaultWriteMode); 

  //------------------------------------------------------------------------
  // Destructor for the EVf_FlexFileIO object.
  //------------------------------------------------------------------------
  virtual ~EVf_FlexFileIO();


  //======================================================================================
  // Flex file write methods, each method is for a specific data type. This
  // is required so the proper byte swapping can be done before writing the
  // data based on the CPU architecture the file is created for.
  //======================================================================================


  //======================================================================================
  // Write simple type methods
  //======================================================================================

  // --------------------------------------------------------------------
  // Write an Int8 to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file and updates the disk_data_size member.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt8(signed char data) = 0;

  // --------------------------------------------------------------------
  // Write an Int16 to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt16(short data) = 0;

  // --------------------------------------------------------------------
  // Write an Int32 to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt32(int data) = 0;

  // --------------------------------------------------------------------
  // Write an int64_t to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt64(int64_t data) = 0;

  // --------------------------------------------------------------------
  // Write an float to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNFloat(float data) = 0;

  // --------------------------------------------------------------------
  // Write an double to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNDouble(double data) = 0;


  // --------------------------------------------------------------------
  // Write an Int8 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt8(signed char data) = 0;

  // --------------------------------------------------------------------
  // Write an Int16 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt16(short data) = 0;

  // --------------------------------------------------------------------
  // Write an Int32 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt32(int data) = 0;

  // --------------------------------------------------------------------
  // Write an int64_t to the flex file based on the compression mode. Returns
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt64(int64_t data) = 0;

  // --------------------------------------------------------------------
  // Write an float to the flex file based on the compression mode. Returns
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteFloat(float data) = 0;

  // --------------------------------------------------------------------
  // Write an double to the flex file based on the compression mode. Returns
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteDouble(double data) = 0;


  //======================================================================================
  // Write Array methods
  //======================================================================================

  // --------------------------------------------------------------------
  // Write an array of Int8s to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt8Array(signed char* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Write an array of Int16s to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt16Array(short* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Write an array of Int32s to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt32Array(int* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Write an array of int64_ts to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt64Array(int64_t* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Write an array of floats to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNFloatArray(float* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Write an array of doubles to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNDoubleArray(double* data, int num_elements) = 0;


  // --------------------------------------------------------------------
  // Write an array of Int8s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of signed chars. The return value is the number of bytes written 
  // to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt8Array(const signed char* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Write an array of Int16s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of shorts. The return value is the number of bytes written 
  // to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt16Array(short* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Write an array of Int32s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of ints. The return value is the number of bytes written 
  // to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt32Array(int* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Write an array of int64_ts to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of int64_ts. The return value is the number of bytes written 
  // to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt64Array(int64_t* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Write an array of floats to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of floats. The return value is the number of bytes written 
  // to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteFloatArray(float* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Write an array of doubles to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of doubles. The return value is the number of bytes written 
  // to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteDoubleArray(double* data, int num_elements) = 0;




  // --------------------------------------------------------------------
  // Write an Int16 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  int FLWriteInt16_BE(short data);

  // --------------------------------------------------------------------
  // Write an array of Int16s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of shorts. The return value is the number of bytes written 
  // to the file.
  // --------------------------------------------------------------------
  int FLWriteInt16Array_Native(short* data, int num_elements);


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
  virtual int FLReadNInt8 (signed char& data) = 0;

  // --------------------------------------------------------------------
  // Read uncompressed short from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt16 (short& data) = 0;

  // --------------------------------------------------------------------
  // Read uncompressed int from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt32 (int& data) = 0;

  // --------------------------------------------------------------------
  // Read uncompressed int64_t from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt64 (int64_t& data) = 0;

  // --------------------------------------------------------------------
  // Read uncompressed float from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNFloat (float& data) = 0;

  // --------------------------------------------------------------------
  // Read uncompressed double from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNDouble (double& data) = 0;



  // --------------------------------------------------------------------
  // Read an signed char from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt8 (signed char& data) = 0;

  // --------------------------------------------------------------------
  // Read an short from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt16 (short& data) = 0;

  // --------------------------------------------------------------------
  // Read an int from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt32 (int& data) = 0;

  // --------------------------------------------------------------------
  // Read an int64_t from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt64 (int64_t& data) = 0;

  // --------------------------------------------------------------------
  // Read an float from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadFloat (float& data) = 0;

  // --------------------------------------------------------------------
  // Read an double from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadDouble (double& data) = 0;


  //======================================================================================
  // Read array methods
  //======================================================================================


  // --------------------------------------------------------------------
  // Read an an array of uncompressed signed chars from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt8Array (signed char* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Read an an array of uncompressed shorts from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt16Array (short* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Read an an array of uncompressed ints from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt32Array (int* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Read an an array of uncompressed int64_ts from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt64Array (int64_t* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Read an an array of uncompressed floatss from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNFloatArray (float* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Read an an array of uncompressed doubles from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNDoubleArray (double* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Read an an array of signed chars from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt8Array (signed char* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Read an an array of shorts from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt16Array (short* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Read an an array of ints from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt32Array (int* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Read an an array of int64_ts from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt64Array (int64_t* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Read an an array of floats from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadFloatArray (float* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Read an an array of doubles from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadDoubleArray (double* data, int num_elements) = 0;

  // --------------------------------------------------------------------
  // Reset Zlib compression buffer.
  // --------------------------------------------------------------------
  void InflateReset();


  // --------------------------------------------------------------------
  // Read an an array of shorts from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  int FLreadInt16Array_Native (short* data, int num_elements);



  static short SwapTwoBytes(short value1);
  static int SwapFourBytes(int value1);
  static int64_t SwapEightBytes(int64_t value1);

  void WR_BE_INT16(short& value); 
  void RD_BE_INT16(short& value) { WR_BE_INT16(value); } 
  void WR_BE_INT32(int& value); 
  void RD_BE_INT32(int& value) { WR_BE_INT32(value); } 
  void WR_BE_INT64(int64_t& value); 
  void RD_BE_INT64(int64_t& value) { WR_BE_INT64(value); } 
  void WR_BE_FLOAT(float& value); 
  void RD_BE_FLOAT(float& value) { WR_BE_FLOAT(value); } 
  void WR_BE_DOUBLE(double& value); 
  void RD_BE_DOUBLE(double& value) { WR_BE_DOUBLE(value); } 

  void WR_LE_INT16(short& value); 
  void RD_LE_INT16(short& value) { WR_LE_INT16(value); } 
  void WR_LE_INT32(int& value); 
  void RD_LE_INT32(int& value) { WR_LE_INT32(value); } 
  void WR_LE_INT64(int64_t& value); 
  void RD_LE_INT64(int64_t& value) { WR_LE_INT64(value); } 
  void WR_LE_FLOAT(float& value); 
  void RD_LE_FLOAT(float& value) { WR_LE_FLOAT(value); } 
  void WR_LE_DOUBLE(double& value); 
  void RD_LE_DOUBLE(double& value) { WR_LE_DOUBLE(value); }

  // --------------------------------------------------------------------
  // Initialize block size data member. This value contains the number
  // of bytes, read from the file, or written to the file.
  // --------------------------------------------------------------------
  void InitBlockSize() { block_size = 0; }

  // --------------------------------------------------------------------
  // sets block size data member to represent a read error.
  // --------------------------------------------------------------------
  void BlockReadError() { block_size = -1; }


  // --------------------------------------------------------------------
  // Returns the number of bytes read from/ or written to the file.
  // --------------------------------------------------------------------
  int  GetBlockSize () { return block_size; }

  // --------------------------------------------------------------------
  // Set the current write mode.
  // --------------------------------------------------------------------
  void SetWriteMode(EVf_WriteMode wr_mode) { write_mode = wr_mode; }

protected:

  // --------------------------------------------------------------------
  // Access to the parent flex file
  // --------------------------------------------------------------------
  EVf_FlexFile *GetFlexFile ();


  EVf_WriteMode  write_mode;     // How to write the data to the file (normal, compressed) 
  std::shared_ptr<std::iostream> file_ptr;       // used by FLWrite and FLRead to write to the flex file
  EVf_FlexFile*  flexfile;       // pointer to the parent flexfile object


 //=================================================================
  // The following variables are used to buffer the uncompressed data
  // after it has been read from the file. The WriteCompressedData and 
  // FlushCompressedData methods will cause a size and data block to 
  // be written to the file whenever the compressed data buffer fills 
  // up. The FlushCompressedData method will force the remaining data 
  // and its size to be written to the file. When ReadCompressedData is 
  // called if the dcbuffer (decompressed data buffer) is empty a block 
  // of compressed data  will be read in and decompressed into the dcbuffer.
  // ReadCompressedData will then copy the requested amount of data 
  // into the users buffer and update the next_out pointer and
  // the available_input amount.
  //=================================================================

  z_stream*  zbuffer;         // pointer to the object that does the data compression 
                              // This object lives in the EVf_FlexFile object

  ltxzip*    zipbuffer;       // zipbuffer is used for ltxzip compression.
                              // This object lives int eh EVf_FlexFile object.

  char*      obuffer;         // used to store the compressed data during compression.
                              // This buffer lives in the EV_FlexFile object.

  char*      dcbuffer;        // used by FLRead when reading compressed data from
                              // the flex file. This buffer contains the uncompressed
                              // data that has been read for this section. The actual
                              // buffer lives in the EV_FlexFile object

  int        obj_buffer_size; // size of the input and output buffers

  int        dcbuffer_avail;  // contains the number of decompressed bytes that are currently
                              // in the dcbuffer

  char*      dcbuffer_next;   // contains a pointer to the next data to be used to fill
                              // the user buffer.

protected:

  int        block_size;      // contains the size of the data that was written
                              // between by the FlexWrite call



  // --------------------------------------------------------------------
  // Write data to the flex file (writes compressed or uncompressed based
  // on the write mode for this section). Returns the number of bytes 
  // written to the file and updates the disk_data_size member.
  // --------------------------------------------------------------------
  int  FLWrite(const void* buf, int len);

  // --------------------------------------------------------------------
  // Write data to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file and updates the disk_data_size member.
  // --------------------------------------------------------------------
  int  FLWriteN(const void* buf, int len);


  // --------------------------------------------------------------------
  // Read data from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  int  FLRead (void* buf, int len);

  // --------------------------------------------------------------------
  // Read uncompressed data from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  int  FLReadN (void* buf, int len);

friend class EVf_Section;
friend class EVf_FlexFile;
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
    if (zbuffer == NULL)
      {
	zbuffer = comp_buffer;
	obuffer = compress_buffer;
	dcbuffer = decompress_buffer;
	obj_buffer_size =  size;
      }
  }

  // --------------------------------------------------------------------
  // Initialize the object to compress the section. This will be 
  // called by the SubmitSection method of the Toc, prior to calling
  // the FlexWrite Method.
  // --------------------------------------------------------------------
  void InitCompression () ;


  // --------------------------------------------------------------------
  // Initialize the decompression buffer prior to decompressing a
  // Flex file section. This method is called by the RetrieveSection
  // method of the Toc object, prior to calling the FlexRead method.
  // --------------------------------------------------------------------
  void InitDecompression (); 


  // --------------------------------------------------------------------
  // Compresses the data in buffer, and then writes it to the
  // flex file. Returns the number of uncompressed bytes that
  // were written.
  // --------------------------------------------------------------------
  int WriteCompressedData (const void* buffer, int buffer_len);

  // --------------------------------------------------------------------
  // Flushes the rest of the compressed data to the file. 
  // This will be called automatically in the SubmitSection method
  // of the Toc object, after the FlexWrite method is called.
  // --------------------------------------------------------------------
  int FlushCompressedData ();
  
  // --------------------------------------------------------------------
  // Reads buffer_size (uncompressed bytes) from the file. This is
  // done by decompressing the block and returning the requested
  // number of bytes from the decompressed buffer.
  // --------------------------------------------------------------------
  int ReadCompressedData (char* buffer, int buffer_size);


  // --------------------------------------------------------------------
  // Sets the FilePtr data member of the EVf_Section object.
  // --------------------------------------------------------------------
  void SetFilePtr(std::shared_ptr<std::iostream> fileid);

  // --------------------------------------------------------------------
  // Sets the flexfile data member of the object
  // --------------------------------------------------------------------
  void SetFlexFileObj(EVf_FlexFile* ff);



};
 

inline EVf_FlexFile *EVf_FlexFileIO::GetFlexFile () { return flexfile; };
inline void EVf_FlexFileIO::SetFilePtr(std::shared_ptr<std::iostream> fileid) { file_ptr = fileid; }
inline void EVf_FlexFileIO::SetFlexFileObj(EVf_FlexFile* ff) { flexfile = ff; }




inline short EVf_FlexFileIO::SwapTwoBytes(short value1) 
{
  return ( (( (value1) >> 8) & 0x00FF) | (( (value1) << 8) & 0xFF00) );
}

inline int EVf_FlexFileIO::SwapFourBytes(int value1)
{
  return   ( (((value1) >>24) & 0x000000FF) | (((value1) >> 8) & 0x0000FF00) |
	     (((value1) << 8) & 0x00FF0000) | (((value1) << 24) & 0xFF000000) );
}

inline int64_t  EVf_FlexFileIO::SwapEightBytes(int64_t value1)
{
 return  ( (((value1) >> 56) & 0x00000000000000FFLLU) | (((value1) >> 40) & 0x000000000000FF00LLU) |
	   (((value1) >> 24) & 0x0000000000FF0000LLU) | (((value1) >> 8) &  0x00000000FF000000LLU) |
	   (((value1) << 8 ) & 0x000000FF00000000LLU) | (((value1) << 24) & 0x0000FF0000000000LLU) |
	   (((value1) << 40) & 0x00FF000000000000LLU) | (((value1) << 56) & 0xFF00000000000000LLU) );
}


union EVF_FU {
  float f;
  int i;
};

union EVF_DBL {
  double d;
  int64_t i;
};



#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
inline void EVf_FlexFileIO::WR_BE_INT16(short& value) { value = SwapTwoBytes(value);}
#else
inline void EVf_FlexFileIO::WR_BE_INT16(short&) {}
#endif


#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
inline void EVf_FlexFileIO::WR_BE_INT32(int& value) { value = SwapFourBytes(value);}
#else
inline void EVf_FlexFileIO::WR_BE_INT32(int&) {}
#endif
 

#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
inline void EVf_FlexFileIO::WR_BE_INT64(int64_t& value) { value = SwapEightBytes(value); }
#else
inline void EVf_FlexFileIO::WR_BE_INT64(int64_t&) {}
#endif


#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
inline void EVf_FlexFileIO::WR_BE_FLOAT(float& value) { EVF_FU v, v1; v.f = value; v1.i = SwapFourBytes(v.i); value = v1.f;}
#else
inline void EVf_FlexFileIO::WR_BE_FLOAT(float&) {}
#endif


#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
inline void EVf_FlexFileIO::WR_BE_DOUBLE(double& value) { EVF_DBL v, v1; v.d = value; v1.i = SwapEightBytes(v.i); value = v1.d;}
#else
inline void EVf_FlexFileIO::WR_BE_DOUBLE(double&) {}
#endif




#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
inline void EVf_FlexFileIO::WR_LE_INT16(short& value) { value = SwapTwoBytes(value);}
#else
inline void EVf_FlexFileIO::WR_LE_INT16(short&) {}
#endif


#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
inline void EVf_FlexFileIO::WR_LE_INT32(int& value) { value = SwapFourBytes(value);}
#else
inline void EVf_FlexFileIO::WR_LE_INT32(int&) {}
#endif


#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
inline void EVf_FlexFileIO::WR_LE_INT64(int64_t& value) {value = SwapEightBytes(value);}
#else
inline void EVf_FlexFileIO::WR_LE_INT64(int64_t&) {}
#endif


#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
inline void EVf_FlexFileIO::WR_LE_FLOAT(float& value) { EVF_FU v, v1; v.f = value; v1.i = SwapFourBytes(v.i); value = v1.f;}
#else
inline void EVf_FlexFileIO::WR_LE_FLOAT(float&) {}
#endif


#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
inline void EVf_FlexFileIO::WR_LE_DOUBLE(double& value) { EVF_DBL v, v1; v.d = value; v1.i = SwapEightBytes(v.i); value = v1.d;}
#else
inline void EVf_FlexFileIO::WR_LE_DOUBLE(double&) {}
#endif


//------------------------------------------------------------------------
// This class contains methods to read and write from the flex file for
// Big Endian CPU architecture.  The methods in this ojbect will make
// sure the data written to the file it is in Big Endian byte order, 
// and the data read from the file is Big-Endian data and will be 
// byte swapped (if required) to the order required by the CPU 
// architecture.
//------------------------------------------------------------------------
class EVf_FlexFileIO_BE: public EVf_FlexFileIO {
public:
  
  //------------------------------------------------------------------------
  // Constructor for the EVf_FlexFileIO object. wr_mode specifies whether 
  // the data should be written with () or without compression
  //------------------------------------------------------------------------
  EVf_FlexFileIO_BE (std::shared_ptr<std::iostream> fp, 
		     EVf_FlexFile* ff,
		     EVf_WriteMode wr_mode = EVf_DefaultWriteMode); 

  //------------------------------------------------------------------------
  // Destructor for the EVf_FlexFileIO object.
  //------------------------------------------------------------------------
  virtual ~EVf_FlexFileIO_BE();


  //======================================================================================
  // Flex file write methods, each method is for a specific data type. This
  // is required so the proper byte swapping can be done before writing the
  // data based on the CPU architecture the file is created for.
  //======================================================================================


  //======================================================================================
  // Write simple type methods
  //======================================================================================

  // --------------------------------------------------------------------
  // Write an Int8 to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt8(signed char data);

  // --------------------------------------------------------------------
  // Write an Int16 to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt16(short data);

  // --------------------------------------------------------------------
  // Write an Int32 to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt32(int data);

  // --------------------------------------------------------------------
  // Write an int64_t to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt64(int64_t data);

  // --------------------------------------------------------------------
  // Write an float to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNFloat(float data);

  // --------------------------------------------------------------------
  // Write an double to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNDouble(double data);



  // --------------------------------------------------------------------
  // Write an Int8 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt8(signed char data);

  // --------------------------------------------------------------------
  // Write an Int16 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt16(short data);

  // --------------------------------------------------------------------
  // Write an Int32 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt32(int data);

  // --------------------------------------------------------------------
  // Write an int64_t to the flex file based on the compression mode. Returns
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt64(int64_t data);

  // --------------------------------------------------------------------
  // Write an float to the flex file based on the compression mode. Returns
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteFloat(float data);

  // --------------------------------------------------------------------
  // Write an double to the flex file based on the compression mode. Returns
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteDouble(double data);



  //======================================================================================
  // Write Array methods
  //======================================================================================

  // --------------------------------------------------------------------
  // Write an array of Int8s to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt8Array(signed char* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of Int16s to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt16Array(short* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of Int32s to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt32Array(int* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of int64_ts to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt64Array(int64_t* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of floats to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNFloatArray(float* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of doubles to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNDoubleArray(double* data, int num_elements);



  // --------------------------------------------------------------------
  // Write an array of Int8s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of signed chars. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  virtual int FLWriteInt8Array(const signed char* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of Int16s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of shorts. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  virtual int FLWriteInt16Array(short* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of Int32s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of ints. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  virtual int FLWriteInt32Array(int* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of int64_ts to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of int64_ts. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  virtual int FLWriteInt64Array(int64_t* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of floats to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of floats. The return value is the number of bytes written 
  // to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteFloatArray(float* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of doubles to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of doubles. The return value is the number of bytes written 
  // to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteDoubleArray(double* data, int num_elements);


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
  virtual int FLReadNInt8 (signed char& data);

  // --------------------------------------------------------------------
  // Read uncompressed short from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt16 (short& data);

  // --------------------------------------------------------------------
  // Read uncompressed int from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt32 (int& data);

  // --------------------------------------------------------------------
  // Read uncompressed int64_t from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt64 (int64_t& data);

  // --------------------------------------------------------------------
  // Read uncompressed float from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNFloat (float& data);

  // --------------------------------------------------------------------
  // Read uncompressed double from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNDouble (double& data);

  // --------------------------------------------------------------------
  // Read an signed char from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt8 (signed char& data);

  // --------------------------------------------------------------------
  // Read an short from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt16 (short& data);

  // --------------------------------------------------------------------
  // Read an int from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt32 (int& data);

  // --------------------------------------------------------------------
  // Read an int64_t from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt64 (int64_t& data);

  // --------------------------------------------------------------------
  // Read an float from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadFloat (float& data);

  // --------------------------------------------------------------------
  // Read an double from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadDouble (double& data);


  //======================================================================================
  // Read array methods
  //======================================================================================

  // --------------------------------------------------------------------
  // Read an an array of uncompressed signed chars from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt8Array (signed char* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of uncompressed shorts from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt16Array (short* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of uncompressed ints from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt32Array (int* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of uncompressed int64_ts from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt64Array (int64_t* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of uncompressed floatss from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNFloatArray (float* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of uncompressed doubles from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNDoubleArray (double* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of signed chars from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt8Array (signed char* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of shorts from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt16Array (short* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of ints from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt32Array (int* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of int64_ts from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt64Array (int64_t* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of floats from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadFloatArray (float* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of doubles from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadDoubleArray (double* data, int num_elements);

protected:

private:
};


//------------------------------------------------------------------------
// This class contains methods to read and write from the flex file for
// Little Endian CPU architecture.  The methods in this ojbect will make
// sure the data written to the file it is in Little Endian byte order, 
// and the data read from the file is Little-Endian data and will be 
// byte swapped (if required) to the order required by the CPU 
// architecture.
//------------------------------------------------------------------------
class EVf_FlexFileIO_LE: public EVf_FlexFileIO {
public:
  
  //------------------------------------------------------------------------
  // Constructor for the EVf_FlexFileIO object. wr_mode specifies whether 
  // the data should be written with () or without compression
  //------------------------------------------------------------------------
  EVf_FlexFileIO_LE (std::shared_ptr<std::iostream> fp, 
		     EVf_FlexFile* ff,
		     EVf_WriteMode wr_mode = EVf_DefaultWriteMode); 

  //------------------------------------------------------------------------
  // Destructor for the EVf_FlexFileIO object.
  //------------------------------------------------------------------------
  virtual ~EVf_FlexFileIO_LE();


  //======================================================================================
  // Flex file write methods, each method is for a specific data type. This
  // is required so the proper byte swapping can be done before writing the
  // data based on the CPU architecture the file is created for.
  //======================================================================================


  //======================================================================================
  // Write simple type methods
  //======================================================================================

  // --------------------------------------------------------------------
  // Write an Int8 to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt8(signed char data);

  // --------------------------------------------------------------------
  // Write an Int16 to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt16(short data);

  // --------------------------------------------------------------------
  // Write an Int32 to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt32(int data);

  // --------------------------------------------------------------------
  // Write an int64_t to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt64(int64_t data);

  // --------------------------------------------------------------------
  // Write an float to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNFloat(float data);

  // --------------------------------------------------------------------
  // Write an double to the flex file in uncompressed mode. Returns the number
  // of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNDouble(double data);




  // --------------------------------------------------------------------
  // Write an Int8 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt8(signed char data);

  // --------------------------------------------------------------------
  // Write an Int16 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt16(short data);

  // --------------------------------------------------------------------
  // Write an Int32 to the flex file based on the compression mode. Returns 
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt32(int data);

  // --------------------------------------------------------------------
  // Write an int64_t to the flex file based on the compression mode. Returns
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteInt64(int64_t data);

  // --------------------------------------------------------------------
  // Write an float to the flex file based on the compression mode. Returns
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteFloat(float data);

  // --------------------------------------------------------------------
  // Write an double to the flex file based on the compression mode. Returns
  // the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteDouble(double data);


  //======================================================================================
  // Write Array methods
  //======================================================================================

  // --------------------------------------------------------------------
  // Write an array of Int8s to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt8Array(signed char* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of Int16s to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt16Array(short* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of Int32s to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt32Array(int* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of int64_ts to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNInt64Array(int64_t* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of floats to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNFloatArray(float* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of doubles to the flex file in uncompressed mode.
  // The return value is the number of bytes written to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteNDoubleArray(double* data, int num_elements);



  // --------------------------------------------------------------------
  // Write an array of Int8s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of signed chars. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  virtual int FLWriteInt8Array(const signed char* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of Int16s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of shorts. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  virtual int FLWriteInt16Array(short* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of Int32s to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of ints. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  virtual int FLWriteInt32Array(int* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of int64_ts to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of int64_ts. The return value is the number of bytes written 
  // to the file. 
  // --------------------------------------------------------------------
  virtual int FLWriteInt64Array(int64_t* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of floats to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of floats. The return value is the number of bytes written 
  // to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteFloatArray(float* data, int num_elements);

  // --------------------------------------------------------------------
  // Write an array of doubles to the flex file based on the compression mode. 
  // The array is written to the file as an int (the number of elements) followed
  // by num_elements of doubles. The return value is the number of bytes written 
  // to the file.
  // --------------------------------------------------------------------
  virtual int FLWriteDoubleArray(double* data, int num_elements);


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
  virtual int FLReadNInt8 (signed char& data);

  // --------------------------------------------------------------------
  // Read uncompressed short from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt16 (short& data);

  // --------------------------------------------------------------------
  // Read uncompressed int from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt32 (int& data);

  // --------------------------------------------------------------------
  // Read uncompressed int64_t from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt64 (int64_t& data);

  // --------------------------------------------------------------------
  // Read uncompressed float from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNFloat (float& data);

  // --------------------------------------------------------------------
  // Read uncompressed double from the flex file. Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNDouble (double& data);

  // --------------------------------------------------------------------
  // Read an signed char from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt8 (signed char& data);

  // --------------------------------------------------------------------
  // Read an short from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt16 (short& data);

  // --------------------------------------------------------------------
  // Read an int from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt32 (int& data);

  // --------------------------------------------------------------------
  // Read an int64_t from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt64 (int64_t& data);

  // --------------------------------------------------------------------
  // Read an float from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadFloat (float& data);

  // --------------------------------------------------------------------
  // Read an double from the flex file (reads compressed or uncompressed data)
  // based on the write_mode for this section). Returns the number of
  // bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadDouble (double& data);


  //======================================================================================
  // Read array methods
  //======================================================================================

  // --------------------------------------------------------------------
  // Read an an array of uncompressed signed chars from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt8Array (signed char* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of uncompressed shorts from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt16Array (short* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of uncompressed ints from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt32Array (int* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of uncompressed int64_ts from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNInt64Array (int64_t* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of uncompressed floatss from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNFloatArray (float* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of uncompressed doubles from the flex file.
  // Returns the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLReadNDoubleArray (double* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of signed chars from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt8Array (signed char* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of shorts from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt16Array (short* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of ints from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt32Array (int* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of int64_ts from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadInt64Array (int64_t* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of floats from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadFloatArray (float* data, int num_elements);

  // --------------------------------------------------------------------
  // Read an an array of doubles from the flex file (reads compressed or 
  // uncompressed data) based on the write_mode for this section). Returns 
  // the number of bytes read from the file.
  // --------------------------------------------------------------------
  virtual int FLreadDoubleArray (double* data, int num_elements);

protected:

private:
};

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:









