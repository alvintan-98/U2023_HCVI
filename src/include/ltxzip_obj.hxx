


#ifndef _LTXZIP_OBJ_H
#define _LTXZIP_OBJ_H

#include <mtplib/mtp_boolean.h>





// ltxzip does compression with LZSS and run length encoding


/*

ltxzip packet format:
    length of uncompressed data (in ltx_char)   24 bits
    crc for length of uncompressed data          8 bits
    compressed data                              0 to 192M bits
    pad (0s)                                     0 to 7 bits
    crc for compressed data                     32 bits

*/




typedef unsigned short ltx_char;
typedef unsigned char ltx_byte;

#define max_decompressed_words  131072 // 8k 16bit words
#define index_uncompressed_length 0
#define index_uncompressed_length_crc  3
#define index_compressed  4
#define LTXZIP_INDEX_BITS 12



class ltxzip
{

public:

  //-------------------------------------------------------------
  //-------------------------------------------------------------
  ltxzip();

  //-------------------------------------------------------------
  //-------------------------------------------------------------
  ~ltxzip();

  //-------------------------------------------------------------
  // Given an array of uncompressed data of the specified size,
  // compress the data into a buffer that the function creates
  // and return the size of the compressed data in that buffer.
  //-------------------------------------------------------------
  
  void make_packet (int uncompressed_size, 
		    ltx_char* uncompressed_data,
		    int& compressed_size,
		    ltx_byte*& compressed_dat);
  

  //-------------------------------------------------------------
  // Given an array of compressed data of the specified size, 
  // decompress the data into a buffer the the function creates,
  // and return the size of the decompressed data. 
  // The return value of the function
  // will be a return status: 0 means decompress OK, -1 means
  // compress_data_crc_error, -2 means uncompress_length_crc_error.
  //-------------------------------------------------------------
  int expand_packet (int compressed_size,
		     ltx_byte* compressed_data,
		     int& uncompressed_len,
		     ltx_char*& uncompressed_data,
		     int uncompressed_buffer_size = -1);
  

  //-------------------------------------------------------------
  //-------------------------------------------------------------
  unsigned int get_uncompressed_length() const;

  //-------------------------------------------------------------
  //-------------------------------------------------------------
  ltx_byte get_uncompressed_length_crc() const;

  //-------------------------------------------------------------
  //-------------------------------------------------------------
  unsigned int get_compressed_crc() const;


private:
  ltx_char* vec_uncompressed;
  int uncompressed_length;
  int decompressed_length;
  
  int vec_compressed_size;
  ltx_byte* vec_compressed;

  int current_position;
  int rle_length;
  int rle_count;
  int rle_acc;

  ltx_byte* it_compressed;
  ltx_byte  bit_mask_compressed;
  int bit_index;
  int read_position;
  int write_position;

  int done;
  // the window of previously seen text, and the current look ahead text
  ltx_char window[1 << LTXZIP_INDEX_BITS];



  void compress();
  inline int MOD_WINDOW(int a);
  void InitTree(int r);
  void ContractNode(int old_node, int new_node);
  void ReplaceNode(int old_node, int new_node);
  int FindNextNode(int node);
  void DeleteString(int p);
  int AddString(int new_node, int *match_position);
  void compare_rle(int uncompressed_index);
  
  
  
  void decompress();
  inline void write_decompressed(ltx_char decompressed_char);
  void decompress_rle();
  int read_rle_length_bits();
  int read_match_length_bits();
  
  
  void write_bits(ltx_byte*& it,
		  ltx_byte &bit_mask,
		  int c,
		  int nbits);

  int read_bits(int nbits);
  
  int read_one_bit();
  };



int          crc32_check(ltx_byte* buff, int it_begin, int it_end);

int           crc8_check(ltx_byte* buff, int it_begin, int it_end);

unsigned int crc32_calc( ltx_byte* buff, int it_begin, int it_end);

ltx_byte      crc8_calc( ltx_byte* buff, int it_begin, int it_end);

#endif
