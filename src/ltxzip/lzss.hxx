
#ifndef _LZSS_H
#define _LZSS_H



#include <ltxzip_obj.hxx>





const ltx_char invalid_char = 0xFFFF;

const int ltx_char_bits = 12;

// LTXZIP_INDEX_BITS tells how many bits we allocate to indices into the text window.
// This directly determines the window_size.

// length_bits tells how many bits we allocate for the length of an encode phrase.
// This and the match_length encoding determine the size of the look ahead buffer.
const int length_bits = 6;

const int window_size = 1 << LTXZIP_INDEX_BITS;
const int window_size_minus_one = (1 << LTXZIP_INDEX_BITS) -1;

// break even = (1 + LTXZIP_INDEX_BITS + length_bits) / (1 + ltx_char_bits)
const int match_length_min = 2;

const int look_ahead_size = (1 << length_bits) + 8;

// tree_root always points to the root node of the binary phrase tree
const int tree_root= window_size;

// unused is a node that doesn't have a phrase
const int unused = window_size + 1;


const int rle_count_max_bits = 16;
const int rle_length_max_bits = 5;




// program scope variables

struct s_statistics
{
int literal;
int dict[look_ahead_size + 1];
int rle[look_ahead_size + 1][(1 << 16)];
};
extern s_statistics statistics;





#endif
