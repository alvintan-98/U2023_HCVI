//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: EVf_FlexFileIO.cxx
// Created: Jul 18, 1996
// Description:
//
// Modified: Gary Tellgren, March 4, 2005
//
// Added object to preform FlexFileIO operation in a CPU architecture
// independent way.  These changes will make if possible to create
// flexfiles that can be read by SPARC (BIG-ENDIAN) or INTEL (LITTLE-ENDIAN)
//  machines.
// 

#define SEEK_SET 0

#include <primitives.h>
#include <ltxzip_obj.hxx>
#include <string.h>
#include <time.h>
#include "EV_FlexFile.h"
#include <alloca.h>
#include <math.h>

//===============================================================================================
// Class EVf_FlexFileIO
//
// This class contains methods to read and write from the flex file.
// Every file IO call for the flex file object must go through this
// object. The services provided will allow data to be written to the
// uncompressed, compressed with zlib, or compressed with ltxzip. These
// methods will also handle the byte swapping requirements to allow
// the resultant file to be CPU architechture independent.
//===============================================================================================

//------------------------------------------------------------------------
// Constructor for the EVf_FlexFileIO object. wr_mode specifies whether 
// the data should be written with () or without compression
//------------------------------------------------------------------------
EVf_FlexFileIO::
EVf_FlexFileIO (std::shared_ptr<std::iostream> fp, 
		EVf_FlexFile* ff,
		EVf_WriteMode wr_mode):

  write_mode (wr_mode), 
  file_ptr(fp),
  flexfile(ff),
  zbuffer(NULL),
  zipbuffer(new ltxzip()),
  obuffer(NULL),  
  dcbuffer(NULL),
  obj_buffer_size(0),
  dcbuffer_avail(0),
  dcbuffer_next(NULL),
  block_size(0)
{
  // initialize the compression objects
  if (wr_mode == EVf_WriteCompressed || EVf_FlexFile::write_compressed)
    InitializeCompressionObjs(flexfile->GetCompressionObj(), flexfile->GetIBuffer(),  flexfile->GetOBuffer(), compression_buffer_size);  
}
 

//------------------------------------------------------------------------
// Destructor for the EVf_FlexFileIO object.
//------------------------------------------------------------------------
EVf_FlexFileIO::
~EVf_FlexFileIO()
  
{
  if (zipbuffer != NULL)
     delete zipbuffer;
}


//------------------------------------------------------------------------------
// Temporary Error check function
//------------------------------------------------------------------------------
inline void CHECK_ERR(int cond, const char* msg, int err) 
{ 
  if (cond == 0) 
    { 
      fprintf(stderr, "%s error: %d\n", EV_NS(msg), err); 
    }
}

// --------------------------------------------------------------------
// Reset Zlib compression buffer.
// --------------------------------------------------------------------
void EVf_FlexFileIO::
InflateReset()
  
{
  inflateReset(zbuffer);
}

// --------------------------------------------------------------------
// Initialize the object to compress the section. This will be 
// called by the SubmitSection method of the Toc, prior to calling
// the FlexWrite Method.
// --------------------------------------------------------------------
void EVf_FlexFileIO::
InitCompression () 
  
{
  block_size = 0;
  int err = 0;
  
  // initialize the compression object if switching modes otherwise just 
  // reset the compression object.

    if (flexfile->GetCompressionMode() != EVf_CompressData)
      {

	// cleanup the memory from the previous inflate
	if (flexfile->GetCompressionMode() == EVf_DecompressData)
	  err = inflateEnd(zbuffer);

      // change the current compression mode
        flexfile->SetCompressionMode(EVf_CompressData);

	zbuffer->zalloc = (alloc_func)0;
	zbuffer->zfree = (free_func)0;
	zbuffer->opaque = (voidpf)0;
  
	err = deflateInit(zbuffer, 1);
	CHECK_ERR(err == Z_OK, "deflateInit", err);
      }

  
  zbuffer->next_out = (Bytef*)obuffer;
  zbuffer->avail_out = obj_buffer_size;
  zbuffer->avail_in = 0;
}


// --------------------------------------------------------------------
// Initialize the decompression buffer prior to decompressing a
// Flex file section. This method is called by the RetrieveSection
// method of the Toc object, prior to calling the FlexRead method.
// --------------------------------------------------------------------
void EVf_FlexFileIO::
InitDecompression () 
  
{
  int err = 0;
  dcbuffer_avail  = 0;
  dcbuffer_next = dcbuffer;

  // initialize the compression object if switching modes otherwise just 
  // reset the compression object.
  if (flexfile->GetCompressionMode() != EVf_DecompressData)
    {

      // cleanup the memory from the previous deflate
      if (flexfile->GetCompressionMode() == EVf_CompressData)
	err = deflateEnd(zbuffer);

      // change the current compression mode
      flexfile->SetCompressionMode(EVf_DecompressData);
      zbuffer->zalloc = (alloc_func)0;
      zbuffer->zfree = (free_func)0;
      zbuffer->opaque = (voidpf)0;
  
      err = inflateInit(zbuffer);
      CHECK_ERR(err == Z_OK, "inflateInit", err);
    }

  
  zbuffer->next_out = (Bytef*)dcbuffer;
  zbuffer->avail_out = obj_buffer_size;
  zbuffer->avail_in = 0;

}


// --------------------------------------------------------------------
// Compresses the data in buffer, and then writes it to the
// flex file. Returns the number of uncompressed bytes that
// were written.
// --------------------------------------------------------------------
int EVf_FlexFileIO::
WriteCompressedData (const void* buffer, int buffer_size)
  
{
  int err = 0;
  int total_bytes = 0;
  int bytes_written = 0;

  if(write_mode == EVf_WriteCompressed) { // zlib compression
    zbuffer->next_in = (Bytef*)buffer;
    zbuffer->avail_in = (uInt) buffer_size;
    
    while (zbuffer->avail_in != 0)
      {
	err = deflate(zbuffer, Z_NO_FLUSH);
	CHECK_ERR(err == Z_OK, "error on deflate", err);
	if (err != Z_OK) break;

	if (zbuffer->avail_out == 0) 
	  {
	    bytes_written = FLWriteNInt32 (obj_buffer_size);
	    CHECK_ERR (bytes_written == sizeof(int), "fwrite error, size of data", err);
	    if (err != Z_OK) break;
	  
	    bytes_written = (file_ptr->write(reinterpret_cast<char*>(obuffer), obj_buffer_size).fail() == false) ? obj_buffer_size : -1;
	    CHECK_ERR (bytes_written == obj_buffer_size, "fwrite error, data", err);
	    if (err != Z_OK) break;
	    block_size += bytes_written;
	  
	    zbuffer->next_out = (Bytef*)obuffer;
	    zbuffer->avail_out = obj_buffer_size;
	  }
      }
  }
  else { // ltxzip compression
    int compressed_size = 0;
    int buffer_word_size = buffer_size / 2;  // uncompressed data is in words (16 bits)
    ltx_byte *compressed_data = NULL;
    ltx_char *uncompressed_data = (ltx_char *)buffer;
    
    // compress the data
    zipbuffer -> make_packet (buffer_word_size, uncompressed_data, compressed_size, compressed_data);
    bytes_written = FLWriteNInt32 (compressed_size);
    CHECK_ERR (bytes_written == sizeof(int), "fwrite error, size of data", err);
    
    // write the compressed data to the file.
    bytes_written = (file_ptr->write(reinterpret_cast<char*>(compressed_data), compressed_size).fail() == false) ? compressed_size : -1;
    CHECK_ERR (bytes_written == compressed_size, "fwrite error, data", err);
    block_size += bytes_written;
  }

  return buffer_size;

}

// --------------------------------------------------------------------
// Flushes the rest of the compressed data to the file. 
// This will be called automatically in the SubmitSection method
// of the Toc object, after the FlexWrite method is called.
// --------------------------------------------------------------------
int EVf_FlexFileIO::
FlushCompressedData ()
  
{
  int err = 0;
  int bytes_written = 0;
  int done = 0;
  for (;;) 
    {
      int buf_size = obj_buffer_size - zbuffer->avail_out;
      if (buf_size >  0 )
	{
	  bytes_written = FLWriteNInt32 (buf_size);
	  CHECK_ERR (bytes_written == sizeof(int), "fwrite error, size of data", err);
	  
	  bytes_written = (file_ptr->write(reinterpret_cast<char*>(obuffer), buf_size).fail() == false) ?  buf_size : -1;
	  CHECK_ERR (bytes_written == buf_size, "fwrite error, data", err);
	  block_size += bytes_written;
	  
	  zbuffer->next_out = (Bytef*)obuffer;
	  zbuffer->avail_out = obj_buffer_size;
	}
      
      if (done) break;
      err = deflate(zbuffer, Z_FINISH);
      done = (zbuffer->avail_out != 0 || err ==  Z_STREAM_END);
      
      if (err !=  Z_STREAM_END)
	{
	  CHECK_ERR(err == Z_OK, "deflate", err);
	  if (err != Z_OK) break;
	}
    }

  
  //err = deflateEnd(zbuffer);
  err = deflateReset(zbuffer);
  CHECK_ERR(err == Z_OK, "deflateEnd", err);
  file_ptr->flush();
  return 0;

}
  
// --------------------------------------------------------------------
// Reads buffer_size (uncompressed bytes) from the file. This is
// done by decompressing the block and returning the requested
// number of bytes from the decompressed buffer.
// --------------------------------------------------------------------
int EVf_FlexFileIO::
ReadCompressedData (char* buffer, int buffer_size)
  
{
  // there was an error reading data from this section, stop trying to read/decompress
  // the file is corrupt
  if (block_size == -1) return 0;

  int err = 0;
  int total_data_copied = 0;
  int buffer_size_remaining = buffer_size;
  int loops_zero_data = 0;

  if(write_mode == EVf_WriteCompressed) { // zlib compression
    static char ibuffer[compression_buffer_size];  // this buffer has to be at least the same size
                                                   // as the compressed output buffer that was used to create the data
    while (total_data_copied < buffer_size)
      {
	// check to see if there is any data available in the decompressed data buffer
	if (dcbuffer_avail == 0)
	  {
	    // check to see if there is any compressed data left in the compression
	    // input buffer. If there is not any compressed data left, read some more
	    // from the file.
	    if (zbuffer->avail_in == 0)
	      {
		// read the size of the compressed data package
		int input_len = 0;
		int bytes_read = FLReadNInt32(input_len);
		if (bytes_read == 0) break;

		if (input_len > compression_buffer_size)
		  {
		    // data file cannot be decompressed, contains corrupt data
		    block_size = -1;
		    break;
		  }
	      
		// read the compressed data into the input buffer
		bytes_read = (file_ptr->read(reinterpret_cast<char*>(ibuffer), input_len).fail() == false) ? file_ptr->gcount() : -1;;
		if (bytes_read != input_len) 
		  {
		    // data file cannot be decompressed, contains corrupt data
		    block_size = -1;
		    break;
		  }

		block_size += bytes_read;
	      
		// setup the input buffer for the Zlib inflate call
		zbuffer->next_in  = reinterpret_cast<Bytef*>(ibuffer);
		zbuffer->avail_in = input_len;
	      }
	  
	    // decompress the data, make it available for reading 

	    // if this method is called and there is still room in the buffer inflate
	    // will start inflating from the next_out location to the end of the buffer.
	    // This buffer_offset is used to account for this situation and make sure the
	    // buffer size is correctly calculated. (Normally at this point avail_out will
	    // == obj_buffer_size and  this size_offset will not have any affect.
	    int size_offset = obj_buffer_size - zbuffer->avail_out;
	    err = inflate(zbuffer, Z_PARTIAL_FLUSH);

	    // update the variable that contains the number of bytes of decompressed data that
	    // are available to fill in the user data buffer.
	    dcbuffer_avail = obj_buffer_size - zbuffer->avail_out - size_offset;
	    if (dcbuffer_avail == 0)
	      {
		loops_zero_data++;
		if (loops_zero_data > 1)
		  {
		    // data file cannot be decompressed, contains corrupt data
		    block_size = -1;
		    break;
		  }
	      }
	    else
	      loops_zero_data = 0;

	    if (size_offset == 0)
	      // prepare the zbuffer for the next dcompression	      
	      dcbuffer_next = dcbuffer;


	    // check to see if there is any more room in the zlib output data buffer.
	    // if this buffer is full, copy the data into the decompressed data buffer.
	    // and reset the zlib output buffer.
	    if (zbuffer->avail_out == 0)
	      {

		// set the buffer_next output pointer to point the location to decompress
		// the next block of data into.
		zbuffer->next_out = reinterpret_cast<Bytef*>(dcbuffer);
		zbuffer->avail_out = obj_buffer_size;
	      
	      }


	    if (err != Z_STREAM_END)
	      {
		CHECK_ERR(err == Z_OK, "deflate, cannot inflate text", err);
		if (err != Z_OK)
		  {
		    // data file cannot be decompressed, contains corrupt data
		    block_size = -1;
		    break;
		  }
	      }


	    // now there is more decompressed data available to read

	  }

	if (dcbuffer_avail > 0)
	  {
	    int bytes_to_copy = 0;
	    if (buffer_size_remaining > dcbuffer_avail)
	      bytes_to_copy = dcbuffer_avail;
	    else
	      bytes_to_copy = buffer_size_remaining;
  	  
	    // copy the data into the user buffer.
	    memcpy (&(buffer[total_data_copied]), dcbuffer_next, bytes_to_copy);
	   
	    // update acounting variables
	    dcbuffer_avail -= bytes_to_copy;
	    total_data_copied += bytes_to_copy;
	    dcbuffer_next += bytes_to_copy;
	    if (total_data_copied < buffer_size)
	      buffer_size_remaining -= bytes_to_copy;

	  }
      }


  }  // zlib compression
  else { // ltxzip compression
    int uncompressed_size = 0;
    ltx_char * uncompressed_data = reinterpret_cast<ltx_char*>(buffer);

    const int MAX_BUFFER_SIZE = max_decompressed_words * 2;
    static unsigned char compressed_buffer[MAX_BUFFER_SIZE];
    

    // read compressed data from the file.
    // read the size of the compressed data package
    int input_len = 0;
    /*int bytes_read =*/ FLReadNInt32(input_len);
    
    // read the compressed data into the input buffer
    file_ptr->read(reinterpret_cast<char*>(compressed_buffer), input_len);
    
    // uncompress the data.
    int status = zipbuffer -> expand_packet(input_len, compressed_buffer, uncompressed_size, uncompressed_data, buffer_size);
    // make sure data fits in the buffer that was passed in.
    if (status < 0)
      // data file cannot be decompressed, contains corrupt data
      block_size = -1;
    
    
    total_data_copied = uncompressed_size * 2;  // uncmpressed size is in 16 bit words.

  }

  if (block_size == -1)
    return -1;
  
  return total_data_copied;

}

// --------------------------------------------------------------------
// Write data to the flex file (writes compressed or uncompressed based
// on the write mode for this section). Returns the number of bytes 
// written to the file and updates the disk_data_size member.
// --------------------------------------------------------------------
int EVf_FlexFileIO::
FLWrite(const void* buffer, int buffer_len)

{
  int num_bytes = 0;
  if (write_mode == EVf_WriteNormal && EVf_FlexFile::write_compressed == FALSE )
    {
        num_bytes =  (file_ptr->write (reinterpret_cast<const char*>(buffer), buffer_len).fail() == false) ? buffer_len : -1;
        block_size += num_bytes;  // update size of flex write block
    }
  else
    // note: block_size is updated by WriteCompreesedData
    num_bytes = WriteCompressedData(buffer, buffer_len);
  return num_bytes;
}

// --------------------------------------------------------------------
// Write data to the flex file in uncompressed mode. Returns the number
// of bytes written to the file and updates the disk_data_size member.
// --------------------------------------------------------------------
int EVf_FlexFileIO::
FLWriteN(const void* buffer, int buffer_len)

{
    int num_bytes = (file_ptr->write (reinterpret_cast<const char*>(buffer), buffer_len).fail() == false) ? buffer_len : -1;
  block_size += num_bytes;
  return num_bytes;
}




//------------------------------------------------------------------------------
// Reads bytes from the flex file into buffer. buffer_size specifies the size of
// the buffer that is available to read data into. Returns the number of bytes 
// read. (reads compressed or uncompressed data based on write mode of section)
//------------------------------------------------------------------------------
int EVf_FlexFileIO::
FLRead(void* buffer, int buffer_size)
{
  if (write_mode == EVf_WriteNormal && EVf_FlexFile::write_compressed == FALSE)
    {
      int bytes_read = (file_ptr->read (reinterpret_cast<char*>(buffer), buffer_size).fail() == false) ? file_ptr->gcount() : -1;;
      block_size += bytes_read;
      return bytes_read;
    }
  else
    return ReadCompressedData(reinterpret_cast<char*>(buffer), buffer_size);
}

//------------------------------------------------------------------------------
// Reads bytes from the flex file into buffer. buffer_size specifies the size of
// the buffer that is available to read data into. Returns the number of bytes 
// read. (only used to read uncompressed data)
//------------------------------------------------------------------------------
int EVf_FlexFileIO::
FLReadN(void* buffer, int buffer_size)
{
  int bytes_read = (file_ptr->read (reinterpret_cast<char*>(buffer), buffer_size).fail() == false) ? file_ptr->gcount() : -1;;
  block_size += bytes_read;
  return bytes_read;
}


// --------------------------------------------------------------------
// Write an array of Int16s to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int16s. The return value is the number of bytes written 
// to the file. The method always write BigEndian format.
// --------------------------------------------------------------------
int EVf_FlexFileIO::
FLWriteInt16Array_Native(int16* value, int num_elements)
  
{
  return FLWrite (value, num_elements* sizeof(int16));

}


// --------------------------------------------------------------------
// Read an an array of int16s from the flex file (reads compressed or 
// uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file. The method reads BigEndian
// format data.
// --------------------------------------------------------------------
 int EVf_FlexFileIO::
FLreadInt16Array_Native (int16* value, int num_elements)
  
{
  int bytes_read = FLRead(value, sizeof(int16)*num_elements);
  return bytes_read;
}


//------------------------------------------------------------------------
// This class contains methods to read and write from the flex file for
// Big Endian CPU architecture.  The methods in this ojbect will make
// sure the data written to the file it is in Big Endian byte order, 
// and the data read from the file is Big-Endian data and will be 
// byte swapped (if required) to the order required by the CPU 
// architecture.
//------------------------------------------------------------------------
  
  //------------------------------------------------------------------------
// Constructor for the EVf_FlexFileIO object. wr_mode specifies whether 
// the data should be written with () or without compression
//------------------------------------------------------------------------
EVf_FlexFileIO_BE::
EVf_FlexFileIO_BE (std::shared_ptr<std::iostream> fp, 
		   EVf_FlexFile* ff,
		   EVf_WriteMode wr_mode):

  EVf_FlexFileIO(fp, ff, wr_mode)
  
{
}

//------------------------------------------------------------------------
// Destructor for the EVf_FlexFileIO object.
//------------------------------------------------------------------------
EVf_FlexFileIO_BE::
~EVf_FlexFileIO_BE()
  
{
}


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
// of bytes written to the file and updates the disk_value_size member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteNInt8(int8 value)
  
{
  return FLWriteN(&value, sizeof(int8));
}

// --------------------------------------------------------------------
// Write an Int16 to the flex file in uncompressed mode. Returns the number
// of bytes written to the file and updates the disk_value_size member.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLWriteNInt16(int16 dvalue)
  
{
  WR_BE_INT16 (dvalue);
  return FLWriteN(&dvalue, sizeof(int16));
}

// --------------------------------------------------------------------
// Write an Int32 to the flex file in uncompressed mode. Returns the number
// of bytes written to the file and updates the disk_value_size member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteNInt32(int32 value)
  
{
  WR_BE_INT32 (value);
  return FLWriteN(&value, sizeof(int32));
}

// --------------------------------------------------------------------
// Write an int64_t to the flex file in uncompressed mode. Returns the number
// of bytes written to the file and updates the disk_value_size member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteNInt64(int64_t value)
  
{
  WR_BE_INT64 (value);
  return FLWriteN(&value, sizeof(int64_t));
}

// --------------------------------------------------------------------
// Write an float to the flex file in uncompressed mode. Returns the number
// of bytes written to the file and updates the disk_value_size member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteNFloat(float value)
  
{
  WR_BE_FLOAT (value);
  return FLWriteN(&value, sizeof(float));
}

// --------------------------------------------------------------------
// Write an double to the flex file in uncompressed mode. Returns the number
// of bytes written to the file and updates the disk_value_size member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteNDouble(double value)
  
{
  WR_BE_DOUBLE (value);
  return FLWriteN(&value, sizeof(double));
}


// --------------------------------------------------------------------
// Write an Int8 to the flex file based on the compression mode. Returns 
// the number of bytes written to the file and updates the disk_value_size 
// member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteInt8(int8 value)
  
{
  return FLWrite(&value, sizeof(int8));
}

// --------------------------------------------------------------------
// Write an Int16 to the flex file based on the compression mode. Returns 
// the number of bytes written to the file and updates the disk_value_size 
// member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteInt16(int16 value)
  
{
  WR_BE_INT16 (value);
  return FLWrite(&value, sizeof(int16));
}

// --------------------------------------------------------------------
// Write an Int32 to the flex file based on the compression mode. Returns 
// the number of bytes written to the file and updates the disk_value_size 
// member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteInt32(int32 value)
  
{
  WR_BE_INT32 (value);
  return FLWrite(&value, sizeof(int32));
}

// --------------------------------------------------------------------
// Write an int64_t to the flex file based on the compression mode. Returns
// the number of bytes written to the file and updates the disk_value_size 
// member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteInt64(int64_t value)
  
{
  WR_BE_INT64 (value);
  return FLWrite(&value, sizeof(int64_t));
}


// --------------------------------------------------------------------
// Write an float to the flex file based on the compression mode. Returns 
// the number of bytes written to the file and updates the disk_value_size 
// member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteFloat(float value)
  
{
  WR_BE_FLOAT (value);
  return FLWrite(&value, sizeof(float));
}

// --------------------------------------------------------------------
// Write an double to the flex file based on the compression mode. Returns
// the number of bytes written to the file and updates the disk_value_size 
// member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteDouble(double value)
  
{
  WR_BE_DOUBLE (value);
  return FLWrite(&value, sizeof(double));
}



  //======================================================================================
  // Write Array methods
  //======================================================================================

  //======================================================================================
  // Write Array methods
  //======================================================================================

// --------------------------------------------------------------------
// Write an array of Int8s to the flex file in uncompressed mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int8s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteNInt8Array(int8* value, int num_elements)
  
{
  return FLWriteN (value, num_elements);
}

// --------------------------------------------------------------------
// Write an array of Int16s to the flex file in uncompressed mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int16s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteNInt16Array(int16* value, int num_elements)
  
{
  int16* temp_value = value;
#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  temp_value = (int16*) alloca (num_elements * sizeof (int16));
  memcpy(temp_value, value, num_elements*sizeof(int16));
  for (int index = 0; index < num_elements; index++)
    WR_BE_INT16(temp_value[index]);
#endif

  return FLWriteN (temp_value, num_elements* sizeof(int16));

}

// --------------------------------------------------------------------
// Write an array of Int32s to the flex file in uncompressed mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int32s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteNInt32Array(int32* value, int num_elements)
  
{
  int32* temp_value = value;
#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  temp_value = (int32*) alloca (num_elements * sizeof (int32));
  memcpy(temp_value, value, num_elements*sizeof(int32));
  for (int index = 0; index < num_elements; index++)
    WR_BE_INT32(temp_value[index]);
#endif

  return FLWriteN (temp_value, num_elements* sizeof(int32));
}

// --------------------------------------------------------------------
// Write an array of int64_ts to the flex file in uncompressed mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int64_ts. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteNInt64Array(int64_t* value, int num_elements)
  
{
  int64_t* temp_value = value;
#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  temp_value = (int64_t*) alloca (num_elements * sizeof (int64_t));
  memcpy(temp_value, value, num_elements*sizeof(int64_t));
  for (int index = 0; index < num_elements; index++)
    WR_BE_INT64(value[index]);
#endif

  return FLWriteN (value, num_elements* sizeof(int64_t));
}


// --------------------------------------------------------------------
// Write an array of floats to the flex file in uncompressed mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int32s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteNFloatArray(float* value, int num_elements)
  
{
  float* temp_value = value;
#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  temp_value = (float*) alloca (num_elements * sizeof (float));
  memcpy(temp_value, value, num_elements*sizeof(float));
  for (int index = 0; index < num_elements; index++)
    WR_BE_FLOAT(temp_value[index]);
#endif

  return FLWriteN (temp_value, num_elements* sizeof(float));
}

// --------------------------------------------------------------------
// Write an array of doubles to the flex file in uncompressed mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int64_ts. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteNDoubleArray(double* value, int num_elements)
  
{
  double* temp_value = value;
#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  temp_value = (double*) alloca (num_elements * sizeof (double));
  memcpy(temp_value, value, num_elements*sizeof(double));
  for (int index = 0; index < num_elements; index++)
    WR_BE_DOUBLE(temp_value[index]);
#endif

  return FLWriteN (temp_value, num_elements* sizeof(double));
}





// --------------------------------------------------------------------
// Write an array of Int8s to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int8s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteInt8Array(const int8* value, int num_elements)
  
{
  return FLWrite (value, num_elements);
}

// --------------------------------------------------------------------
// Write an array of Int16s to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int16s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteInt16Array(int16* value, int num_elements)
  
{
  int16* temp_value = value;
#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  temp_value = (int16*) alloca (num_elements * sizeof (int16));
  memcpy(temp_value, value, num_elements*sizeof(int16));
  for (int index = 0; index < num_elements; index++)
    WR_BE_INT16(temp_value[index]);
#endif

  return FLWrite (temp_value, num_elements* sizeof(int16));

}

// --------------------------------------------------------------------
// Write an array of Int32s to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int32s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteInt32Array(int32* value, int num_elements)
  
{
  int32* temp_value = value;
#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  temp_value = (int32*) alloca (num_elements * sizeof (int32));
  memcpy(temp_value, value, num_elements*sizeof(int32));
  for (int index = 0; index < num_elements; index++)
    WR_BE_INT32(temp_value[index]);
#endif

  return FLWrite (temp_value, num_elements* sizeof(int32));
}

// --------------------------------------------------------------------
// Write an array of int64_ts to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int64_ts. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLWriteInt64Array(int64_t* value, int num_elements)
  
{
  int64_t* temp_value = value;
#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  temp_value = (int64_t*) alloca (num_elements * sizeof (int64_t));
  memcpy(temp_value, value, num_elements*sizeof(int64_t));
  for (int index = 0; index < num_elements; index++)
    WR_BE_INT64(temp_value[index]);
#endif

  return FLWrite (temp_value, num_elements* sizeof(int64_t));
}


// --------------------------------------------------------------------
// Write an array of floats to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int32s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLWriteFloatArray(float* value, int num_elements)
  
{
  float* temp_value = value;
#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  temp_value = (float*) alloca (num_elements * sizeof (float));
  memcpy(temp_value, value, num_elements*sizeof(float));
  for (int index = 0; index < num_elements; index++)
    WR_BE_FLOAT(temp_value[index]);
#endif

  return FLWrite (temp_value, num_elements* sizeof(float));
}

// --------------------------------------------------------------------
// Write an array of int64_ts to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int64_ts. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLWriteDoubleArray(double* value, int num_elements)
  
{
  double* temp_value = value;
#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  temp_value = (double*) alloca (num_elements * sizeof (double));
  memcpy(temp_value, value, num_elements*sizeof(double));
  for (int index = 0; index < num_elements; index++)
    WR_BE_DOUBLE(temp_value[index]);
#endif

  return FLWrite (temp_value, num_elements* sizeof(double));
}


//======================================================================================
// Flex file read methods, each method is for a specific value type. This
// is required so the proper byte swapping can be done before writing the
// value based on the CPU architecture the file is created for.
//======================================================================================


//======================================================================================
// Read simple type methods
//======================================================================================


// --------------------------------------------------------------------
// Read uncompressed int8 from the flex file. Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLReadNInt8 (int8& value)
  
{
  return FLReadN(&value, sizeof(int8));
}

// --------------------------------------------------------------------
// Read uncompressed int16 from the flex file. Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLReadNInt16 (int16& value)
  
{
  int bytes_read =  FLReadN(&value, sizeof(int16));
  RD_BE_INT16 (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read uncompressed int32 from the flex file. Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLReadNInt32 (int32& value)
  
{
  int bytes_read = FLReadN(&value, sizeof(int32));
  RD_BE_INT32 (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read uncompressed int64_t from the flex file. Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLReadNInt64 (int64_t& value)
  
{
  int bytes_read = FLReadN(&value, sizeof(int64_t));
  RD_BE_INT64 (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read uncompressed float from the flex file. Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLReadNFloat (float& value)
  
{
  int bytes_read = FLReadN(&value, sizeof(float));
  RD_BE_FLOAT (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read uncompressed double from the flex file. Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLReadNDouble (double& value)
  
{
  int bytes_read = FLReadN(&value, sizeof(double));
  RD_BE_DOUBLE (value);
  return bytes_read;
}


// --------------------------------------------------------------------
// Read an int8 from the flex file (reads compressed or uncompressed value)
// based on the write_mode for this section). Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLreadInt8 (int8& value)
  
{
  return FLRead(&value, sizeof(int8));
}

// --------------------------------------------------------------------
// Read an int16 from the flex file (reads compressed or uncompressed value)
// based on the write_mode for this section). Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLreadInt16 (int16& value)
  
{
  int bytes_read = FLRead(&value, sizeof(int16));
  RD_BE_INT16 (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an int32 from the flex file (reads compressed or uncompressed value)
// based on the write_mode for this section). Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLreadInt32 (int32& value)
  
{
  int bytes_read = FLRead(&value, sizeof(int32));
  RD_BE_INT32 (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an int64_t from the flex file (reads compressed or uncompressed value)
// based on the write_mode for this section). Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLreadInt64 (int64_t& value)
  
{
  int bytes_read = FLRead(&value, sizeof(int64_t));
  RD_BE_INT64 (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an float from the flex file (reads compressed or uncompressed value)
// based on the write_mode for this section). Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLreadFloat (float& value)
  
{
  int bytes_read = FLRead(&value, sizeof(float));
  RD_BE_FLOAT (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an double from the flex file (reads compressed or uncompressed value)
// based on the write_mode for this section). Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLreadDouble (double& value)
{
  int bytes_read = FLRead(&value, sizeof(double));
  RD_BE_DOUBLE (value);
  return bytes_read;
}


//======================================================================================
// Read array methods
//======================================================================================


// --------------------------------------------------------------------
// Read an an array of int8s from the flex file in uncompressed mode. 
// Returns the number of bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLReadNInt8Array (int8* value, int num_elements)
  
{
  return FLReadN(value, sizeof(int8)*num_elements);
}

// --------------------------------------------------------------------
// Read an an array of int16s from the flex file in uncompressed mode. 
// Returns the number of bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLReadNInt16Array (int16* value, int num_elements)
  
{
  int bytes_read = FLReadN(value, sizeof(int16)*num_elements);

#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_BE_INT16 (value[index]);
    }
#endif  
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of int32s from the flex file in uncompressed mode. 
// Returns the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLReadNInt32Array (int32* value, int num_elements)
  
{
  int bytes_read = FLReadN(value, sizeof(int32)*num_elements);

#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_BE_INT32 (value[index]);
    }
#endif
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of int64_ts from the flex file in uncompressed mode. 
// Returns the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLReadNInt64Array (int64_t* value, int num_elements)
  
{
  int bytes_read = FLReadN(value, sizeof(int64_t)*num_elements);

#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_BE_INT64 (value[index]);
    }
#endif
  return bytes_read;

}



// --------------------------------------------------------------------
// Read an an array of floats from the flex file in uncompressed mode. 
// Returns the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLReadNFloatArray (float* value, int num_elements)
  
{
  int bytes_read = FLReadN(value, sizeof(float)*num_elements);

#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_BE_FLOAT (value[index]);
    }
#endif
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of doubles from the flex file in uncompressed mode. 
// Returns the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLReadNDoubleArray (double* value, int num_elements)
  
{
  int bytes_read = FLReadN(value, sizeof(double)*num_elements);

#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_BE_DOUBLE (value[index]);
    }
#endif
  return bytes_read;

}





// --------------------------------------------------------------------
// Read an an array of int8s from the flex file (reads compressed or 
// uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLreadInt8Array (int8* value, int num_elements)
  
{
  return FLRead(value, sizeof(int8)*num_elements);
}

// --------------------------------------------------------------------
// Read an an array of int16s from the flex file (reads compressed or 
// uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_BE::
FLreadInt16Array (int16* value, int num_elements)
  
{
  int bytes_read = FLRead(value, sizeof(int16)*num_elements);

#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_BE_INT16 (value[index]);
    }
#endif  
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of int32s from the flex file (reads compressed or 
// uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLreadInt32Array (int32* value, int num_elements)
  
{
  int bytes_read = FLRead(value, sizeof(int32)*num_elements);

#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_BE_INT32 (value[index]);
    }
#endif
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of int64_ts from the flex file (reads compressed or 
// uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLreadInt64Array (int64_t* value, int num_elements)
  
{
  int bytes_read = FLRead(value, sizeof(int64_t)*num_elements);

#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_BE_INT64 (value[index]);
    }
#endif
  return bytes_read;

}


// --------------------------------------------------------------------
// Read an an array of floats from the flex file (reads compressed or 
// uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLreadFloatArray (float* value, int num_elements)
  
{
  int bytes_read = FLRead(value, sizeof(float)*num_elements);

#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_BE_FLOAT (value[index]);
    }
#endif
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of doubles from the flex file (reads compressed or 
// Uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_BE::
FLreadDoubleArray (double* value, int num_elements)
  
{
  int bytes_read = FLRead(value, sizeof(double)*num_elements);

#if CPU_ARCHITECTURE != EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_BE_DOUBLE (value[index]);
    }
#endif
  return bytes_read;

}




//------------------------------------------------------------------------
// This class contains methods to read and write from the flex file for
// Little Endian CPU architecture.  The methods in this ojbect will make
// sure the data written to the file it is in Little Endian byte order, 
// and the data read from the file is Little-Endian data and will be 
// byte swapped (if required) to the order required by the CPU 
// architecture.
//------------------------------------------------------------------------
  
  //------------------------------------------------------------------------
// Constructor for the EVf_FlexFileIO object. wr_mode specifies whether 
// the data should be written with () or without compression
//------------------------------------------------------------------------
EVf_FlexFileIO_LE::
EVf_FlexFileIO_LE (std::shared_ptr<std::iostream> fp, 
		   EVf_FlexFile* ff,
		   EVf_WriteMode wr_mode):

  EVf_FlexFileIO(fp, ff, wr_mode)
  
{
}

//------------------------------------------------------------------------
// Destructor for the EVf_FlexFileIO object.
//------------------------------------------------------------------------
EVf_FlexFileIO_LE::
~EVf_FlexFileIO_LE()
  
{
}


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
// of bytes written to the file and updates the disk_value_size member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteNInt8(int8 value)
  
{
  return FLWriteN(&value, sizeof(int8));
}

// --------------------------------------------------------------------
// Write an Int16 to the flex file in uncompressed mode. Returns the number
// of bytes written to the file and updates the disk_value_size member.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLWriteNInt16(int16 dvalue)
  
{
  WR_LE_INT16 (dvalue);
  return FLWriteN(&dvalue, sizeof(int16));
}

// --------------------------------------------------------------------
// Write an Int32 to the flex file in uncompressed mode. Returns the number
// of bytes written to the file and updates the disk_value_size member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteNInt32(int32 value)
  
{
  WR_LE_INT32 (value);
  return FLWriteN(&value, sizeof(int32));
}

// --------------------------------------------------------------------
// Write an int64_t to the flex file in uncompressed mode. Returns the number
// of bytes written to the file and updates the disk_value_size member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteNInt64(int64_t value)
  
{
  WR_LE_INT64 (value);
  return FLWriteN(&value, sizeof(int64_t));
}

// --------------------------------------------------------------------
// Write an float to the flex file in uncompressed mode. Returns the number
// of bytes written to the file and updates the disk_value_size member.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLWriteNFloat(float value)
   
{
  WR_LE_FLOAT (value);
  return FLWriteN(&value, sizeof(float));
}

// --------------------------------------------------------------------
// Write an double to the flex file in uncompressed mode. Returns the number
// of bytes written to the file and updates the disk_value_size member.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLWriteNDouble(double value)
  
{
  WR_LE_DOUBLE (value);
  return FLWriteN(&value, sizeof(double));
}


// --------------------------------------------------------------------
// Write an Int8 to the flex file based on the compression mode. Returns 
// the number of bytes written to the file and updates the disk_value_size 
// member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteInt8(int8 value)
  
{
  return FLWrite(&value, sizeof(int8));
}

// --------------------------------------------------------------------
// Write an Int16 to the flex file based on the compression mode. Returns 
// the number of bytes written to the file and updates the disk_value_size 
// member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteInt16(int16 value)
  
{
  WR_LE_INT16 (value);
  return FLWrite(&value, sizeof(int16));
}

// --------------------------------------------------------------------
// Write an Int32 to the flex file based on the compression mode. Returns 
// the number of bytes written to the file and updates the disk_value_size 
// member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteInt32(int32 value)
  
{
  WR_LE_INT32 (value);
  return FLWrite(&value, sizeof(int32));
}

// --------------------------------------------------------------------
// Write an int64_t to the flex file based on the compression mode. Returns
// the number of bytes written to the file and updates the disk_value_size 
// member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteInt64(int64_t value)
  
{
  WR_LE_INT64 (value);
  return FLWrite(&value, sizeof(int64_t));
}

// --------------------------------------------------------------------
// Write an float to the flex file based on the compression mode. Returns 
// the number of bytes written to the file and updates the disk_value_size 
// member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteFloat(float value)
  
{
  WR_LE_FLOAT (value);
  return FLWrite(&value, sizeof(float));
}

// --------------------------------------------------------------------
// Write an double to the flex file based on the compression mode. Returns
// the number of bytes written to the file and updates the disk_value_size 
// member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteDouble(double value)
  
{
  WR_LE_DOUBLE (value);
  return FLWrite(&value, sizeof(double));
}



  //======================================================================================
  // Write Array methods
  //======================================================================================


// --------------------------------------------------------------------
// Write an array of Int8s to the flex file in uncompressed mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int8s. The return value is the number of bytes written 
// to the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteNInt8Array(int8* value, int num_elements)
  
{
  return FLWriteN (value, num_elements* sizeof(int8));
}




// --------------------------------------------------------------------
// Write an array of Int16s to the flex file in uncompressed mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int16s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteNInt16Array(int16* value, int num_elements)
  
{
  int16* temp_value = value;
#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  temp_value = (int16*) alloca (num_elements * sizeof (int16));
  memcpy(temp_value, value, num_elements*sizeof(int16));
  for (int index = 0; index < num_elements; index++)
    WR_LE_INT16(temp_value[index]);
#endif

  return FLWriteN (temp_value, num_elements* sizeof(int16));

}

// --------------------------------------------------------------------
// Write an array of Int32s to the flex file in uncompressed mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int32s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteNInt32Array(int32* value, int num_elements)
  
{
  int32* temp_value = value;
#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  temp_value = (int32*) alloca (num_elements * sizeof (int32));
  memcpy(temp_value, value, num_elements*sizeof(int32));
  for (int index = 0; index < num_elements; index++)
    WR_LE_INT32(temp_value[index]);
#endif

  return FLWriteN (temp_value, num_elements* sizeof(int32));
}

// --------------------------------------------------------------------
// Write an array of int64_ts to the flex file in uncompressed mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int64_ts. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteNInt64Array(int64_t* value, int num_elements)
  
{
  int64_t* temp_value = value;
#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  temp_value = (int64_t*) alloca (num_elements * sizeof (int64_t));
  memcpy(temp_value, value, num_elements*sizeof(int64_t));
  for (int index = 0; index < num_elements; index++)
    WR_LE_INT64(value[index]);
#endif

  return FLWriteN (value, num_elements* sizeof(int64_t));
}


// --------------------------------------------------------------------
// Write an array of floats to the flex file in uncompressed mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int32s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteNFloatArray(float* value, int num_elements)
  
{
  float* temp_value = value;
#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  temp_value = (float*) alloca (num_elements * sizeof (float));
  memcpy(temp_value, value, num_elements*sizeof(float));
  for (int index = 0; index < num_elements; index++)
    WR_LE_FLOAT(temp_value[index]);
#endif

  return FLWriteN (temp_value, num_elements* sizeof(float));
}

// --------------------------------------------------------------------
// Write an array of doubles to the flex file in uncompressed mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int64_ts. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteNDoubleArray(double* value, int num_elements)
  
{
  double* temp_value = value;
#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  temp_value = (double*) alloca (num_elements * sizeof (double));
  memcpy(temp_value, value, num_elements*sizeof(double));
  for (int index = 0; index < num_elements; index++)
    WR_LE_DOUBLE(temp_value[index]);
#endif

  return FLWriteN (temp_value, num_elements* sizeof(double));
}



// --------------------------------------------------------------------
// Write an array of Int8s to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int8s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteInt8Array(const int8* value, int num_elements)
  
{
  return FLWrite (value, num_elements* sizeof(int8));
}


// --------------------------------------------------------------------
// Write an array of Int16s to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int16s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteInt16Array(int16* value, int num_elements)
  
{
  int16* temp_value = value;
#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  temp_value = (int16*) alloca (num_elements * sizeof (int16));
  memcpy(temp_value, value, num_elements*sizeof(int16));
  for (int index = 0; index < num_elements; index++)
    WR_LE_INT16(temp_value[index]);
#endif

  return FLWrite (temp_value, num_elements* sizeof(int16));

}

// --------------------------------------------------------------------
// Write an array of Int32s to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int32s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteInt32Array(int32* value, int num_elements)
  
{
  int32* temp_value = value;
#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  temp_value = (int32*) alloca (num_elements * sizeof (int32));
  memcpy(temp_value, value, num_elements*sizeof(int32));
  for (int index = 0; index < num_elements; index++)
    WR_LE_INT32(temp_value[index]);
#endif

  return FLWrite (temp_value, num_elements* sizeof(int32));
}

// --------------------------------------------------------------------
// Write an array of int64_ts to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int64_ts. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLWriteInt64Array(int64_t* value, int num_elements)
  
{
  int64_t* temp_value = value;
#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  temp_value = (int64_t*) alloca (num_elements * sizeof (int64_t));
  memcpy(temp_value, value, num_elements*sizeof(int64_t));
  for (int index = 0; index < num_elements; index++)
    WR_LE_INT64(temp_value[index]);
#endif

  return FLWrite (temp_value, num_elements* sizeof(int64_t));
}


// --------------------------------------------------------------------
// Write an array of floats to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int32s. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLWriteFloatArray(float* value, int num_elements)
  
{
  float* temp_value = value;
#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  temp_value = (float*) alloca (num_elements * sizeof (float));
  memcpy(temp_value, value, num_elements*sizeof(float));
  for (int index = 0; index < num_elements; index++)
    WR_LE_FLOAT(temp_value[index]);
#endif

  return FLWrite (temp_value, num_elements* sizeof(float));
}

// --------------------------------------------------------------------
// Write an array of int64_ts to the flex file based on the compression mode. 
// The array is written to the file as an int (the number of elements) followed
// by num_elements of int64_ts. The return value is the number of bytes written 
// to the file. The method also update the disk_value_size value member.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLWriteDoubleArray(double* value, int num_elements)
  
{
  double* temp_value = value;
#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  temp_value = (double*) alloca (num_elements * sizeof (double));
  memcpy(temp_value, value, num_elements*sizeof(double));
  for (int index = 0; index < num_elements; index++)
    WR_LE_DOUBLE(temp_value[index]);
#endif

  return FLWrite (temp_value, num_elements* sizeof(double));
}


//======================================================================================
// Flex file read methods, each method is for a specific value type. This
// is required so the proper byte swapping can be done before writing the
// value based on the CPU architecture the file is created for.
//======================================================================================


//======================================================================================
// Read simple type methods
//======================================================================================


// --------------------------------------------------------------------
// Read uncompressed int8 from the flex file. Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLReadNInt8 (int8& value)
  
{
  return FLReadN(&value, sizeof(int16));
}

// --------------------------------------------------------------------
// Read uncompressed int16 from the flex file. Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLReadNInt16 (int16& value)
  
{
  int bytes_read = FLReadN(&value, sizeof(int16));
  RD_LE_INT16 (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read uncompressed int32 from the flex file. Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLReadNInt32 (int32& value)
  
{
  int bytes_read = FLReadN(&value, sizeof(int32));
  RD_LE_INT32 (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read uncompressed int64_t from the flex file. Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLReadNInt64 (int64_t& value)
  
{
  int bytes_read = FLReadN(&value, sizeof(int64_t));
  RD_LE_INT64 (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read uncompressed float from the flex file. Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLReadNFloat (float& value)
  
{
  int bytes_read = FLReadN(&value, sizeof(float));
  RD_LE_FLOAT (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read uncompressed double from the flex file. Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLReadNDouble (double& value)
  
{
  int bytes_read = FLReadN(&value, sizeof(double));
  RD_LE_DOUBLE (value);
  return bytes_read;
}


// --------------------------------------------------------------------
// Read an int8 from the flex file (reads compressed or uncompressed value)
// based on the write_mode for this section). Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLreadInt8 (int8& value)
  
{
  return FLRead(&value, sizeof(int8));
}

// --------------------------------------------------------------------
// Read an int16 from the flex file (reads compressed or uncompressed value)
// based on the write_mode for this section). Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLreadInt16 (int16& value)
  
{
  int bytes_read = FLRead(&value, sizeof(int16));
  RD_LE_INT16 (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an int32 from the flex file (reads compressed or uncompressed value)
// based on the write_mode for this section). Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLreadInt32 (int32& value)
  
{
  int bytes_read = FLRead(&value, sizeof(int32));
  RD_LE_INT32 (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an int64_t from the flex file (reads compressed or uncompressed value)
// based on the write_mode for this section). Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLreadInt64 (int64_t& value)
  
{
  int bytes_read = FLRead(&value, sizeof(int64_t));
  RD_LE_INT64 (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an float from the flex file (reads compressed or uncompressed value)
// based on the write_mode for this section). Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLreadFloat (float& value)
  
{
  int bytes_read = FLRead(&value, sizeof(float));
  RD_LE_FLOAT (value);
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an double from the flex file (reads compressed or uncompressed value)
// based on the write_mode for this section). Returns the number of
// bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLreadDouble (double& value)
  
{
  int bytes_read = FLRead(&value, sizeof(double));
  RD_LE_DOUBLE (value);
  return bytes_read;
}

//======================================================================================
// Read array methods
//======================================================================================


// --------------------------------------------------------------------
// Read an an array of int8s from the flex file in uncompressed mode. 
// Returns the number of bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLReadNInt8Array (int8* value, int num_elements)
  
{
  return FLReadN(value, sizeof(int8)*num_elements);
}

// --------------------------------------------------------------------
// Read an an array of int16s from the flex file in uncompressed mode. 
// Returns the number of bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLReadNInt16Array (int16* value, int num_elements)
  
{
  int bytes_read = FLReadN(value, sizeof(int16)*num_elements);

#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_LE_INT16 (value[index]);
    }
#endif  
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of int32s from the flex file in uncompressed mode. 
// Returns the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLReadNInt32Array (int32* value, int num_elements)
  
{
  int bytes_read = FLReadN(value, sizeof(int32)*num_elements);

#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_LE_INT32 (value[index]);
    }
#endif  
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of int64_ts from the flex file in uncompressed mode. 
// Returns the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLReadNInt64Array (int64_t* value, int num_elements)
  
{
  int bytes_read = FLReadN(value, sizeof(int64_t)*num_elements);

#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_LE_INT64 (value[index]);
    }
#endif  
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of floats from the flex file in uncompressed mode. 
// Returns the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLReadNFloatArray (float* value, int num_elements)
  
{
  int bytes_read = FLReadN(value, sizeof(float)*num_elements);

#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_LE_FLOAT (value[index]);
    }
#endif
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of doubles from the flex file in uncompressed mode. 
// Returns the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLReadNDoubleArray (double* value, int num_elements)
  
{
  int bytes_read = FLReadN(value, sizeof(double)*num_elements);

#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_LE_DOUBLE (value[index]);
    }
#endif
  return bytes_read;

}



// --------------------------------------------------------------------
// Read an an array of int8s from the flex file (reads compressed or 
// uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLreadInt8Array (int8* value, int num_elements)
  
{
  return FLRead(value, sizeof(int8)*num_elements);
}

// --------------------------------------------------------------------
// Read an an array of int16s from the flex file (reads compressed or 
// uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file.
// --------------------------------------------------------------------
 int EVf_FlexFileIO_LE::
FLreadInt16Array (int16* value, int num_elements)
  
{
  int bytes_read = FLRead(value, sizeof(int16)*num_elements);

#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_LE_INT16 (value[index]);
    }
#endif  
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of int32s from the flex file (reads compressed or 
// uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLreadInt32Array (int32* value, int num_elements)
  
{
  int bytes_read = FLRead(value, sizeof(int32)*num_elements);

#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_LE_INT32 (value[index]);
    }
#endif  
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of int64_ts from the flex file (reads compressed or 
// uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLreadInt64Array (int64_t* value, int num_elements)
  
{
  int bytes_read = FLRead(value, sizeof(int64_t)*num_elements);

#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_LE_INT64 (value[index]);
    }
#endif  
  return bytes_read;
}



// --------------------------------------------------------------------
// Read an an array of floats from the flex file (reads compressed or 
// uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLreadFloatArray (float* value, int num_elements)
  
{
  int bytes_read = FLRead(value, sizeof(float)*num_elements);

#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_LE_FLOAT (value[index]);
    }
#endif
  return bytes_read;
}

// --------------------------------------------------------------------
// Read an an array of doubles from the flex file (reads compressed or 
// Uncompressed value) based on the write_mode for this section). Returns 
// the number of bytes read from the file.
// --------------------------------------------------------------------
int EVf_FlexFileIO_LE::
FLreadDoubleArray (double* value, int num_elements)
  
{
  int bytes_read = FLRead(value, sizeof(double)*num_elements);

#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
  for (int index = 0; index < num_elements; index++)
    {
      RD_LE_DOUBLE (value[index]);
    }
#endif
  return bytes_read;

}



//#########################################################################
// EVf_FlexHeader I/O methods
//#########################################################################


//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
int EVf_FlexHeader::FlexRead()
{
  int bytes_read = 0;
  file_ptr->seekg(0, std::fstream::beg);
  double revision;
  bytes_read += FLReadNInt32Array((int32*)header,4);
  bytes_read += FLReadNDouble(revision);
  bytes_read += FLReadNInt32((int32&)toc_offset);
  bytes_read += FLReadNInt32((int32&)free_offset);
  bytes_read += FLReadNInt32Array((int32*)pad,9);
  bytes_read += FLReadNInt32((int32&)file_arch);
  if (check_rev)
    {
      int err_stat = CheckHeader();  // non_zero is error
      if (err_stat ) {
	return FALSE;    // error if not a Flexfile
      }

      if (pad[7] == 0xffffffff) {
          // reading old style revision number,
          majorRevision = trunc(revision);
          minorRevision = 0;
      }
      else {
          // new file, major revision is pad[7], minor revision is pad[8]
          majorRevision = pad[7];
          minorRevision = pad[8];
      }
    }
  return bytes_read;
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
int EVf_FlexHeader::
FlexWrite()
{
  int bytes_written = 0;
  file_ptr->seekp(0, std::fstream::beg);
  
  double revision = majorRevision;
  if (minorRevision > 0)
      // update double revisoin so old releases will see this upf as newer
      revision += 0.1;
  bytes_written = FLWriteNInt32Array((int32*)header, 4);
  bytes_written += FLWriteNDouble(revision);
  bytes_written += FLWriteNInt32((int)toc_offset);
  bytes_written += FLWriteNInt32((int32)free_offset);
  bytes_written += FLWriteNInt32Array((int32*)pad, 7);
  if (minorRevision > 0) {
      // if new minor number write new style data
      bytes_written += FLWriteNInt32((int32)majorRevision);
      bytes_written += FLWriteNInt32((int32)minorRevision);
  }
  else {
      // minor number is 0, write old style file.
      bytes_written += FLWriteNInt32Array((int32*)pad, 2);
  }
  bytes_written += FLWriteNInt32(file_arch);
  return bytes_written;
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
int EVf_FlexHeader::
GetBaseHeaderSize()
{ 
  return 4 * sizeof(unsigned) + sizeof(double) + 2*sizeof(bytes) + 10* sizeof(int32);
}



//#########################################################################
// EVf_Section I/O methods
//#########################################################################


//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
int EVf_Section::FlexRead()
{
  int bytes_read = 0;
  
  bytes_read += FLReadNInt32(value1);
  bytes_read += FLReadNInt32(value2);
  if (section_id == EVf_FlexToc_ID || section_id == EVf_FlexVToc_ID)
    {
      bytes_read += FLReadNInt32(disk_data_size);
      bytes_read += FLReadNInt32(unused_bytes);
    }
  return bytes_read;
}


//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
int EVf_Section::
FlexWrite()
{
  int bytes_written =0;

  bytes_written += FLWriteNInt32(value1);
  bytes_written += FLWriteNInt32(value2);
  if (section_id == EVf_FlexToc_ID || section_id == EVf_FlexVToc_ID)
    {
      bytes_written += FLWriteNInt32(disk_data_size);
      bytes_written += FLWriteNInt32(unused_bytes);
    }
  return (int) bytes_written;
}

// --------------------------------------------------------------------
// Returns the size of the header section that is written to the disk.
// This is the size of the EVf_Section::FlexWrite data. This is used for
// testing purposes only.
// --------------------------------------------------------------------
int EVf_Section::
GetBaseSectionSize()
{ 
  return 2* sizeof(int); 
}

//#########################################################################
// EVf_FlexToc I/O methods
//#########################################################################

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
int EVf_FlexToc::FlexRead()
{
  int bytes_read = 0;
  int num_sections = 0;
  EVf_Section::FlexRead();

  bytes_read += FLReadVIntArray(&section_id);
  bytes_read += FLReadVIntArray(&section_occurrence);
  bytes_read += FLReadVIntArray(&section_offset);
  bytes_read += FLReadVIntArray(&section_size);
  bytes_read += FLReadVIntArray(&section_unused_bytes);
  bytes_read += FLInitVIntArray(&section_pointer);
  int retval = bytes_read;
  return retval;
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
int EVf_FlexToc::
FlexWrite()
{
  int bytes_written = 0;
  EVf_Section::FlexWrite();
  bytes_written += FLWriteVIntArray(&section_id);
  bytes_written += FLWriteVIntArray(&section_occurrence);
  bytes_written += FLWriteVIntArray(&section_offset);
  bytes_written += FLWriteVIntArray(&section_size);
  bytes_written += FLWriteVIntArray(&section_unused_bytes);
  bytes_written += FLWriteVIntArraySizes(&section_pointer);
  return bytes_written;
}


//#########################################################################
// EVf_FlexVToc I/O methods
//#########################################################################

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
int EVf_FlexVToc::
FlexRead()
{
  int bytes_read = 0;
  int read_sizes = FALSE;
    
                 
  EVf_Section::FlexRead();


  bytes_read += FLReadVIntArray(&section_id);
  bytes_read += FLReadVInt2dBlock(&section_offset);
  bytes_read += FLReadVInt2dBlock(&section_size);
  bytes_read += FLReadVInt2dBlock(&section_unused_bytes);

  bytes_read += FLReadVIntArray(&section_address);
  bytes_read += FLInitVInt2dBlock(&section_pnt);

  int retval = TRUE;
  return retval;

}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
int EVf_FlexVToc::
FlexWrite()
{
  int bytes_written = 0;
  EVf_Section::FlexWrite();
  bytes_written += FLWriteVIntArray(&section_id);
  bytes_written += FLWriteVInt2dBlock(&section_offset);
  bytes_written += FLWriteVInt2dBlock(&section_size);
  bytes_written += FLWriteVInt2dBlock(&section_unused_bytes);
  bytes_written += FLWriteVIntArray(&section_address);
  bytes_written += FLWriteVInt2dBlockSizes(&section_pnt);
  return bytes_written;
}




/* -------------------------------------------------------------------------- */
static const char* SectionNames[] = {
    "Empty_Section_ID",
    "EVf_FlexToc",
    "EVf_FlexVToc",
    "EVf_Test",
    "EVf_String",
    "EVf_LVEntryData",
    "EVf_LVWftids",
    "EVf_PinList",
    "EVf_LVPatternLabels",
    "EVf_LVPinRateData",
    "EVf_WSSetup",
    "EVf_CPGGwids",
    "EVf_CPGSignalHeader",
    "EVf_CPGWaveformSymbol",
    "EVf_Label",
    "EVf_VecSignalData",
    "EVf_VecMicroCode",
    "EVf_VecMicroData",
    "EVf_LabelRef",
    "EVf_VecWid",
    "EVf_VecHeader",
    "EVf_VecComment",
    "EVf_SignalData_1",
    "EVf_SignalData_2",
    "EVf_PatternNames",
    "EVf_SignalNames",
    "EVf_HardwareReq",
    "EVf_AliasDefs",
    "EVf_WaveformRef",
    "EVf_WidUsage",
    "EVf_WaveformVec",
    "EVf_WaveformUsage",
    "EVf_VCFNames",
    "EVf_VCF_Usage",
    "EVf_LastSection",
    "Section_Name_Unknown",
};
//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
const char* GetSectionName(EVf_Section_ID id)
{
    id = id >= 35 ? (EVf_Section_ID) 35 : id;
    return SectionNames[id];
};

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:




