







#include <stdio.h>
#include "ltxzip_obj.hxx"






//-------------------------------------------------------------
//-------------------------------------------------------------
ltxzip::ltxzip():
  vec_uncompressed(NULL),
  uncompressed_length(0),
  decompressed_length(0),
  vec_compressed_size(0),
  vec_compressed(NULL),
  current_position(0),
  rle_length(0),
  rle_count(0),
  rle_acc(0),
  it_compressed(NULL),
  bit_mask_compressed(0),
  read_position(0),
  write_position(0),
  done(FALSE)

{
}

//-------------------------------------------------------------
//-------------------------------------------------------------

ltxzip::~ltxzip() {

    if (vec_uncompressed) {delete [] vec_uncompressed;vec_uncompressed = 0;}
    if (vec_compressed) {delete [] vec_compressed;vec_compressed = 0;}
    
  }

//-------------------------------------------------------------
// Given an array of uncompressed data of the specified size,
// compress the data into a buffer that the function creates
// and return the size of the compressed data in that buffer.
//-------------------------------------------------------------

void ltxzip::
make_packet (int uncompressed_size, 
	     ltx_char* uncompressed_data,
	     int& compressed_size,
	     ltx_byte*& compressed_data)


{
unsigned char uncompressed_length_crc;
unsigned int compressed_crc;

// if the object was previously used to decompress, remove the
// uncompressed data buffer.
if (vec_uncompressed != NULL) {delete[] vec_uncompressed; vec_uncompressed = 0;}

vec_uncompressed = uncompressed_data;
uncompressed_length = uncompressed_size;

// create a buffer for the decompressed data if it has not already been
// created.

if (vec_compressed == NULL) {vec_compressed = new ltx_byte[max_decompressed_words*2];}

vec_compressed_size =0;

// length field
vec_compressed[vec_compressed_size] = (uncompressed_length >> 16);
vec_compressed_size++;
vec_compressed[vec_compressed_size] = (uncompressed_length >> 8);
vec_compressed_size++;
vec_compressed[vec_compressed_size] = (uncompressed_length & 0xFF);

// crc for length field
uncompressed_length_crc = crc8_calc(vec_compressed, 0, index_uncompressed_length_crc);
vec_compressed_size++;
vec_compressed[vec_compressed_size] = (uncompressed_length_crc);

compress();

// crc for compressed data
compressed_crc = crc32_calc(vec_compressed, index_compressed, vec_compressed_size +1);
//if ((compressed_crc & 0XFFFFF000) == 0XDC0DE000) {
//    printf ("################ Found HW Decompression DC0DE crc32 error condition \n");
// }
vec_compressed_size++;
vec_compressed[vec_compressed_size] = (compressed_crc >> 24);
vec_compressed_size++;
vec_compressed[vec_compressed_size] = (compressed_crc >> 16);
vec_compressed_size++;
vec_compressed[vec_compressed_size] = (compressed_crc >> 8);
vec_compressed_size++;
vec_compressed[vec_compressed_size] = (compressed_crc & 0xFF);

// compressed size is current pointing at the last data written, increment
// by one to get the size of the buffer
vec_compressed_size++;
compressed_size = vec_compressed_size;
compressed_data = vec_compressed;

// compression is done, reset uncompressed to NULL for the next compression.
// leave the vec_compress buffer that was created, so the next compress can
// reuse the space
vec_uncompressed = NULL;
return;
}



//-------------------------------------------------------------
// Given an array of compressed data of the specified size, 
// decompress the data into a buffer the the function creates,
// and return the size of the decompressed data. The return value 
// of the function will be a return status: 0 means decompress OK, -1 means
// compress_data_crc_error, -2 means uncompress_length_crc_error.
// -3 means both compress_data_crc_error and uncompress_length_crc_error
//-------------------------------------------------------------
int ltxzip::
expand_packet (int compressed_size,
	       ltx_byte* compressed_data,
	       int& uncompressed_len,
	       ltx_char*& uncompressed_data,
	       int uncompressed_buffer_size)
		   

{
  int uncompressed_length_crc_error = TRUE;
  int compressed_crc_error = TRUE;

  // if the object was previously used to compress, remove the
  // compressed data buffer.
  if (vec_compressed != NULL) {delete[] vec_compressed; vec_compressed = 0;}

  vec_compressed = compressed_data;
  vec_compressed_size = compressed_size;

  // if use_buffer is TRUE then check if vec_uncompressed is not NULL.
  // if not NULL then delete the buffer and then assign the pointer to
  // the user's buffer.
   if (uncompressed_buffer_size > 0) {
    if(vec_uncompressed != NULL) {delete [] vec_uncompressed; vec_uncompressed = 0;}

    vec_uncompressed = uncompressed_data;
  }
  else {
  // create the buffer for the uncompressed data if it has not already
  // been created.
  if (vec_uncompressed == NULL) vec_uncompressed = new ltx_char[max_decompressed_words];
  }


  uncompressed_length_crc_error = crc8_check(vec_compressed, 0, index_compressed);
  compressed_crc_error = crc32_check(vec_compressed, index_compressed, compressed_size);

  if (uncompressed_length_crc_error || compressed_crc_error)
    {
      int error_code;
      if (compressed_crc_error && uncompressed_length_crc_error)
	error_code = -3;
      else 
	{
	  if (uncompressed_length_crc_error)
	    error_code = -2;
	  else
	    error_code = -1;
	}
      return error_code;
    }
  int uncompressed_data_length = get_uncompressed_length();
  if (uncompressed_data_length > uncompressed_buffer_size)
    return -4;
  
  decompress();

  // IF using user_buffer then set vec_uncompressed back to NULL.
  // else set users pointer to our uncompressed buffer.
  if(uncompressed_buffer_size > 0) {
    vec_uncompressed = NULL;
  }
  else {
    uncompressed_data = vec_uncompressed;
  }
  uncompressed_len = decompressed_length;
  // decompression is done, reset compressed to NULL for the next decompression.
  // leave the vec_uncompress buffer that was created, so the next uncompress can
  // reuse the space
  vec_compressed = NULL;
  return 0;
}




//-------------------------------------------------------------
//-------------------------------------------------------------
unsigned int ltxzip::get_uncompressed_length() const
{
ltx_byte* it = &vec_compressed[index_uncompressed_length];

unsigned int length = *it << 16;
it++;
length |= *it << 8;
it++;
length |= *it;

return length;
}



//-------------------------------------------------------------
//-------------------------------------------------------------
unsigned char ltxzip::get_uncompressed_length_crc() const
{

ltx_byte* it = &vec_compressed[index_uncompressed_length_crc];
return *it;
}



//-------------------------------------------------------------
//-------------------------------------------------------------
unsigned int ltxzip::get_compressed_crc() const
{

unsigned int crc32;
ltx_byte* it = &vec_compressed[vec_compressed_size - 4];

crc32 = *it << 24;
it++;
crc32 |= *it << 16;
it++;
crc32 |= *it << 8;
it++;
crc32 |= *it;

return crc32;
}

