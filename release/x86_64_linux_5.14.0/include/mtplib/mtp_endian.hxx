/***************************************************************************
	Copyright (C) LTX 2005. All rights reserved.

	Module: mtp_endian.hxx

	Created: Eric von Bayer  March 17, 2005

 ***************************************************************************
 
 Description: Correctly handle the endian issues in a centralized file.
 
 ***************************************************************************/

#pragma once

#define SWAP_2_BYTES(a)                             \
{                                                   \
    unsigned short *ptr = (unsigned short *)&(a);   \
    *ptr = bswap_16(*ptr);                          \
}
	
#define SWAP_4_BYTES(a)                         \
{                                               \
    unsigned int *ptr = (unsigned int *)&(a);   \
    *ptr = bswap_32(*ptr);                      \
}

#define SWAP_8_BYTES(a)                                     \
{                                                           \
    unsigned long long *ptr = (unsigned long long *)&(a);   \
    *ptr = bswap_64(*ptr);                                  \
}

#define SWAP_2_SHORTS(x)                        \
{                                               \
    unsigned int *ptr = (unsigned int *)(&(x)); \
    *ptr = ((*ptr & 0xffff0000) >> 16)          \
         | ((*ptr & 0x0000ffff) << 16);         \
}

#define SWAP_4_SHORTS(x)                                    \
{                                                           \
    unsigned long long *ptr = (unsigned long long *)&(x);   \
    *ptr = ((*ptr & 0xffff000000000000) >> 48)              \
         | ((*ptr & 0x0000ffff00000000) >> 16)              \
         | ((*ptr & 0x00000000ffff0000) << 16)              \
         | ((*ptr & 0x000000000000ffff) << 48);             \
}

// Swap 4 bytes at a time in an array pointed to by "array"
// with "count" number of integers in it.

#define SWAP_4_BYTES_ARRAY(array, count)                        \
{                                                               \
    unsigned int *end_swap_ptr = (unsigned int *)(&(array)[0]); \
	unsigned int *end_swap_end = end_swap_ptr + (count);        \
                                                                \
	while (end_swap_ptr < end_swap_end)                         \
    {                                                           \
	    SWAP_4_BYTES(*end_swap_ptr);                            \
	    ++end_swap_ptr;                                         \
	}                                                           \
}

// Swap 2 shorts at a time in an array pointed to by "array"
// with "count" number of integers in it.

#define SWAP_2_SHORTS_ARRAY(array, count)                       \
{                                                               \
    unsigned int *end_swap_ptr = (unsigned int *)(&(array)[0]); \
    unsigned int *end_swap_end = end_swap_ptr + (count);        \
                                                                \
    while (end_swap_ptr < end_swap_end)                         \
    {                                                           \
        SWAP_2_SHORTS(*end_swap_ptr);                           \
        ++end_swap_ptr;                                         \
    }                                                           \
}

// Swap 4 shorts at a time in an array pointed to by "array"
// with "count" number of integers in it.

#define SWAP_8_BYTES_ARRAY(array, count)                                    \
{                                                                           \
    unsigned long long *end_swap_ptr = (unsigned long long *)(&(array)[0]);   \
    unsigned long long *end_swap_end = end_swap_ptr + (count);              \
                                                                            \
    while (end_swap_ptr < end_swap_end)                                     \
    {                                                                       \
        SWAP_8_BYTES(*end_swap_ptr);                                        \
        ++end_swap_ptr;                                                     \
    }                                                                       \
}

// Swap 4 shorts at a time in an array pointed to by "array"
// with "count" number of integers in it.

#define SWAP_4_SHORTS_ARRAY(array, count)                                   \
{                                                                           \
    unsigned long long *end_swap_ptr = (unsigned long long *)(&(array)[0]); \
    unsigned long long *end_swap_end = end_swap_ptr + (count);              \
                                                                            \
    while (end_swap_ptr < end_swap_end)                                     \
    {                                                                       \
        SWAP_4_SHORTS(*end_swap_ptr);                                       \
        ++end_swap_ptr;                                                     \
    }                                                                       \
}


// **************************************************************************
//                                  Bitfield Macros
// **************************************************************************

// Define bitfields

// Little endian bitfields start bottom to top, so if you had a union
// of an integer and 3 bitfields you'd have:
//
// MSB_______________LSB
// <       integer     >
// <  c  ><  b  ><  a  >

#define BITFIELD1(a) a;
#define BITFIELD2(a,b) b; a;
#define BITFIELD3(a,b,c) c; b; a;
#define BITFIELD4(a,b,c,d) d; c; b; a;
#define BITFIELD5(a,b,c,d,e) e; d; c; b; a;
#define BITFIELD6(a,b,c,d,e,f) f; e; d; c; b; a;
#define BITFIELD7(a,b,c,d,e,f,g) g; f; e; d; c; b; a;
#define BITFIELD8(a,b,c,d,e,f,g,h) h; g; f; e; d; c; b; a;
#define BITFIELD9(a,b,c,d,e,f,g,h,i) i; h; g; f; e; d; c; b; a;
#define BITFIELD10(a,b,c,d,e,f,g,h,i,j) j; i; h; g; f; e; d; c; b; a;
#define BITFIELD11(a,b,c,d,e,f,g,h,i,j,k) k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD12(a,b,c,d,e,f,g,h,i,j,k,l) l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD13(a,b,c,d,e,f,g,h,i,j,k,l,m) m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD14(a,b,c,d,e,f,g,h,i,j,k,l,m,n) n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD15(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o) o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD16(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p) p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD17(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q) q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD18(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r) r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD19(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s) s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD20(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t) t; s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD21(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u) u; t; s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD22(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v) v; u; t; s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD23(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w) w; v; u; t; s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD24(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x) x; w; v; u; t; s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD25(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y) y; x; w; v; u; t; s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD26(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z) z; y; x; w; v; u; t; s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD27(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,aa) aa; z; y; x; w; v; u; t; s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD28(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,aa,bb) bb; aa; z; y; x; w; v; u; t; s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD29(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,aa,bb,cc) cc; bb; aa; z; y; x; w; v; u; t; s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD30(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,aa,bb,cc,dd) dd; cc; bb; aa; z; y; x; w; v; u; t; s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;
#define BITFIELD31(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,aa,bb,cc,dd,ee) ee; dd; cc; bb; aa; z; y; x; w; v; u; t; s; r; q; p; o; n; m; l; k; j; i; h; g; f; e; d; c; b; a;

#ifdef __cplusplus
// ByteOrderLongs: This class will reorder byte accesses to match big endian
// notions.  The code will optimize out into being all compile time if used
// with constant offset values.
class ByteOrderLongs {
   private:
	char *bytes;
   public:
	ByteOrderLongs( unsigned int &ptr ) : bytes( (char*) &ptr ) { }
	ByteOrderLongs( unsigned int *ptr ) : bytes( (char*) ptr ) { }
	ByteOrderLongs( unsigned long &ptr ) : bytes( (char*) &ptr ) { }
	ByteOrderLongs( unsigned long *ptr ) : bytes( (char*) ptr ) { }
	ByteOrderLongs( int &ptr ) : bytes( (char*) &ptr ) { }
	ByteOrderLongs( int *ptr ) : bytes( (char*) ptr ) { }
	ByteOrderLongs( long &ptr ) : bytes( (char*) &ptr ) { }
	ByteOrderLongs( long *ptr ) : bytes( (char*) ptr ) { }

	inline char &operator[](int off) { return bytes[off ^ 0x3]; }
};


// ShortOrderLongs: This class will reorder short accesses to match big endian
// notions.  The code will optimize out into being all compile time if used
// with constant offset values.
class ShortOrderLongs {
   private:
	short *shorts;
   public:
	ShortOrderLongs( unsigned int &ptr ) : shorts( (short*) &ptr ) { }
	ShortOrderLongs( unsigned int *ptr ) : shorts( (short*) ptr ) { }
	ShortOrderLongs( unsigned long &ptr ) : shorts( (short*) &ptr ) { }
	ShortOrderLongs( unsigned long *ptr ) : shorts( (short*) ptr ) { }
	ShortOrderLongs( int &ptr ) : shorts( (short*) &ptr ) { }
	ShortOrderLongs( int *ptr ) : shorts( (short*) ptr ) { }
	ShortOrderLongs( long &ptr ) : shorts( (short*) &ptr ) { }
	ShortOrderLongs( long *ptr ) : shorts( (short*) ptr ) { }
	inline short &operator[](int off) { return shorts[off ^ 0x1]; }
};
#endif

#define HI_WORD(x) ( x >> 16 )
#define LO_WORD(x) ( x & 0xFFFF )

#define HI_BYTE(x) ( x >> 24 )
#define MH_BYTE(x) ( ( x >> 16 ) & 0xFF )
#define ML_BYTE(x) ( ( x >> 8 ) & 0xFF )
#define LO_BYTE(x) ( x & 0xFF )
 
