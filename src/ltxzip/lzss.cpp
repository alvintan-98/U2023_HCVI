







#include <stdio.h>

#include "lzss.hxx"






// ltxzip does compression with LZSS and run length encoding






// program scope variables

s_statistics statistics;



// file scope variables


// the binary tree of all of the strings in the window sorted in order
// the size of the window, plus one for the tree root, plus one for an unused node
static struct
{
int parent;
int smaller_child;
int larger_child;
} tree[window_size + 2];




// codes of the compressed data tokens
enum tokens
{
dictionary,
literal,
rle_4,
rle_8,
rle_16,
token_last = rle_16,
tokens_size
};

static struct
{
const int code;
const int code_bits;
} token[tokens_size] =
    {{0x0,  1},
     {0x2,  2},
     {0x6,  3},
     {0xE,  4},
     {0xF,  4}};



// codes of the match lengths
enum match_lengths
{
length_2_to_8,
length_9_to_72,
match_lengths_size
};

static struct
{
const int code;
const int code_bits;
} match_lengths[match_lengths_size] =
    {{0x0, 3},
     {0x7, 3}};



// codes of the rle lengths
enum rle_lengths
{
length_1,
length_2,
length_3_to_34,
rle_lengths_size
};

static struct
{
const int code;
const int code_bits;
} rle_lengths[rle_lengths_size] =
    {{0x0, 1},
     {0x2, 2},
     {0x3, 2}};









//---------------------------------------------------------------------
// write bits to the compressed buffer,
// incrementing the iterator and bit mask
//---------------------------------------------------------------------
void ltxzip::write_bits(ltx_byte*& it,
                        ltx_byte &bit_mask,
                        int c,
                        int nbits)
{

unsigned int source_bit_mask = 0;

source_bit_mask = 1 << (nbits - 1);
for (int j = 0; j < nbits; j++)
  {
    if (bit_mask == 0x80)
      {
	it++;
	vec_compressed_size++;
	*it = 0;
      }
    if (c & source_bit_mask)
      (*it) |= bit_mask;
    source_bit_mask >>= 1;
    bit_mask >>= 1;
    if (bit_mask == 0)
      bit_mask = 0x80;
  }
}

// ***************************************************************************** 

static int RBNumBytes[][8] = {
    { 0, 0, 0, 0, 0, 0, 0, 0 },                 // zero not valid
    { 2, 1, 1, 1, 1, 1, 1, 1 },                 // one bits
    { 2, 2, 1, 1, 1, 1, 1, 1 },                 // two bits
    { 2, 2, 2, 1, 1, 1, 1, 1 },                 // three bits
    { 2, 2, 2, 2, 1, 1, 1, 1 },                 // four bits
    { 2, 2, 2, 2, 2, 1, 1, 1 },                 // five bits
    { 2, 2, 2, 2, 2, 2, 1, 1 },                 // six bits
    { 2, 2, 2, 2, 2, 2, 2, 1 },                 // seven bits
    { 2, 2, 2, 2, 2, 2, 2, 2 },                 // eight bits
    { 3, 2, 2, 2, 2, 2, 2, 2 },                 // nine bits
    { 3, 3, 2, 2, 2, 2, 2, 2 },                 // ten bits
    { 3, 3, 3, 2, 2, 2, 2, 2 },                 // eleven bits
    { 3, 3, 3, 3, 2, 2, 2, 2 },                 // twelve bits
    { 3, 3, 3, 3, 3, 2, 2, 2 },                 // thirteen bits
    { 3, 3, 3, 3, 3, 3, 2, 2 },                 // fourteen bits
    { 3, 3, 3, 3, 3, 3, 3, 2 },                 // fifteen bits
    { 3, 3, 3, 3, 3, 3, 3, 3 },                 // sixteen bits
};

static int RBMask[] = {
    (1 << 0) - 1,                       // zero not valid
    (1 << 1) - 1,                       // one bits
    (1 << 2) - 1,                       // two bits
    (1 << 3) - 1,                       // three bits
    (1 << 4) - 1,                       // four bits
    (1 << 5) - 1,                       // five bits
    (1 << 6) - 1,                       // six bits
    (1 << 7) - 1,                       // seven bits
    (1 << 8) - 1,                       // eight bits
    (1 << 9) - 1,                       // nine bits
    (1 << 10) - 1,                      // ten bits
    (1 << 11) - 1,                      // eleven bits
    (1 << 12) - 1,                      // twelve bits
    (1 << 13) - 1,                      // thirteen bits
    (1 << 14) - 1,                      // fourteen bits
    (1 << 15) - 1,                      // fifteen bits
    (1 << 16) - 1,                      // sixteen bits
};

static ltx_byte masks[9] = {0, 1, 3, 7, 0xf, 0x1f, 0x3f, 0x7f, 0xff};

//---------------------------------------------------------------------
// read bits from vector,
// incrementing the iterator and bit mask
//---------------------------------------------------------------------
inline int ltxzip::read_bits(int nbits)
{
  if (nbits <= 16) {
    int nbytes = RBNumBytes[nbits][bit_index];
    bit_index = (bit_index + 32 - nbits) & 0x7;
    int value = *it_compressed << 16;
    if (nbytes > 1) {
    	it_compressed++;
	value |= (*it_compressed << 8);
	if (nbytes > 2) {
    	    it_compressed++;
            value |= *it_compressed;
	    value >>= bit_index + 1;
	}
	else
	    value >>= bit_index + 9;
    }
    else
	value >>= bit_index + 17;
    return value & RBMask[nbits];
  }
    int value = 0;
    int bits_left_in_byte = bit_index + 1;
    while (bits_left_in_byte < nbits) {
	value <<= bits_left_in_byte;
	value |= *it_compressed & masks[bits_left_in_byte];
	nbits -= bit_index + 1;
	bit_index = 7;
	it_compressed++;
	bits_left_in_byte = 8;
    }

    value <<= nbits;
    value |= (*it_compressed >> (bits_left_in_byte - nbits)) & masks[nbits];
    bit_index -= nbits;
    if (bit_index < 0) {
        bit_index = 7;
        it_compressed++;
    }
    return value;
}

//---------------------------------------------------------------------
// read a single bit from vector,
// incrementing the iterator and bit mask
//---------------------------------------------------------------------
inline int ltxzip::read_one_bit()
{

  int i = ((*it_compressed) & (1 << bit_index)) ? 1 : 0;

  if (--bit_index < 0)
    {
      bit_index = 7;
      it_compressed++;
    }
  return i;
}

// compression functions


//---------------------------------------------------------------------
// for index arithmetic on window and tree indices
//---------------------------------------------------------------------
inline int ltxzip::MOD_WINDOW(int a)
{

return a & window_size_minus_one;
}



//---------------------------------------------------------------------
// initialize every node with the unused code
// add a single phrase to the tree so it has a root node
//---------------------------------------------------------------------
void ltxzip::InitTree(int r)
{

    for (int i = 0; i < unused; i++)
        {
        tree[i].parent = unused;
        tree[i].larger_child = unused;
        tree[i].smaller_child = unused;
        }


    tree[tree_root].larger_child = r;
    tree[r].parent = tree_root;
}


//---------------------------------------------------------------------
// This routine is used when a node is being deleted.  The link to
// its descendant is broken by pulling the descendant in to overlay
// the existing link.
//---------------------------------------------------------------------
void ltxzip::ContractNode(int old_node, int new_node)
{
    tree[new_node].parent = tree[old_node].parent;
    if (tree[tree[old_node].parent].larger_child == old_node)
        tree[tree[old_node].parent].larger_child = new_node;
    else
        tree[tree[old_node].parent].smaller_child = new_node;
    tree[old_node].parent = unused;
}


//---------------------------------------------------------------------
// This routine is also used when a node is being deleted.  However,
// in this case, it is being replaced by a node that was not previously
// in the tree.
//---------------------------------------------------------------------
void ltxzip::ReplaceNode(int old_node, int new_node)
{
    int parent = tree[old_node].parent;
    if (tree[parent].smaller_child == old_node )
        tree[parent].smaller_child = new_node;
    else
        tree[parent].larger_child = new_node;
    tree[new_node] = tree[old_node];
    tree[tree[new_node].smaller_child].parent = new_node;
    tree[tree[new_node].larger_child].parent = new_node;
    tree[old_node].parent = unused;
}


//---------------------------------------------------------------------
// This routine is used to find the next smallest node after the node
// argument.  It assumes that the node has a smaller child.  We find
// the next smallest child by going to the smaller_child node, then
// going to the end of the larger_child descendant chain.
//---------------------------------------------------------------------
int ltxzip::FindNextNode(int node)
{
    int next = tree[node].smaller_child;
    while (tree[next].larger_child != unused)
        next = tree[next].larger_child;
    return(next);
}


//---------------------------------------------------------------------
// This routine performs the classic binary tree deletion algorithm.
// If the node to be deleted has a null link in either direction, we
// just pull the non-null link up one to replace the existing link.
// If both links exist, we instead delete the next link in order, which
// is guaranteed to have a null link, then replace the node to be deleted
// with the next link.
//---------------------------------------------------------------------
void ltxzip::DeleteString(int p)
{
    int  replacement = 0;

    if (tree[p].parent == unused)
        return;
    if (tree[p].larger_child == unused)
        ContractNode(p, tree[p].smaller_child);
    else if (tree[p].smaller_child == unused)
        ContractNode(p, tree[p].larger_child);
    else
        {
        replacement = FindNextNode(p);
        DeleteString(replacement);
        ReplaceNode(p, replacement);
        }
}


//---------------------------------------------------------------------
// This routine is responsible for adding the new node to the binary tree.
// It also has to find the best match among all the existing nodes in
// the tree, and return that to the calling routine.  To make matters
// even more complicated, if the new_node has a duplicate in the tree,
// the old_node is deleted, for reasons of efficiency.
//---------------------------------------------------------------------
int ltxzip::AddString(int new_node, int *match_position)
{
    int i = 0;
    int delta = 0;
    int *child;

    int test_node = tree[tree_root].larger_child;
    int match_length = 0;
    for ( ; ; )
        {

        for (i = 0; i < look_ahead_size; i++)
            {
            delta = window[MOD_WINDOW(new_node + i)] -
                    window[MOD_WINDOW(test_node + i)];
            if (delta != 0)
                break;
            }

        if (i >= match_length)
            {
            match_length = i;
            *match_position = test_node;
            if (match_length >= look_ahead_size)
                {
                ReplaceNode(test_node, new_node);
                return(match_length);
                }
            }

        if (delta >= 0)
            child = &tree[test_node].larger_child;
        else
            child = &tree[test_node].smaller_child;

        if (*child == unused)
            {
            *child = new_node;
            tree[new_node].parent = test_node;
            tree[new_node].larger_child = unused;
            tree[new_node].smaller_child = unused;
            return(match_length);
            }
        test_node = *child;
        }
}



//---------------------------------------------------------------------
// seaches for phrases that can be run length encoded
// rle phrases end with the last already encoded character
//---------------------------------------------------------------------

// This is the code which should be used for rle_16 encoding but
// it is not being used because of broken harware for VX4

#define MAX_RLE		rle_count_max_bits

void ltxzip::compare_rle(int uncompressed_index)
{
ltx_char look_ahead_char;

// outer loop is for each rle phrase length
for (rle_length = 1; rle_length < (1 << rle_length_max_bits) + 2; rle_length++)
    {
    int rle_char_count = 0;
    int diff = 0;

    rle_count = 0;
    rle_acc = 0;
    while (diff == 0 && rle_count < (1 << MAX_RLE))
        {
        // test for matching phrase of rle phrase length
        for (int i = 0; i < rle_length; i++)
            {
            if (rle_char_count < look_ahead_size)
                look_ahead_char = window[MOD_WINDOW(current_position + rle_char_count)];
            else if (uncompressed_index != uncompressed_length)
                {
                look_ahead_char = vec_uncompressed[uncompressed_index];
                uncompressed_index++;
                }
            else
                look_ahead_char = invalid_char;
            diff = window[MOD_WINDOW(current_position - rle_length + i)] - look_ahead_char;
            rle_char_count++;
            if (diff != 0)
                break;
            }
        if (diff == 0)
            {
            rle_count++;
            if (rle_acc < look_ahead_size)
                rle_acc += rle_length;
            }
        }
    if (rle_count)
        break;
    }
}




/*
 * This is the compression routine.  It has to first load up the look
 * ahead buffer, then go into the main compression loop.
 * The main loop decides whether to output a single character token,
 * an index/length token that defines a phrase,
 * or an rle token with rle phrase length and rle count.
 * Once the token has been sent out, another loop has to run.
 * The second loop reads in new characters,
 * deletes the strings that are overwritten by the new character,
 * then adds the strings that are created by the new character.
 */
void ltxzip::compress()
{
    int initial_buffer = FALSE;
    int i = 0;
    int look_ahead_bytes = 0;
    int replace_count = 0;
    int match_length = 0;
    int match_position = 0;
    int print_token_info = FALSE;
    int uncompressed_index = 0;


    // initialization
    rle_length = 0;
    rle_count = 0;
    rle_acc = 0;


    {
    current_position = 0;

    it_compressed = &vec_compressed[vec_compressed_size];

    bit_mask_compressed = 0x80;

    for (i = 0; i < window_size; i++)
        window[i] = invalid_char;

    for (i = 0; i < look_ahead_size; i++)
        {
        if (uncompressed_index < uncompressed_length)
            {
            window[MOD_WINDOW(current_position + i)] = vec_uncompressed[uncompressed_index];
	    uncompressed_index++;
            }
        else
            break;
        }
    look_ahead_bytes = i;
    InitTree(current_position);
    match_length = 0;
    match_position = 0;
    initial_buffer = TRUE;
    }


    // main loop
    while (look_ahead_bytes > 0)
        {


        if (initial_buffer)
            initial_buffer = FALSE;
        else
            {
            // new characters to look ahead buffer,
            // update tree
            // search for match
            for (i = 0; i < replace_count; i++)
                {

                // test for jump past rle characters
                if ((rle_length * rle_count) > rle_acc)
		  if (i == (rle_acc - look_ahead_size))
		      {
			uncompressed_index += (rle_length * rle_count) - rle_acc;
		      }

                if (uncompressed_index < uncompressed_length)
                    {
                    window[MOD_WINDOW(current_position + look_ahead_size)] = vec_uncompressed[uncompressed_index];
		    uncompressed_index++;
                    }
                else
                    {
                    window[MOD_WINDOW(current_position + look_ahead_size)] = invalid_char;
                    look_ahead_bytes--;
                    }

                DeleteString(MOD_WINDOW(current_position + look_ahead_size));
                current_position = MOD_WINDOW(++current_position);

                if (look_ahead_bytes)
                    {
                    match_length = AddString(current_position, &match_position);
                    if (match_length > look_ahead_bytes)
                        match_length = look_ahead_bytes;
                    }
                }

            // look for rle matches
            rle_length = 0;
            rle_count = 0;
            rle_acc = 0;
            compare_rle(uncompressed_index);
            }



        // write compressed data

        if (look_ahead_bytes <= 0)
            {
            replace_count = 0;
            }

        else if (rle_count)
            {
            replace_count = rle_acc;
            if (rle_count <= (1 << 4))
                {
                write_bits(it_compressed, bit_mask_compressed,
                           token[rle_4].code, token[rle_4].code_bits);
                write_bits(it_compressed, bit_mask_compressed,
                           rle_count - 1, 4);

                if (print_token_info)
                    printf("\nrle_4 length:  %d    count:  %d", rle_length, rle_count);
                }
            else if (rle_count <= (1 << 8))
                {
                write_bits(it_compressed, bit_mask_compressed,
                           token[rle_8].code, token[rle_8].code_bits);
                write_bits(it_compressed, bit_mask_compressed,
                           rle_count - 1, 8);
                if (print_token_info)
                    printf("\nrle_8 length:  %d    count:  %d", rle_length, rle_count);
                }
            else
                {
                write_bits(it_compressed, bit_mask_compressed,
                           token[rle_16].code, token[rle_16].code_bits);
                write_bits(it_compressed, bit_mask_compressed,
                           rle_count - 1, 16);
                if (print_token_info)
                    printf("\nrle_16 length:  %d    count:  %d", rle_length, rle_count);
		    
                }
            if (rle_length == 1)
                {
                write_bits(it_compressed, bit_mask_compressed,
                           rle_lengths[length_1].code, rle_lengths[length_1].code_bits);
                }
            else if (rle_length == 2)
                {
                write_bits(it_compressed, bit_mask_compressed,
                           rle_lengths[length_2].code, rle_lengths[length_2].code_bits);
                }
            else
                {
                write_bits(it_compressed, bit_mask_compressed,
                           rle_lengths[length_3_to_34].code, rle_lengths[length_3_to_34].code_bits);
                write_bits(it_compressed, bit_mask_compressed,
                           rle_length - 3, rle_length_max_bits);
                }
//            statistics.rle[rle_length][rle_count]++;
            }

        else if (match_length >= 2)
            {
            replace_count = match_length;
            write_bits(it_compressed, bit_mask_compressed,
                       token[dictionary].code, token[dictionary].code_bits);
            write_bits(it_compressed, bit_mask_compressed,
                       match_position, LTXZIP_INDEX_BITS);
            if (match_length <= 8)
                {
                write_bits(it_compressed, bit_mask_compressed,
                           match_length - 2, match_lengths[length_2_to_8].code_bits);
                }
            else
                {
                write_bits(it_compressed, bit_mask_compressed,
                           match_lengths[length_9_to_72].code, match_lengths[length_9_to_72].code_bits);
                write_bits(it_compressed, bit_mask_compressed,
                           match_length - 9, length_bits);
                }
//            statistics.dict[match_length]++;
            if (print_token_info)
                printf("\ndictionary length %d:  ", match_length);
            }

        else
            {
            replace_count = 1;
            write_bits(it_compressed, bit_mask_compressed,
                       token[literal].code, token[literal].code_bits);
            write_bits(it_compressed, bit_mask_compressed,
                       window[current_position], ltx_char_bits);
//            statistics.literal++;
            if (print_token_info)
                printf("\nliteral character:  %x", window[current_position]);
            }
        }
}






//---------------------------------------------------------------------
// decompression functions
// read in and decode the bits for the match_length
//---------------------------------------------------------------------
int ltxzip::read_match_length_bits()
{
int match_length =0;


int match_lengths_code = read_bits(match_lengths[length_9_to_72].code_bits);
if (match_lengths_code != match_lengths[length_9_to_72].code)
    {
    match_length = match_lengths_code + 2;
    return match_length;
    }
 else
    {
    match_lengths_code = read_bits(length_bits);
    match_length = match_lengths_code + 9;
    return match_length;
    }
}



//---------------------------------------------------------------------
// read in and decode the bits for the rle_length
//---------------------------------------------------------------------
inline int ltxzip::read_rle_length_bits()
{

int rle_lengths_code = read_one_bit();
if (rle_lengths_code == rle_lengths[length_1].code)
    {
    rle_length = 1;
    return rle_length;
    }
else
    {
    rle_lengths_code <<= 1;
    rle_lengths_code |= read_one_bit();
    if (rle_lengths_code == rle_lengths[length_2].code)
        {
        rle_length = 2;
        return rle_length;
        }
    }
if (rle_lengths_code == rle_lengths[length_3_to_34].code)
    {
    rle_lengths_code = read_bits(rle_length_max_bits);
    rle_length = rle_lengths_code + 3;
    return rle_length;
    }

return 0;
}


//---------------------------------------------------------------------
//---------------------------------------------------------------------
inline void ltxzip::write_decompressed(ltx_char decompressed_char)
{
  vec_uncompressed[decompressed_length++] = decompressed_char;
}


//---------------------------------------------------------------------
// decompress rle tokens
//---------------------------------------------------------------------
void ltxzip::decompress_rle()
{
ltx_char decompressed_char = 0;


// outer loop for number of repeats of phrase
int read_start_position = MOD_WINDOW(write_position - rle_length);
int rle_acc_ovr = FALSE;
rle_acc = 0;

if (rle_length == 1)
  {
    decompressed_char = window[read_start_position];
    for (int i = 0; i < rle_count; i++)
      {
	write_decompressed(decompressed_char);
	if (!rle_acc_ovr)
	  {
	    window[write_position] = decompressed_char;
	    write_position = MOD_WINDOW(++write_position);
	    rle_acc++;
	  }
	if (rle_acc >= look_ahead_size)
	  rle_acc_ovr = TRUE;
      }
  }
else
  {
    for (int i = 0; i < rle_count; i++)
      {
	read_position = read_start_position;
	// inner loop for characters in phrase
	for (int j = 0; j < rle_length; j++)
	  {
	    decompressed_char = window[read_position];
	    read_position = MOD_WINDOW(++read_position);
	    write_decompressed(decompressed_char);
	    if (!rle_acc_ovr)
	      {
		window[write_position] = decompressed_char;
		write_position = MOD_WINDOW(++write_position);
		rle_acc++;
	      }
	  }
	if (rle_acc >= look_ahead_size)
	  rle_acc_ovr = TRUE;
      }

 
  }
}





/*
 * decompression routine for the lzss with rle algorithm.
 * It reads in the token code and decides whether to read in:
 * a literal character, a dictionary index and length, or an rle count and length,
 * and takes the appropriate action.
 */
void ltxzip::decompress()
{
int match_length = 0;
int token_index = 0;
int c = 0;
ltx_char decompressed_char = 0;





it_compressed = &vec_compressed[index_compressed];
bit_index = 7;

decompressed_length = 0;
uncompressed_length = get_uncompressed_length();
if (uncompressed_length == 0) return;

done = FALSE;

rle_count = 0;
rle_length = 0;
read_position = 0;
write_position = 0;

// printf ("begining of decompress ------------\n");

while (!done)
    {

    // get token code
    for (token_index = 0; token_index < token_last; token_index++)
        {
        c = read_one_bit();
        if (c == 0)
            break;
        }

  	switch (token_index)
       	{

	case literal:
	    decompressed_char = read_bits(ltx_char_bits);
            write_decompressed(decompressed_char);
            window[write_position] = decompressed_char;
            write_position = MOD_WINDOW(++write_position);
	    //	    printf ("literal: write_position = %d, decompressed_char = %d\n", write_position, decompressed_char);
	    break;

    	case dictionary:
	  {
            read_position = read_bits(LTXZIP_INDEX_BITS);
            match_length = read_match_length_bits();
	    //	    printf ("dictionalry: read_position = %d, match_length = %d\n", read_position, match_length);
            for (int j = 0; j < match_length; j++)
                {
                decompressed_char = window[read_position];
                read_position = MOD_WINDOW(++read_position);
                write_decompressed(decompressed_char);
                window[write_position] = decompressed_char;
                write_position = MOD_WINDOW(++write_position);
                }

	  }
	break;

    	case rle_4:
            rle_count = read_bits(4) + 1;
            rle_length = read_rle_length_bits();
	    //	    printf ("rle4: rle_count  = %d, rle_length = %d\n", rle_count, rle_length);
            decompress_rle();
	    break;

    	case rle_8:
            rle_count = read_bits(8) + 1;
            rle_length = read_rle_length_bits();
	    //	    printf ("rle8: rle_count  = %d, rle_length = %d\n", rle_count, rle_length);
            decompress_rle();
	    break;

    	case rle_16:
            rle_count = read_bits(16) + 1;
            rle_length = read_rle_length_bits();
	    //	    printf ("rle16: rle_count  = %d, rle_length = %d\n", rle_count, rle_length);
            decompress_rle();
	    break;

    	default:
    		break;
        }


	if (decompressed_length == uncompressed_length)
	  {
	    done = TRUE;
	    return;
	  }

    }

//printf ("end of decompress ------------\n");
}







