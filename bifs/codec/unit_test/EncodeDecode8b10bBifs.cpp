#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>
#include "../internal/EncodeDecode8b10bIntr.h"

// for obviousness, all test arrays below are initiated in order "abcdei fghj" ('a' is LSB, 'j' is MSB)

unsigned int  D0_31dot0_POS_DISP[32] = {
      B8(100111)<<4 | B8(0100),
      B8(011101)<<4 | B8(0100),
      B8(101101)<<4 | B8(0100),
      B8(110001)<<4 | B8(1011),
      B8(001010)<<4 | B8(1011),
      B8(101001)<<4 | B8(0100),
      B8(011001)<<4 | B8(1011),
      B8(000111)<<4 | B8(0100),
      B8(111001)<<4 | B8(0100),
      B8(100101)<<4 | B8(1011),
      B8(010101)<<4 | B8(0100),
      B8(110100)<<4 | B8(1011),
      B8(001101)<<4 | B8(0100),
      B8(101100)<<4 | B8(1011),
      B8(011100)<<4 | B8(0100),
      B8(010111)<<4 | B8(0100),
      B8(011011)<<4 | B8(0100),
      B8(100011)<<4 | B8(1011),
      B8(010011)<<4 | B8(0100),
      B8(110010)<<4 | B8(1011),
      B8(001011)<<4 | B8(0100),
      B8(101010)<<4 | B8(1011),
      B8(011010)<<4 | B8(0100),
      B8(111010)<<4 | B8(0100),
      B8(110011)<<4 | B8(0100),
      B8(100110)<<4 | B8(1011),
      B8(010110)<<4 | B8(0100),
      B8(110110)<<4 | B8(0100),
      B8(001110)<<4 | B8(1011),
      B8(010001)<<4 | B8(1011),
      B8(100001)<<4 | B8(1011),
      B8(010100)<<4 | B8(1011) };

//  data symbols D0-31.0  RD +1     
unsigned int  D0_31dot0_NEG_DISP[32] = {
      B8(011000)<<4 | B8(1011),
      B8(100010)<<4 | B8(1011),
      B8(010010)<<4 | B8(1011),
      B8(110001)<<4 | B8(0100),
      B8(110101)<<4 | B8(0100),
      B8(101001)<<4 | B8(1011),
      B8(011001)<<4 | B8(0100),
      B8(111000)<<4 | B8(1011),
      B8(000110)<<4 | B8(1011),
      B8(100101)<<4 | B8(0100),
      B8(010101)<<4 | B8(1011),
      B8(110100)<<4 | B8(0100),
      B8(001101)<<4 | B8(1011),
      B8(101100)<<4 | B8(0100),
      B8(011100)<<4 | B8(1011),
      B8(101000)<<4 | B8(1011),
      B8(100100)<<4 | B8(1011),
      B8(100011)<<4 | B8(0100),
      B8(010011)<<4 | B8(1011),
      B8(110010)<<4 | B8(0100),
      B8(001011)<<4 | B8(1011),
      B8(101010)<<4 | B8(0100),
      B8(011010)<<4 | B8(1011),
      B8(000101)<<4 | B8(1011),
      B8(001100)<<4 | B8(1011),
      B8(100110)<<4 | B8(0100),
      B8(010110)<<4 | B8(1011),
      B8(001001)<<4 | B8(1011),
      B8(001110)<<4 | B8(0100),
      B8(101110)<<4 | B8(0100),
      B8(011110)<<4 | B8(0100),
      B8(101011)<<4 | B8(0100) };
    
    // data symbols  D0.0-7 rd -1
unsigned int  D0dot0_7_POS_DISP[8] = {
    B8(100111)<<4 | B8(0100),
    B8(100111)<<4 | B8(1001),
    B8(011000)<<4 | B8(0101),
    B8(100111)<<4 | B8(0011),
    B8(011000)<<4 | B8(1101),
    B8(011000)<<4 | B8(1010),
    B8(100111)<<4 | B8(0110),
    B8(011000)<<4 | B8(1110) };

    // data symbols  D0.0-7 rd +1
unsigned int  D0dot0_7_NEG_DISP[8] = {
    B8(011000)<<4 | B8(1011),
    B8(011000)<<4 | B8(1001),
    B8(100111)<<4 | B8(0101),
    B8(011000)<<4 | B8(1100),
    B8(100111)<<4 | B8(0010),
    B8(100111)<<4 | B8(1010),
    B8(011000)<<4 | B8(0110),
    B8(100111)<<4 | B8(0001) };
    
//    rd-1  data symbols 17,18,18,20,20
unsigned int  D0dotA7_POS_DISP[5] = {
    B8(100011)<<4 | B8(0111),
    B8(010011)<<4 | B8(0001),
    B8(010011)<<4 | B8(0111),
    B8(001011)<<4 | B8(0001),
    B8(001011)<<4 | B8(0111) };

//    rd+1 data symbols 11,13,13,14,14
unsigned int  D0dotA7_NEG_DISP[5] = {
    B8(110100)<<4 | B8(1000),
    B8(101100)<<4 | B8(1110),
    B8(101100)<<4 | B8(1000),
    B8(011100)<<4 | B8(1110),
    B8(011100)<<4 | B8(1000) };
    
//    Ctrl symbols rd-1
unsigned int  K28x_Kx7_POS_DISP[12] = {
    B8(001111)<<4 | B8(0100),
    B8(001111)<<4 | B8(1001),
    B8(110000)<<4 | B8(1010),
    B8(001111)<<4 | B8(0011),
    B8(110000)<<4 | B8(1101),
    B8(110000)<<4 | B8(0101),
    B8(001111)<<4 | B8(0110),
    B8(110000)<<4 | B8(0111),
    B8(000101)<<4 | B8(0111),
    B8(001001)<<4 | B8(0111),
    B8(010001)<<4 | B8(0111),
    B8(100001)<<4 | B8(0111) };
    
//    Ctrl symbols rd+1
unsigned int  K28x_Kx7_NEG_DISP[12] = {
    B8(110000)<<4 | B8(1011),
    B8(110000)<<4 | B8(0110),
    B8(001111)<<4 | B8(0101),
    B8(110000)<<4 | B8(1100),
    B8(001111)<<4 | B8(0010),
    B8(001111)<<4 | B8(1010),
    B8(110000)<<4 | B8(1001),
    B8(001111)<<4 | B8(1000),
    B8(111010)<<4 | B8(1000),
    B8(110110)<<4 | B8(1000),
    B8(101110)<<4 | B8(1000),
    B8(011110)<<4 | B8(1000) };

unsigned int  D0_31dot0_FORCE_POS_DISP[32] = {
      B8(100111)<<4 | B8(0100),
      B8(011101)<<4 | B8(0100),
      B8(101101)<<4 | B8(0100),
      B8(110001)<<4 | B8(1011),
      B8(110101)<<4 | B8(0100),
      B8(101001)<<4 | B8(1011),
      B8(011001)<<4 | B8(1011),
      B8(111000)<<4 | B8(1011),
      B8(111001)<<4 | B8(0100),
      B8(100101)<<4 | B8(1011),
      B8(010101)<<4 | B8(1011),
      B8(110100)<<4 | B8(1011),
      B8(001101)<<4 | B8(1011),
      B8(101100)<<4 | B8(1011),
      B8(011100)<<4 | B8(1011),
      B8(010111)<<4 | B8(0100),
      B8(011011)<<4 | B8(0100),
      B8(100011)<<4 | B8(1011),
      B8(010011)<<4 | B8(1011),
      B8(110010)<<4 | B8(1011),
      B8(001011)<<4 | B8(1011),
      B8(101010)<<4 | B8(1011),
      B8(011010)<<4 | B8(1011),
      B8(111010)<<4 | B8(0100),
      B8(110011)<<4 | B8(0100),
      B8(100110)<<4 | B8(1011),
      B8(010110)<<4 | B8(1011),
      B8(110110)<<4 | B8(0100),
      B8(001110)<<4 | B8(1011),
      B8(101110)<<4 | B8(0100),
      B8(011110)<<4 | B8(0100),
      B8(101011)<<4 | B8(0100) };

// decoded data and control symbols check arrray 
unsigned int  D0_31dot0_WITH_CTRL_SYMB_POS_DISP[39] = {
      B8(001111)<<4 | B8(0100),  // K28.0 before ind 0,rd -1,-1
      B8(100111)<<4 | B8(0100),  // D0.0 ind 0,rd -1,+1,-1
      B8(011101)<<4 | B8(0100),
      B8(101101)<<4 | B8(0100),  
      B8(110001)<<4 | B8(1011), // -1,-1,+1
      B8(001010)<<4 | B8(1011), // +1,-1,+1
      B8(110000)<<4 | B8(0110), // K28.1 before ind 5,rd +1,-1 
      B8(001111)<<4 | B8(0101), // K28.2 before ind 5,rd -1,+1
      B8(101001)<<4 | B8(0100), // D5.0 ind 5, rd +1,+1,-1
      B8(011001)<<4 | B8(1011),
      B8(000111)<<4 | B8(0100),
      B8(111001)<<4 | B8(0100),
      B8(100101)<<4 | B8(1011),
      B8(010101)<<4 | B8(0100),
      B8(110100)<<4 | B8(1011),
      B8(001101)<<4 | B8(0100),
      B8(101100)<<4 | B8(1011),
      B8(011100)<<4 | B8(0100),
      B8(010111)<<4 | B8(0100), //-1, +1, -1
      B8(001111)<<4 | B8(0011), // K28.3 before ind 16,rd -1,+1
      B8(110000)<<4 | B8(1101), // K28.4 before ind 16,rd +1,+1
      B8(100100)<<4 | B8(1011), // D16.0 pos 16
      B8(100011)<<4 | B8(0100),
      B8(010011)<<4 | B8(1011),
      B8(110010)<<4 | B8(0100),
      B8(001011)<<4 | B8(1011),
      B8(101010)<<4 | B8(0100),
      B8(011010)<<4 | B8(1011),
      B8(000101)<<4 | B8(1011),
      B8(001100)<<4 | B8(1011), // rd +1,-1,+1
      B8(100110)<<4 | B8(0100), // rd +1,+1,-1
      B8(010110)<<4 | B8(1011), // rd -1,-1,+1
      B8(001001)<<4 | B8(1011), // rd +1,-1,+1
      B8(001110)<<4 | B8(0100), // rd +1,+1,-1
      B8(101110)<<4 | B8(0100), // rd -1,+1,-1
      B8(011110)<<4 | B8(0100), // rd -1,+1,-1
      B8(101011)<<4 | B8(0100), // D31.0 ind 31, rd -1,+1,-1
      B8(001111)<<4 | B8(1010), // K28.5 ind 32, rd -1,+1,
      B8(110000)<<4 | B8(1001)  // K28.6 ind 32, rd +1,+1
 };


// list of control symbols - K28.x, Kx.7
static unsigned int control_code_list[12] = {28,60,92,124,156,188,220,252,247,251,253,254};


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

// bits are reversced for each item of the array
void revers_bits_array (unsigned int *ptr, int cnt)
{
    for (int i = 0; i < cnt; ++i, ++ptr)
        *ptr = reverse_bits(*ptr, 9);
}

UnsignedS1D MakeTwoSymbolArray (unsigned int *ptr, int cnt)
{
    unsigned int a,b;
    int size = cnt >> 1; // divide 2
    if ( cnt & 1) // odd number
        size++;
    UnsignedS1D TwoSymbolArray(size,0);
    for (int i = 0; i < size; i++)
    {
        a = *ptr++;
        // of odd count of the elements, make the last one a zero 
        if ( (cnt & 1) && i == (size-1) ) 
            b = 0;
        else
            b = *ptr++;
        TwoSymbolArray[i] = (b << 16) | a;
    }
    return TwoSymbolArray;
}

#include <sys/time.h>

typedef long long LL; 
// returns time in mksec
static LL getTime (void) 
{ 
  struct timeval tv; 
  LL retval; 

  gettimeofday (&tv, NULL); 
  retval = (tv.tv_sec * 1000000) + (tv.tv_usec); 
  return retval; 
} 

/***/
//-------------------------------------
// Test for UTL_CODEC:Encode8b10b function.
// Single site variant
//-------------------------------------
TEST(Encode8b10b_S)
{
    // To have correct data array it is necessary to reverse bits in these arrays,
    // because they were initiated in "abcdei fghj" order ('a' is LSB, 'j' is MSB)
    // This is done only one time
    revers_bits_array(D0_31dot0_POS_DISP,32);
    revers_bits_array(D0_31dot0_NEG_DISP, 32);
    revers_bits_array(D0dot0_7_POS_DISP,8);
    revers_bits_array(D0dot0_7_NEG_DISP, 8);
    revers_bits_array(D0dotA7_POS_DISP,5);
    revers_bits_array(D0dotA7_NEG_DISP, 5);
    revers_bits_array(K28x_Kx7_POS_DISP,12);
    revers_bits_array(K28x_Kx7_NEG_DISP, 12);
    
    UnsignedS1D InputArray(32);
    UnsignedS2D CtrlSymbArray; // control symbols array is empty
    UnsignedS1D Array10b;
    // Testing encoding for data symbols D0-31.0
    for( int i = 0; i < 32; i++) 
        InputArray[i] = i;
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);
    CHECK_ARRAY_EQUAL(D0_31dot0_POS_DISP,Array10b,32);
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,NEG_DISPARITY);
    CHECK_ARRAY_EQUAL(D0_31dot0_NEG_DISP,Array10b,32);

    // Testing encoding for  data symbols D0.0-7
    InputArray.Resize(8);
    for( int i = 0; i < 8; i++)
    {
        InputArray[i] = (i<<5);
    }
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);
    CHECK_ARRAY_EQUAL(D0dot0_7_POS_DISP,Array10b,8);
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,NEG_DISPARITY);
    CHECK_ARRAY_EQUAL(D0dot0_7_NEG_DISP,Array10b,8);

    //Testing  data symbols for D17.7,D18.7,19.7: exception Dx.A7(Dx.7 is 0xE0)
    UnsignedS1D InputArrayA7(5);
    InputArrayA7[0] = 17 + 0xE0; 
    InputArrayA7[1] = 18 + 0xE0;
    InputArrayA7[2] = 18 + 0xE0;
    InputArrayA7[3] = 20 + 0xE0;
    InputArrayA7[4] = 20 + 0xE0;
    Array10b = CODEC.Encode8b10b(InputArrayA7,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);
    CHECK_ARRAY_EQUAL(D0dotA7_POS_DISP,Array10b,5);
    
    //Testing Dx.A7 for D11.7,D13.7,14.7: exception Dx.A7(Dx.7 is 0xE0)
    InputArrayA7[0] = 11 + 0xE0;
    InputArrayA7[1] = 13 + 0xE0;
    InputArrayA7[2] = 13 + 0xE0;
    InputArrayA7[3] = 14 + 0xE0;
    InputArrayA7[4] = 14 + 0xE0;
    Array10b = CODEC.Encode8b10b(InputArrayA7,CtrlSymbArray,ONE_SYMBOL,NEG_DISPARITY);
    CHECK_ARRAY_EQUAL(D0dotA7_NEG_DISP,Array10b,5);
    
    //Testing control symbol from control_code_list[]
    UnsignedS1D InputArrayEmpty; // data array is empty
    CtrlSymbArray.Resize(12,2);
    for( int i = 0; i < 12; i++)
    {
        CtrlSymbArray[i][0] = 0; // all control symbol will be at the beginning of return array
        CtrlSymbArray[i][1] = control_code_list[i];
    }
    Array10b = CODEC.Encode8b10b(InputArrayEmpty,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);
    CHECK_ARRAY_EQUAL(K28x_Kx7_POS_DISP,Array10b,12);
    Array10b = CODEC.Encode8b10b(InputArrayEmpty,CtrlSymbArray,ONE_SYMBOL,NEG_DISPARITY);
    CHECK_ARRAY_EQUAL(K28x_Kx7_NEG_DISP,Array10b,12);

    // Checking returning as two symbol array 
    //
    InputArray.Resize(32);
    CtrlSymbArray.Resize(0,2); // empty array
    UnsignedS1D AnswTwoSymbolArray;
    // Testing encoding for data symbols D0-31.0
    for( int i = 0; i < 32; i++) 
        InputArray[i] = i;
    AnswTwoSymbolArray = MakeTwoSymbolArray(D0_31dot0_POS_DISP,32);
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,TWO_SYMBOL,POS_DISPARITY);
    CHECK_ARRAY_EQUAL(AnswTwoSymbolArray,Array10b,16);
    AnswTwoSymbolArray = MakeTwoSymbolArray(D0_31dot0_NEG_DISP,32);
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,TWO_SYMBOL,NEG_DISPARITY);
    CHECK_ARRAY_EQUAL(AnswTwoSymbolArray,Array10b,16);
    // Checking with odd number input items
    InputArray.Resize(31);
    AnswTwoSymbolArray = MakeTwoSymbolArray(D0_31dot0_NEG_DISP,31);
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,TWO_SYMBOL,NEG_DISPARITY);
    CHECK_ARRAY_EQUAL(AnswTwoSymbolArray,Array10b,16);
    //last element should be zero if two byte array and odd number items
    CHECK_EQUAL(0,Array10b[15] & 0xffff0000); 

    // Checking force positive disparity
    //
    revers_bits_array(D0_31dot0_FORCE_POS_DISP,32);
    InputArray.Resize(32);
    // Testing encoding for data symbols D0-31.0
    for( int i = 0; i < 32; i++) 
        InputArray[i] = i;
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,FORCE_POS_DISPARITY);
    CHECK_ARRAY_EQUAL(D0_31dot0_FORCE_POS_DISP,Array10b,32);

    // Checking with data symbols and control symbols together
    //
    revers_bits_array(D0_31dot0_WITH_CTRL_SYMB_POS_DISP,39);
    CtrlSymbArray.Resize(7,2);
    CtrlSymbArray[0][0] = 0;   CtrlSymbArray[0][1] = K28_0; // ind 0
    CtrlSymbArray[1][0] = 5;   CtrlSymbArray[1][1] = K28_1; // before ind 5 two ctrl symbols
    CtrlSymbArray[2][0] = 5;   CtrlSymbArray[2][1] = K28_2;
    CtrlSymbArray[3][0] = 16;  CtrlSymbArray[3][1] = K28_3; // before ind 16 two ctrl symbols
    CtrlSymbArray[4][0] = 16;  CtrlSymbArray[4][1] = K28_4;
    CtrlSymbArray[5][0] = 32;  CtrlSymbArray[5][1] = K28_5; // after index 31, at the end of array
    CtrlSymbArray[6][0] = 32;  CtrlSymbArray[6][1] = K28_6;
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);
    CHECK_ARRAY_EQUAL(D0_31dot0_WITH_CTRL_SYMB_POS_DISP,Array10b,32+7);

    // Checking error message, when cntrl symb is wrong
    //
    CtrlSymbArray[3][1] = K28_0 - 1; // wrong cntrl symb at index 16
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);

    // Checking error message, when cntrl symb position is wrong
    //
    CtrlSymbArray[3][1] = K28_3; // restore above wrong record
    CtrlSymbArray[4][0] = 15; //  position should not be less than previous positio
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);

    CtrlSymbArray[4][0] = 16; // restore above wrong record
    CtrlSymbArray[6][0] = 33; //  It should not be more than InputArray8b size
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);
    
    InputArray.Resize(65536);
    CtrlSymbArray.Resize(0,2);
    LL start = getTime (); 
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);;
    LL duration = getTime () - start;
    std::cout << "Encode8b10b: 65536 size array. Duration us:"  << duration << std::endl;
}


//-------------------------------------
// Test for UTL_CODEC:Encode8b10b function.
// Multi site variant
//-------------------------------------
TEST(Encode8b10b_M)
{
    UnsignedM1D InputArray(32);
    UnsignedM2D CtrlSymbArray; // control symbols array is empty
    UnsignedM1D Array10b;
    // Testing encoding for data symbols D0-31.0
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 32; i++) 
            InputArray[*si][i] = i;
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        CHECK_ARRAY_EQUAL(D0_31dot0_POS_DISP,Array10b[*si],32);
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,NEG_DISPARITY);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        CHECK_ARRAY_EQUAL(D0_31dot0_NEG_DISP,Array10b[*si],32);
    //Testing control symbol from control_code_list[]
    UnsignedM1D InputArrayEmpty; // data array is empty
    CtrlSymbArray.Resize(12,2);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 12; i++)
        {
            CtrlSymbArray[*si][i][0] = 0; // all control symbol will be at the beginning of return array
            CtrlSymbArray[*si][i][1] = control_code_list[i];
        }
    Array10b = CODEC.Encode8b10b(InputArrayEmpty,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        CHECK_ARRAY_EQUAL(K28x_Kx7_POS_DISP,Array10b[*si],12);
    Array10b = CODEC.Encode8b10b(InputArrayEmpty,CtrlSymbArray,ONE_SYMBOL,NEG_DISPARITY);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        CHECK_ARRAY_EQUAL(K28x_Kx7_NEG_DISP,Array10b[*si],12);

    // Checking returning as two symbol array 
    //
    InputArray.Resize(32);
    CtrlSymbArray.Resize(0,2); // empty array
    UnsignedM1D AnswTwoSymbolArray;
    // Testing encoding for data symbols D0-31.0
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 32; i++) 
            InputArray[*si][i] = i;
    AnswTwoSymbolArray = MakeTwoSymbolArray(D0_31dot0_POS_DISP,32);
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,TWO_SYMBOL,POS_DISPARITY);
    CHECK_ARRAY_EQUAL(AnswTwoSymbolArray,Array10b,16);
    AnswTwoSymbolArray = MakeTwoSymbolArray(D0_31dot0_NEG_DISP,32);
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,TWO_SYMBOL,NEG_DISPARITY);
    CHECK_ARRAY_EQUAL(AnswTwoSymbolArray,Array10b,16);
    // Checking with odd number input items
    InputArray.Resize(31);
    AnswTwoSymbolArray = MakeTwoSymbolArray(D0_31dot0_NEG_DISP,31);
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,TWO_SYMBOL,NEG_DISPARITY);
    CHECK_ARRAY_EQUAL(AnswTwoSymbolArray,Array10b,16);
    //last element should be zero if two byte array and odd number items
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        CHECK_EQUAL(0,Array10b[*si][15] & 0xffff0000); 

    // Checking with data symbols and control symbols together
    //
    InputArray.Resize(32);
    // Testing encoding for data symbols D0-31.0
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 32; i++) 
            InputArray[*si][i] = i;
    CtrlSymbArray.Resize(7,2);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        CtrlSymbArray[*si][0][0] = 0;   CtrlSymbArray[*si][0][1] = K28_0; // ind 0
        CtrlSymbArray[*si][1][0] = 5;   CtrlSymbArray[*si][1][1] = K28_1; // before ind 5 two ctrl symbols
        CtrlSymbArray[*si][2][0] = 5;   CtrlSymbArray[*si][2][1] = K28_2;
        CtrlSymbArray[*si][3][0] = 16;  CtrlSymbArray[*si][3][1] = K28_3; // before ind 16 two ctrl symbols
        CtrlSymbArray[*si][4][0] = 16;  CtrlSymbArray[*si][4][1] = K28_4;
        CtrlSymbArray[*si][5][0] = 32;  CtrlSymbArray[*si][5][1] = K28_5; // after index 31, at the end of array
        CtrlSymbArray[*si][6][0] = 32;  CtrlSymbArray[*si][6][1] = K28_6;
    }
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        CHECK_ARRAY_EQUAL(D0_31dot0_WITH_CTRL_SYMB_POS_DISP,Array10b[*si],32+7);

    // Checking error message, when cntrl symb is wrong
    //
    CtrlSymbArray[SITE_1][3][1] = K28_0 - 1; // wrong cntrl symb at index 16
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);

    // Checking error message, when cntrl symb position is wrong
    //
    CtrlSymbArray[SITE_1][3][1] = K28_3; // restore above wrong record
    CtrlSymbArray[SITE_2][4][0] = 15; //  position should not be less than previous positio
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);

    CtrlSymbArray[SITE_2][4][0] = 16; // restore above wrong record
    CtrlSymbArray[SITE_3][6][0] = 33; //  It should not be more than InputArray8b size
    Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);
}


//-------------------------------------
// Test for UTL_CODEC:Decode10b8b function.
// Single site variant
//-------------------------------------
TEST(Decode10b8b_S)
{
    UnsignedS1D InputArray10b(32);
    UnsignedS1D AnswArray8b(32);
    UnsignedS1D Array8b;
    UnsignedS2D CtrlSymbArray;
    UnsignedS   Error;
    // initiate answer array for D0-31.0 codes
    for( int i = 0; i < 32; i++)
        AnswArray8b[i] = i;
    // Testing decoding for D0-31.0 with pos disparity
    for( int i = 0; i < 32; i++)
        InputArray10b[i] = D0_31dot0_POS_DISP[i];
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); // by default Format10bS is ONE_SYMBOL
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,32);
    // Testing decoding for D0-31.0 with neg disparity
    for( int i = 0; i < 32; i++)
        InputArray10b[i] = D0_31dot0_NEG_DISP[i];
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,32);
    // Checking error messages, when data symbol is wrong
    InputArray10b[12] = 0;
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    // Check wrong value at index[12]  for ret array 
    AnswArray8b[12]= 0xFFFF;
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,32);
    CHECK_EQUAL (12,Error >> 2); // error index is 12 (shifted to 0-29 bit pos)
    CHECK_EQUAL (3,Error & 3);  // error code are bits 0,1

    AnswArray8b.Resize(8,0);
    InputArray10b.Resize(8);
    for( int i = 0; i < 8; i++)
        AnswArray8b[i] = (i<<5);
    // Testing decoding for data symbols D0.0-7 with pos disparity
    for( int i = 0; i < 8; i++)
        InputArray10b[i] = D0dot0_7_POS_DISP[i];
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,8);
    // Testing decoding for data symbols D0.0-7 with neg disparity
    for( int i = 0; i < 8; i++)
        InputArray10b[i] = D0dot0_7_NEG_DISP[i];
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,8);

    AnswArray8b.Resize(5,0);
    InputArray10b.Resize(5);
    //Testing  data symbols for D17.7,D18.7,19.7: exception Dx.A7(Dx.7 is 0xE0)
    AnswArray8b[0] = 17 + 0xE0; 
    AnswArray8b[1] = 18 + 0xE0;
    AnswArray8b[2] = 18 + 0xE0;
    AnswArray8b[3] = 20 + 0xE0;
    AnswArray8b[4] = 20 + 0xE0;
    for( int i = 0; i < 5; i++)
        InputArray10b[i] = D0dotA7_POS_DISP[i];
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,5);
    //Testing Dx.A7 for D11.7,D13.7,14.7: exception Dx.A7(Dx.7 is 0xE0)
    AnswArray8b[0] = 11 + 0xE0;
    AnswArray8b[1] = 13 + 0xE0;
    AnswArray8b[2] = 13 + 0xE0;
    AnswArray8b[3] = 14 + 0xE0;
    AnswArray8b[4] = 14 + 0xE0;
    for( int i = 0; i < 5; i++)
        InputArray10b[i] = D0dotA7_NEG_DISP[i];
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,5);

    //Testing control symbol from control_code_list[]
    UnsignedS2D AnswCtrlSymbArray(12,2);
    for( int i = 0; i < 12; i++)
    {
        AnswCtrlSymbArray[i][0] = 0; // all control symbol will be at the beginning of return array
        AnswCtrlSymbArray[i][1] = control_code_list[i];
    }
    InputArray10b.Resize(12);
    for( int i = 0; i < 12; i++)
        InputArray10b[i] = K28x_Kx7_POS_DISP[i];
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    CHECK_ARRAY_EQUAL (AnswCtrlSymbArray,CtrlSymbArray,12);
    for( int i = 0; i < 12; i++)
        InputArray10b[i] = K28x_Kx7_NEG_DISP[i];
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    CHECK_ARRAY_EQUAL (AnswCtrlSymbArray,CtrlSymbArray,12);

    // Checking when InputArray10b is a two symbol array 
    //
    AnswArray8b.Resize(32);
    CtrlSymbArray.Resize(0,2); // empty array
    // initiate answer array for D0-31.0 codes
    for( int i = 0; i < 32; i++)
        AnswArray8b[i] = i;
    // Testing decoding for D0-31.0 with pos disparity
    InputArray10b = MakeTwoSymbolArray(D0_31dot0_POS_DISP,32);
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error,TWO_SYMBOL); 
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,32);
    // Testing decoding for D0-31.0 with neg disparity
    InputArray10b = MakeTwoSymbolArray(D0_31dot0_NEG_DISP,32);
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error,TWO_SYMBOL); 
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,32);

    // Checking with data symbols and control symbols together
    //
    CtrlSymbArray.Resize(0,2); // empty array
    InputArray10b.Resize(32+7);
    for( int i = 0; i < 39; i++)
        InputArray10b[i] = D0_31dot0_WITH_CTRL_SYMB_POS_DISP[i];
    AnswArray8b.Resize(32);
    for( int i = 0; i < 32; i++)
        AnswArray8b[i] = i;
    AnswCtrlSymbArray.Resize(7,2);
    AnswCtrlSymbArray[0][0] = 0;   AnswCtrlSymbArray[0][1] = K28_0; // ind 0
    AnswCtrlSymbArray[1][0] = 5;   AnswCtrlSymbArray[1][1] = K28_1; // before ind 5 two ctrl symbols
    AnswCtrlSymbArray[2][0] = 5;   AnswCtrlSymbArray[2][1] = K28_2;
    AnswCtrlSymbArray[3][0] = 16;  AnswCtrlSymbArray[3][1] = K28_3; // before ind 16 two ctrl symbols
    AnswCtrlSymbArray[4][0] = 16;  AnswCtrlSymbArray[4][1] = K28_4;
    AnswCtrlSymbArray[5][0] = 32;  AnswCtrlSymbArray[5][1] = K28_5; // after index 31, at the end of array
    AnswCtrlSymbArray[6][0] = 32;  AnswCtrlSymbArray[6][1] = K28_6;
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,32);
    CHECK_ARRAY_EQUAL (AnswCtrlSymbArray,CtrlSymbArray,7);
    CHECK_EQUAL (32,Array8b.GetSize());
    CHECK_EQUAL (7, CtrlSymbArray.GetSize(2));
    
    InputArray10b.Resize(65536,D0_31dot0_POS_DISP[0]);
    CtrlSymbArray.Resize(0,2);
    LL start = getTime (); 
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    LL duration = getTime () - start;
    std::cout << "Decode10b8b: 65536 size array. Duration us:"  << duration << std::endl;
}


//-------------------------------------
// Test for UTL_CODEC:Decode10b8b function.
// Multi site variant
//-------------------------------------
TEST(Decode10b8b_M)
{
    UnsignedM1D InputArray10b(32);
    UnsignedM1D AnswArray8b(32);
    UnsignedM1D Array8b;
    UnsignedM2D CtrlSymbArray;
    UnsignedM   Error;
    // initiate answer array for D0-31.0 codes
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 32; i++)
            AnswArray8b[*si][i] = i;
    // Testing decoding for D0-31.0 with pos disparity
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 32; i++)
            InputArray10b[*si][i] = D0_31dot0_POS_DISP[i];
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); // by default Format10bS is ONE_SYMBOL
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,32);
    // Testing decoding for D0-31.0 with neg disparity
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 32; i++)
            InputArray10b[*si][i] = D0_31dot0_NEG_DISP[i];
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,32);
    // Checking error messages, when data symbol is wrong
    InputArray10b[SITE_2][12] = 0;
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    // Check wrong value at index[12]  for ret array 
    AnswArray8b[SITE_2][12]= 0xFFFF;
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,32);
    CHECK_EQUAL (12,Error[SITE_2] >> 2); // error index is 12 (shifted to 0-29 bit pos)
    CHECK_EQUAL (3,Error[SITE_2] & 3);  // error code are bits 0,1

    //Testing control symbol from control_code_list[]
    UnsignedM2D AnswCtrlSymbArray(12,2);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 12; i++)
        {
            AnswCtrlSymbArray[*si][i][0] = 0; // all control symbol will be at the beginning of return array
            AnswCtrlSymbArray[*si][i][1] = control_code_list[i];
        }
    InputArray10b.Resize(12);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 12; i++)
            InputArray10b[*si][i] = K28x_Kx7_POS_DISP[i];
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    CHECK_ARRAY_EQUAL (AnswCtrlSymbArray,CtrlSymbArray,12);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 12; i++)
            InputArray10b[*si][i] = K28x_Kx7_NEG_DISP[i];
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    CHECK_ARRAY_EQUAL (AnswCtrlSymbArray,CtrlSymbArray,12);

    // Checking when InputArray10b is a two symbol array 
    //
    AnswArray8b.Resize(32);
    CtrlSymbArray.Resize(0,2); // empty array
    // initiate answer array for D0-31.0 codes
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 32; i++)
            AnswArray8b[*si][i] = i;
    // Testing decoding for D0-31.0 with pos disparity
    InputArray10b = MakeTwoSymbolArray(D0_31dot0_POS_DISP,32);
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error,TWO_SYMBOL); 
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,32);
    // Testing decoding for D0-31.0 with neg disparity
    InputArray10b = MakeTwoSymbolArray(D0_31dot0_NEG_DISP,32);
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error,TWO_SYMBOL); 
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,32);

    // Checking with data symbols and control symbols together
    //
    CtrlSymbArray.Resize(0,2); // empty array
    InputArray10b.Resize(32+7);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 39; i++)
            InputArray10b[*si][i] = D0_31dot0_WITH_CTRL_SYMB_POS_DISP[i];
    AnswArray8b.Resize(32);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        for( int i = 0; i < 32; i++)
            AnswArray8b[*si][i] = i;
    AnswCtrlSymbArray.Resize(7,2);
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        AnswCtrlSymbArray[*si][0][0] = 0;   AnswCtrlSymbArray[*si][0][1] = K28_0; // ind 0
        AnswCtrlSymbArray[*si][1][0] = 5;   AnswCtrlSymbArray[*si][1][1] = K28_1; // before ind 5 two ctrl symbols
        AnswCtrlSymbArray[*si][2][0] = 5;   AnswCtrlSymbArray[*si][2][1] = K28_2;
        AnswCtrlSymbArray[*si][3][0] = 16;  AnswCtrlSymbArray[*si][3][1] = K28_3; // before ind 16 two ctrl symbols
        AnswCtrlSymbArray[*si][4][0] = 16;  AnswCtrlSymbArray[*si][4][1] = K28_4;
        AnswCtrlSymbArray[*si][5][0] = 32;  AnswCtrlSymbArray[*si][5][1] = K28_5; // after index 31, at the end of array
        AnswCtrlSymbArray[*si][6][0] = 32;  AnswCtrlSymbArray[*si][6][1] = K28_6;
    }
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    CHECK_ARRAY_EQUAL (AnswArray8b,Array8b,32);
    CHECK_ARRAY_EQUAL (AnswCtrlSymbArray,CtrlSymbArray,7);
    
    CHECK_EQUAL (32,Array8b.GetSize());
    CHECK_EQUAL (7, CtrlSymbArray.GetSize(2));

    InputArray10b.Resize(65536,D0_31dot0_POS_DISP[0]);
    CtrlSymbArray.Resize(0,2);
    LL start = getTime (); 
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error); 
    LL duration = getTime () - start;
    std::cout << "Multisite N=" << ActiveSites.GetNumSites() << " Decode10b8b: 65536 size array. Duration us:"  << duration << std::endl;
}

/***
TEST(Decode8b10b_Profiling)
{
    UnsignedS1D InputArray10b(1);
    UnsignedS1D Array8b;
    UnsignedS2D CtrlSymbArray;
    UnsignedS   Error;
    UnsignedS1D InputArray(1,31);
    UnsignedS1D Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);

    InputArray10b[0] = reverse_bits(B8(101011)<<4 | B8(0100),9); // RD+1 D0.31
    LL start = getTime(); 
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error);
    LL duration = getTime() - start;
    std::cout << " Decode10b8b Profiling : 1 size array. Duration us:"  << duration << std::endl;

//    InputArray10b[0] = reverse_bits(B8(100001)<<4 | B8(0111),9); // RD+1 K30.7
//    cout << "Array10b[0] "  <<  Array10b[0] << endl;

    start = getTime(); 
    InputArray10b.Resize (65536);
    duration = getTime() - start;
    std::cout << " Resizing Decode10b8b Profiling : 65536  size array. Duration us:"  << duration << std::endl;

    InputArray10b = Array10b[0];   
    cout << "InputArray10b[0] "  <<  InputArray10b[0] << endl;
    start = getTime(); 
    Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error);
    duration = getTime() - start;
    std::cout << " Decode10b8b Profiling : 65536  size array. Duration us:"  << duration << std::endl;

    if (Error != 0)
    	cout << "Error "  <<  Error << endl;
    else
//	cout << "CtrlSymbArray[0][1] "  <<  CtrlSymbArray[0][1] << endl;
	cout << "Array8b[25] D0.31 = "  <<  Array8b[25] << endl;

    start = getTime(); 
    InputArray10b.Resize (65000,SV_CONTENT_KEEP);
    duration = getTime() - start;
    std::cout << " Resizing Decode10b8b Profiling : 65000 size array. Duration us:"  << duration << std::endl;
	
}

***/

static bool SetupSites()
{
	int NUM_LOADED_SITES = 4;
    
	SITE arr1[MAX_SUPPORTED_SITES];
    
	arr1[0] = SITE_1;
	arr1[1] = SITE_2;
	arr1[2] = SITE_3;
	arr1[3] = SITE_4;

	utl_Sites::SetLoadedSites(arr1, NUM_LOADED_SITES);
    
	return true;
}

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);
