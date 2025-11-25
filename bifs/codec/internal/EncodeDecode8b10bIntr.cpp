// 
// HSIO 8b10b encode/decode utilities
//
#include "EncodeDecode8b10bIntr.h"
#include <pthread.h>

pthread_mutex_t table8b10b_done = PTHREAD_MUTEX_INITIALIZER;

static      bool     table_8b10b_loaded = false; 
static      ushort   encode_5b6b_subblock[2][32];   // table to do 5b sub-block encoding; 1st dim is for RD=-1, 2nd for RD=+1
static      ushort   encode_3b4b_subblock[2][8];     // table to do 3b sub-block encoding; 1st dim is for RD=-1, 2nd for RD=+1. Code D.x.7 has exception that will be handled during run-time.
static      ushort   encode_control_symbol[2][256]; // table to do the control symbol encoding. 
static      ushort   decode_8b10b_table[1024];      // table to decode 10b code and return it's 8b equivalent code.
static      ushort   control_code_list[12] = {K28_0,K28_1,K28_2,K28_3,K28_4,K28_5,K28_6,K28_7,K23_7,K27_7,K29_7,K30_7};
static      int      disparity_table[1024];      // table that contains disparity for 10bit codes.


static ushort Encode_8b10b ( ushort code_8b,  int& running_disparity, bool data_symbol, int& err_type);
static int Compute_disparity(ushort ino);

// Reverse bits
// v - input bits to be reversed, 
// nbit - number of bit (0..15) to reverse starting from LSB = 0
static ushort reverse_bits(ushort v, ushort nbit)
{
    ushort mask = ~( ~(ushort)0 << (nbit+1)) ;
    v &= mask;
    ushort r = v & 1; // r will be reversed bits of v; first get LSB of v
    for (v >>= 1; v; v >>= 1)
    {   
        r <<= 1;
        r |= v & 1;
        nbit--;
    }
    return  (r <<= nbit); // shift when v's highest bits are zero
}


static void Load_8b10b_table()
{
  pthread_mutex_lock (&table8b10b_done);
  if (!table_8b10b_loaded)
  {
    //*****************************************************
    // load 5b sub-block encoding table 
    //*****************************************************
    // The bits are low to high: a, b, c, d, e, i, f, g, h, and j; i.e., the 5b/6b code followed by the 3b/4b code
    // e.g    abcdef
    // D00 B8(100111)
    // NEGATIVE RUNNING DISPARITY
    encode_5b6b_subblock[0][ 0] = reverse_bits ( B8(100111), 5);
    encode_5b6b_subblock[0][ 1] = reverse_bits ( B8(011101), 5);
    encode_5b6b_subblock[0][ 2] = reverse_bits ( B8(101101), 5);
    encode_5b6b_subblock[0][ 3] = reverse_bits ( B8(110001), 5);
    encode_5b6b_subblock[0][ 4] = reverse_bits ( B8(110101), 5);
    encode_5b6b_subblock[0][ 5] = reverse_bits ( B8(101001), 5);
    encode_5b6b_subblock[0][ 6] = reverse_bits ( B8(011001), 5);
    encode_5b6b_subblock[0][ 7] = reverse_bits ( B8(111000), 5);
    encode_5b6b_subblock[0][ 8] = reverse_bits ( B8(111001), 5);
    encode_5b6b_subblock[0][ 9] = reverse_bits ( B8(100101), 5);
    encode_5b6b_subblock[0][10] = reverse_bits ( B8(010101), 5);
    encode_5b6b_subblock[0][11] = reverse_bits ( B8(110100), 5);
    encode_5b6b_subblock[0][12] = reverse_bits ( B8(001101), 5);
    encode_5b6b_subblock[0][13] = reverse_bits ( B8(101100), 5);
    encode_5b6b_subblock[0][14] = reverse_bits ( B8(011100), 5);
    encode_5b6b_subblock[0][15] = reverse_bits ( B8(010111), 5);
    encode_5b6b_subblock[0][16] = reverse_bits ( B8(011011), 5);
    encode_5b6b_subblock[0][17] = reverse_bits ( B8(100011), 5);
    encode_5b6b_subblock[0][18] = reverse_bits ( B8(010011), 5);
    encode_5b6b_subblock[0][19] = reverse_bits ( B8(110010), 5);
    encode_5b6b_subblock[0][20] = reverse_bits ( B8(001011), 5);
    encode_5b6b_subblock[0][21] = reverse_bits ( B8(101010), 5);
    encode_5b6b_subblock[0][22] = reverse_bits ( B8(011010), 5);
    encode_5b6b_subblock[0][23] = reverse_bits ( B8(111010), 5);
    encode_5b6b_subblock[0][24] = reverse_bits ( B8(110011), 5);
    encode_5b6b_subblock[0][25] = reverse_bits ( B8(100110), 5);
    encode_5b6b_subblock[0][26] = reverse_bits ( B8(010110), 5);
    encode_5b6b_subblock[0][27] = reverse_bits ( B8(110110), 5);
    encode_5b6b_subblock[0][28] = reverse_bits ( B8(001110), 5);
    encode_5b6b_subblock[0][29] = reverse_bits ( B8(101110), 5);
    encode_5b6b_subblock[0][30] = reverse_bits ( B8(011110), 5);
    encode_5b6b_subblock[0][31] = reverse_bits ( B8(101011), 5);

    // POSITIVE RUNNING DISPARITY
    encode_5b6b_subblock[1][ 0] = reverse_bits ( B8(011000), 5);
    encode_5b6b_subblock[1][ 1] = reverse_bits ( B8(100010), 5);
    encode_5b6b_subblock[1][ 2] = reverse_bits ( B8(010010), 5);
    encode_5b6b_subblock[1][ 3] = reverse_bits ( B8(110001), 5);
    encode_5b6b_subblock[1][ 4] = reverse_bits ( B8(001010), 5);
    encode_5b6b_subblock[1][ 5] = reverse_bits ( B8(101001), 5);
    encode_5b6b_subblock[1][ 6] = reverse_bits ( B8(011001), 5);
    encode_5b6b_subblock[1][ 7] = reverse_bits ( B8(000111), 5);
    encode_5b6b_subblock[1][ 8] = reverse_bits ( B8(000110), 5);
    encode_5b6b_subblock[1][ 9] = reverse_bits ( B8(100101), 5);
    encode_5b6b_subblock[1][10] = reverse_bits ( B8(010101), 5);
    encode_5b6b_subblock[1][11] = reverse_bits ( B8(110100), 5);
    encode_5b6b_subblock[1][12] = reverse_bits ( B8(001101), 5);
    encode_5b6b_subblock[1][13] = reverse_bits ( B8(101100), 5);
    encode_5b6b_subblock[1][14] = reverse_bits ( B8(011100), 5);
    encode_5b6b_subblock[1][15] = reverse_bits ( B8(101000), 5);
    encode_5b6b_subblock[1][16] = reverse_bits ( B8(100100), 5);
    encode_5b6b_subblock[1][17] = reverse_bits ( B8(100011), 5);
    encode_5b6b_subblock[1][18] = reverse_bits ( B8(010011), 5);
    encode_5b6b_subblock[1][19] = reverse_bits ( B8(110010), 5);
    encode_5b6b_subblock[1][20] = reverse_bits ( B8(001011), 5);
    encode_5b6b_subblock[1][21] = reverse_bits ( B8(101010), 5);
    encode_5b6b_subblock[1][22] = reverse_bits ( B8(011010), 5);
    encode_5b6b_subblock[1][23] = reverse_bits ( B8(000101), 5);
    encode_5b6b_subblock[1][24] = reverse_bits ( B8(001100), 5);
    encode_5b6b_subblock[1][25] = reverse_bits ( B8(100110), 5);
    encode_5b6b_subblock[1][26] = reverse_bits ( B8(010110), 5);
    encode_5b6b_subblock[1][27] = reverse_bits ( B8(001001), 5);
    encode_5b6b_subblock[1][28] = reverse_bits ( B8(001110), 5);
    encode_5b6b_subblock[1][29] = reverse_bits ( B8(010001), 5);
    encode_5b6b_subblock[1][30] = reverse_bits ( B8(100001), 5);
    encode_5b6b_subblock[1][31] = reverse_bits ( B8(010100), 5);

    //*****************************************************
    // load 3b sub-block encoding table 
    //*****************************************************
    // NEGATIVE RUNNING DISPARITY
    encode_3b4b_subblock[0][0] = reverse_bits ( B8(1011), 3);
    encode_3b4b_subblock[0][1] = reverse_bits ( B8(1001), 3);
    encode_3b4b_subblock[0][2] = reverse_bits ( B8(0101), 3);
    encode_3b4b_subblock[0][3] = reverse_bits ( B8(1100), 3);
    encode_3b4b_subblock[0][4] = reverse_bits ( B8(1101), 3);
    encode_3b4b_subblock[0][5] = reverse_bits ( B8(1010), 3);
    encode_3b4b_subblock[0][6] = reverse_bits ( B8(0110), 3);
    encode_3b4b_subblock[0][7] = reverse_bits ( B8(1110), 3);

    // POSITIVE RUNNING DISPARITY
    encode_3b4b_subblock[1][0] = reverse_bits ( B8(0100), 3);
    encode_3b4b_subblock[1][1] = reverse_bits ( B8(1001), 3);
    encode_3b4b_subblock[1][2] = reverse_bits ( B8(0101), 3);
    encode_3b4b_subblock[1][3] = reverse_bits ( B8(0011), 3);
    encode_3b4b_subblock[1][4] = reverse_bits ( B8(0010), 3);
    encode_3b4b_subblock[1][5] = reverse_bits ( B8(1010), 3);
    encode_3b4b_subblock[1][6] = reverse_bits ( B8(0110), 3);
    encode_3b4b_subblock[1][7] = reverse_bits ( B8(0001), 3);

    //*****************************************************
    // load control symbol encoding table with 1
    // ERROR SYMBOL (1) , SHOULDN'T BE CALLED
    //*****************************************************
    for (int i = 0; i < 2 ; i++)
        for (int j = 0; j < 256; j++)
            encode_control_symbol[i][j] = 1; 

    encode_control_symbol[0][K28_0] = reverse_bits ( B16(00,11110100), 9);
    encode_control_symbol[1][K28_0] = reverse_bits ( B16(11,00001011), 9);
    encode_control_symbol[0][K28_1] = reverse_bits ( B16(00,11111001), 9);
    encode_control_symbol[1][K28_1] = reverse_bits ( B16(11,00000110), 9);
    encode_control_symbol[0][K28_2] = reverse_bits ( B16(00,11110101), 9);
    encode_control_symbol[1][K28_2] = reverse_bits ( B16(11,00001010), 9);
    encode_control_symbol[0][K28_3] = reverse_bits ( B16(00,11110011), 9);
    encode_control_symbol[1][K28_3] = reverse_bits ( B16(11,00001100), 9);
    encode_control_symbol[0][K28_4] = reverse_bits ( B16(00,11110010), 9);
    encode_control_symbol[1][K28_4] = reverse_bits ( B16(11,00001101), 9);
    encode_control_symbol[0][K28_5] = reverse_bits ( B16(00,11111010), 9);
    encode_control_symbol[1][K28_5] = reverse_bits ( B16(11,00000101), 9);
    encode_control_symbol[0][K28_6] = reverse_bits ( B16(00,11110110), 9);
    encode_control_symbol[1][K28_6] = reverse_bits ( B16(11,00001001), 9);
    encode_control_symbol[0][K28_7] = reverse_bits ( B16(00,11111000), 9);
    encode_control_symbol[1][K28_7] = reverse_bits ( B16(11,00000111), 9);
    encode_control_symbol[0][K23_7] = reverse_bits ( B16(11,10101000), 9);
    encode_control_symbol[1][K23_7] = reverse_bits ( B16(00,01010111), 9);
    encode_control_symbol[0][K27_7] = reverse_bits ( B16(11,01101000), 9);
    encode_control_symbol[1][K27_7] = reverse_bits ( B16(00,10010111), 9);
    encode_control_symbol[0][K29_7] = reverse_bits ( B16(10,11101000), 9);
    encode_control_symbol[1][K29_7] = reverse_bits ( B16(01,00010111), 9);
    encode_control_symbol[0][K30_7] = reverse_bits ( B16(01,11101000), 9);
    encode_control_symbol[1][K30_7] = reverse_bits ( B16(10,00010111), 9);


    int rd;                 
    // load decoding table with 0xFFFF
    int err_type;
    for (int i = 0; i < 1024 ; i++)
        decode_8b10b_table[i] = 0xFFFF;
	
    // initiating  disparity table for fast searching disparitiy for 10bit
    for (int i = 0; i < 1024 ; i++)
        disparity_table[i] = (Compute_disparity (i)-5) * 2;
	
    // initiating decoding table for data symbols
    for (ushort i = 0; i < 256 ; i++)
    {
        rd = -1;
        decode_8b10b_table[Encode_8b10b (i,rd,true,err_type)] = i;
        rd = +1;
        decode_8b10b_table[Encode_8b10b (i,rd,true,err_type)] = i;
    }

    // initiating decoding table for ctrl symbols
    for (int i = 0; i < 12; i++)
    {
        rd = -1;
        decode_8b10b_table[Encode_8b10b (control_code_list[i],rd,false,err_type)] = control_code_list[i] | 0x100; // 0x100 is a ctrl symb flag 
        rd = +1;
        decode_8b10b_table[Encode_8b10b (control_code_list[i],rd,false,err_type)] = control_code_list[i] | 0x100;
    }
    table_8b10b_loaded = true;
  }
  pthread_mutex_unlock (&table8b10b_done);

}


//count the number of ones in the binary number ino
static int Compute_disparity(ushort ino)
{
    int noofones = 0;
    while(ino != 0) /* until all bits tested */
    {
        if(ino & 0x0001) /* if bit is 1, increment noofones */
        {
            noofones++;
        }
        ino >>= 1; /* go to next bit */
    }
    return (noofones); 
}


static ushort Encode_8b10b ( ushort code_8b, int& running_disparity, bool data_symbol, int& err_type) 
{
    ushort             code_10b;              
    ushort             x, iedcba;             
    ushort             y, jhgf;               
    int                subblock_rd;
    // Extract sub-block from input code
    x   = code_8b & B8(00011111);
    y   = (code_8b & B8(11100000)) >> 5;

    //*****************************************************
    if (data_symbol) // DATA SYMBOL
    //*****************************************************
    {
        // process 5b6b sub-block:
        //========================
        if (running_disparity == +1)
            iedcba = encode_5b6b_subblock[1][x];
        else
            iedcba = encode_5b6b_subblock[0][x];
        

        // calculate running disparity for next sub-block
        subblock_rd = (Compute_disparity ( iedcba ) - 3)*2;
        running_disparity = running_disparity + subblock_rd;

        // process 5b6b sub-block:
        //========================
        if (running_disparity == +1)
            jhgf = encode_3b4b_subblock[1][y];
        else
            jhgf = encode_3b4b_subblock[0][y];

        // Exception on D.x.7 encoding:
        // ============================
        // For D.x.7, the Primary (D.x.P7) or Alternate (D.x.A7) encoding must be selected
        // in order to avoid a run of five consecutive 0s or 1s when combined with the preceding 5b/6b code.
        // Sequences of five identical bits are used in comma codes for synchronization issues.
        // D.x.A7 is only used for x=17, x=18, and x=20 when RD=-1 and for x=11, x=13, and x=14 when RD=+1.
        // With x=23, x=27, x=29, and x=30, the same code forms the control codes K.x.7.
        // Any other x.A7 code can't be used as it would result in chances for misaligned comma sequences.
        if ( y==7 &&
          ( ( running_disparity==-1 && (x==17 || x==18 || x==20) ) || 
          ( running_disparity==+1 && (x==11 || x==13 || x==14) ) ) ) 
            jhgf = reverse_bits ( jhgf, 3);

        // calculate new running disparity
        subblock_rd = (Compute_disparity ( jhgf ) - 2)*2;
        running_disparity = running_disparity + subblock_rd;
        code_10b = jhgf << 6 | iedcba;
    }
    else
    {
        // process 8b control code:
        //=========================
        if (running_disparity == +1)
            code_10b = encode_control_symbol[1][code_8b];
        else
            code_10b = encode_control_symbol[0][code_8b];

        if (code_10b == 1)
        {
            err_type = LTXC::UNKNOWN_8B_CTRL;
            return code_10b;
        }
        subblock_rd = (Compute_disparity ( code_10b ) - 5)*2;
        running_disparity = running_disparity + subblock_rd;
    }
    return code_10b;
}

/** 
   Encode 8b symbols to 10bit symbols
   
  Input parameters:
   eightb -  array of input 8b data symbols
   in_size - size of input data symbols array
   ctrlsymb - array of input 8bit control symbols
   ctrlsymb_size - size of input control symbols array
   arrFormat - one or two symbols per element in the array 'tenb' 
   running_disparity - starting disparity value for first or all symbols
   
   Output parameters:
    tenb - encoded array of 10bit symbols
    err_index - stored the index of 'ctrlsymb' array, where error was found 
    err_symb - stored value at the error index from 'ctrlsymb' array

  Returns:
    0 (no error) or type of found error in the 'ctrlsymb' array
*/ 
int LTXC::Codec::Encode8b10b(const unsigned int *eightb, int in_size,
                             const unsigned int *ctrlsymb, int ctrlsymb_size,
                             unsigned int *tenb,
                             int arrFormat,
                             int running_disparity,
                             int& err_index,
                             int& err_symb)

{
    int j = 0;
	unsigned k = 0; // indexes for eightb, ctrlsymb  arrays
    int err_type = NO_ERROR_8B10B;
    ushort encodesymb;
    Load_8b10b_table();
    int rd = running_disparity;
    ushort *usp_tenb = (ushort *)tenb;
    int out_size = in_size + ctrlsymb_size;
    // convert 8 bit to 10 bit in-place
    for (int i = 0; i < out_size; i++)
    {
        if (rd == FORCE_POS_DISPARITY) {
            running_disparity = POS_DISPARITY; //-1
        }
        encodesymb = 0;
        if (j < ctrlsymb_size && *ctrlsymb == k)  // ctrlsymb[j][0]  position of ctrls symb in the eightb array
        { 
                ctrlsymb++;
                encodesymb = Encode_8b10b(*ctrlsymb,running_disparity,false,err_type); //encode ctrlsymb[j][1]
                if (err_type)
                {
                    err_index = j;
                    err_symb = *ctrlsymb;
                    return err_type;
                }
                ctrlsymb++;
                j++;
        }
        else  //processing data symbol
        {
            if ( k < (unsigned)in_size)
            {
                encodesymb = Encode_8b10b(*eightb,running_disparity,true,err_type);
                if (err_type)
                {
                    err_index = k;
                    err_symb = *eightb;
                    return err_type;
                }
                eightb++;
                k++;
            }
        }
        if (arrFormat == TWO_SYMBOL)
            *usp_tenb++ = encodesymb;
        else
            *tenb++ = encodesymb;
    }
    if (j < ctrlsymb_size)
    {
       err_index = j;
       err_symb = *ctrlsymb;
       err_type = CTRL_SYMB_INDEX_ERR;
    }
    return err_type;
}


/** 
   Decode 10b symbols to 8bit symbols
   
  Input parameters:
   tenb - array of input 10b symbols
   tenb_size - size of input array
   arrFormat - one or two symbols per element in the array 'tenb' 
   
   Output parameters:
    ctrlsymb - decoded array of 8bit control symbols
    ctrlsymb_size - stored the number of decoded control symbols
    eightb - decoded array of 8bit symbols
    eightb_size - stored  the number of decoded data symbols
    err_index - stored index of 'tenb' array, where error was found 
    err_symb - stored value at the error index from 'tenb' array

  Returns:
    0 (no error)  or  type of found error in the 'tenb' array
*/ 
int LTXC::Codec::Decode10b8b (const unsigned int *tenb, int tenb_size,
                              unsigned int *ctrlsymb, int& ctrlsymb_size,
                              unsigned int *eightb, int& eightb_size,
                              int arrFormat,
                              int& err_index,
                              int& err_symb)
{
    int i; // indexes for tenb arrays
    unsigned int *eightb_start, *ctrlsymb_start;
    ushort data_10b,decodesymb;
    int running_disparity = 0; // 0 is unknown
    int err_type = NO_ERROR_8B10B;

    ushort             iedcba;
    ushort             jhgf;
    int                disparity;

    eightb_start = eightb;
    ctrlsymb_start = ctrlsymb;
    
    ushort *usp_tenb =  (ushort *)tenb;
    err_index = -1; // -1 means no errors
    
    if (!table_8b10b_loaded)
	Load_8b10b_table();
    
    // convert 10 bit to 8 bit
    for (i = 0; i < tenb_size; i++)
    {
        data_10b = (arrFormat == TWO_SYMBOL) ? *usp_tenb++ : *tenb++;
        if (err_type == 0) // check disparity until first occured error
	{
	     disparity = disparity_table[data_10b];
             if ( running_disparity != 0 && disparity != 0 &&
        	 ( ( running_disparity == -1 && disparity != +2) || (running_disparity == +1 && disparity != -2) ) )
             {
        	 err_type |= LTXC::DISPARITY_10B_ERR; //disparity of symbol should be 0 or +/- 2
        	 running_disparity = 0; // set running disparity to 0 - unknown state
             }

             if (running_disparity == 0) // if running disparity is unknown
             {
        	 // Extract sub-block from input code
        	 iedcba   = data_10b & 0x3F;         // 0000111111
        	 jhgf    =  (data_10b & 0x3C0) >> 6; // 1111000000
        	 disparity = (Compute_disparity ( iedcba ) - 3) * 2;
        	 if ( disparity == +2)
        	 {
                     running_disparity = +1 + (Compute_disparity ( jhgf ) - 2) * 2;
        	 }
        	 else if (disparity == -2)
        	 {
                     running_disparity = -1 + (Compute_disparity ( jhgf ) - 2) * 2;
        	 }
        	 else
        	 {    // calculate nex subblock 
                     disparity = (Compute_disparity ( jhgf ) - 2) * 2;
                     if ( disparity == +2)
                	 running_disparity = +1;
                     else if ( disparity == -2)
                	 running_disparity = -1;
                     else
                	err_type |= LTXC::DISPARITY_10B_ERR; //disparity of symbol should be 0 or +/- 2
        	 }
             }
             else
             {
        	running_disparity += disparity;
             }
        }
        decodesymb = decode_8b10b_table[data_10b];
        if (decodesymb == 0xFFFF)
            err_type |= LTXC::UNKNOWN_10B; // Unknown 10 bits code;
	    
        if (err_type != NO_ERROR_8B10B && err_index == -1) // return only info for first error
        {
            err_index = i;
            err_symb = data_10b;
        }
	
        if ( (decodesymb != 0xFFFF) && (decodesymb & 0x100))  // if ctrl symb
        {
            *ctrlsymb++ = eightb - eightb_start;
            *ctrlsymb++ = (decodesymb & 0xFF);  // remove ctrl symb flag
        }
        else
        {
            *eightb++ = decodesymb;
        }
    }
    // (>> 1) is used because 'ctrlsymb'array has dimensions [n][2]
    ctrlsymb_size = (ctrlsymb - ctrlsymb_start) >> 1; // return number of ctrl symbols - [n]
    eightb_size = eightb - eightb_start;              // return number of data symbols
    return err_type;
}
