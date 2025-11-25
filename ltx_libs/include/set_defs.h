/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1985, LTX Corporation
 */
/*
 * set_defs.h -- include file for basic bit set definitions.
 * 
 *  A set is represented by a 'bit count' followed by a number of WORDs containing
 *  the actual set of bits.  In order to create a structure to represent this, the
 *  structure is defined with an array[1] of WORDs.  The actual amount of space
 *  needed to allocate a set must be determined from the decided maximum size.
 *  
 *  Sets in Cadence are represented by a word identifying the most significant bit
 *  and then the words containing the bits.  The abstraction supported here has an
 *  additional word to identify the maximum size of the set in additional to the
 *  Most_Significant_Member.  This allows for maximum representation in locations where
 *  set sizes are expected to be dynamic and simple copying of the dynamic sets into
 *  normal Cadence type set areas.
 *  
 *  Macros are defined here to help manage this abstraction.  Be careful not to
 *  confuse the purpose of some macros which necessarily have names which convey
 *  similar meanings.
 */
/*
 *  Revision History:
 *
 *  05-16-02    phu     Disabled ALIGN_WORD macro from struct defs.
 *  03-30-94    alski   Added ALIGN_WORD to structs.
 *  02-20-91    EYM     Modified for ansi c and c++
 *  11-01-90    FLB     Originated file.
 */                                                

#ifndef SET_DEFS_H
#define SET_DEFS_H

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


/* number of words in the 'set_array' field */
#define Words_In_Set_Of_Size(sz)    (((sz) + (8 * sizeof(WORD)) - 1) / (8 * sizeof(WORD)))

/* number of bytes in the 'set_array' field (must be even number of WORDs */
#define Bytes_In_Set_Of_Size(sz)    (Words_In_Set_Of_Size(sz) * sizeof(WORD))


/* template structure type definition */

typedef struct set_type_t
    {
    WORD    msm ;          /* Most Significant Member */
    WORD    size ;         /* maximum member (size of declaration) */
    WORD    set_array[1] ; /* array containing set of bits */
    } SET_TYPE_T;


/* sizeof macro for set allocation (number of bytes of storage needed) */
#define Size_Of_Set_Of_Size(sz)     (sizeof(SET_TYPE_T) + Bytes_In_Set_Of_Size(sz) - sizeof(WORD))

/* In order to be consistant with how Cadence stores sets, the least significant
 * member is stored in the least significant bit of the last word in the 'set_word'
 * array.  The macros below help define the 'bit mask' and 'set_array index' needed
 * to access a member of the set.  Members are numbered from 1 to size.
 */
#define Set_Array_Index(s,e)  (Words_In_Set_Of_Size((s)->size) - Words_In_Set_Of_Size(e))
#define Set_Member_Mask(e)    (1 << (((e) - 1) % (8 * sizeof(WORD))))
                       
#ifdef  _LTX_CXX
    }
#endif


#endif /* SET_DEFS_H */
