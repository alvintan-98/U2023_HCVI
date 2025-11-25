#ifndef UNISON_CODEC_INTERN
#define UNISON_CODEC_INTERN

// long - 32 bit signed
// unsigned int - 32 bit unsigned
typedef unsigned short ushort;

/* turn a numeric literal into a hex constant
(avoids problems with leading zeroes)
8-bit constants max value 0x11111111, always fits in unsigned int
*/
#define HEX__(n) 0x##n##LU

/* 8-bit conversion function */
#define B8__(x) ((x&0x0000000FLU)?1:0) \
+((x&0x000000F0LU)?2:0) \
+((x&0x00000F00LU)?4:0) \
+((x&0x0000F000LU)?8:0) \
+((x&0x000F0000LU)?16:0) \
+((x&0x00F00000LU)?32:0) \
+((x&0x0F000000LU)?64:0) \
+((x&0xF0000000LU)?128:0)

/* *** user macros *** */

/* for upto 8-bit binary constants */
#define B8(d) ((unsigned char)B8__(HEX__(d)))

/* for upto 16-bit binary constants, MSB first */
#define B16(dmsb,dlsb) (((unsigned short)B8(dmsb)<<8) + B8(dlsb))

/* for upto 32-bit binary constants, MSB first */
#define B32(dmsb,db2,db3,dlsb) (((unsigned int)B8(dmsb)<<24) \
+ ((unsigned int)B8(db2)<<16) \
+ ((unsigned int)B8(db3)<<8) \
+ B8(dlsb))

/* Sample usage:
B8(01010101) = 85
B16(10101010,01010101) = 43605
B32(10000000,11111111,10101010,01010101) = 2164238933
*/


#define K28_0  28
#define K28_1  60
#define K28_2  92
#define K28_3  124
#define K28_4  156
#define K28_5  188
#define K28_6  220
#define K28_7  252
#define K23_7  247
#define K27_7  251
#define K29_7  253
#define K30_7  254

namespace LTXC
{
    //-----------------------------------------------------------------------------
    //!
    //! This is the internal interface definitions for a encode/decode 8b10b processing library.
    //!
    //-----------------------------------------------------------------------------
    enum FORMAT10b
    {
        ONE_SYMBOL,          ///< write/read to/from 10bit array as 1 symbol per array element 
        TWO_SYMBOL          ///< write/read to/from 10bit array  as 2 symbols per array element
    };
    
    enum ERR_TYPE_8B10B
    {
        NO_ERROR_8B10B = 0,
        DISPARITY_10B_ERR = 1,
        UNKNOWN_10B = 2,
        UNKNOWN_8B_CTRL = 4,
        CTRL_SYMB_INDEX_ERR = 8
    };
    
    enum RUNNING_DISPARITY
    {
        POS_DISPARITY = -1,   ///<  for the first symbol of the array used RD(running disparity) = -1 (pos diparity +2)
        NEG_DISPARITY = +1,   ///< for the first symbol of the array used RD = +1 (neg diparity -2)
        FORCE_POS_DISPARITY = 0   ///< for all symbols of the array used RD = -1
    };

    namespace Codec
    {
        //ushort Encode_8b10b (ushort code_8b, long int& running_disparity);
        //ushort Decode_10b8b (ushort code_10b, long int& running_disparity);
        int Encode8b10b (const unsigned int *eightb, int in_size,
                          const unsigned int *ctrlsymb, int ctrlsymb_size,
                          unsigned int *tenb,
                          int arrFormat,
                          int running_disparity,
                          int& err_index,
                          int& err_symb);
        int Decode10b8b (const unsigned int *tenb, int in_size,
                         unsigned int *ctrlsymb, int& ctrlsymb_size,
                         unsigned int *eightb, int& out_size,
                         int arrFormat,
                         int& err_index,
                         int& err_symb);
    }
}

#endif

