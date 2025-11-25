/*
 *  This source file is the property of LTX Corporation.
 *
 *          Copyright 1985, LTX Corporation
 *
 */
/*  revision history : most recent first 
 *
 *  07-28-94    Ken     Added set_copy function
 *  11-May-94	bsa	Changed SET to T_SET to make the gnu compiler happy.
 *  02-14-94   alski   Added some love from Cupid and fixed a typecast. The
 *                     storage classifier "FAST" can not be used in typecasts
 *                     on some platforms.
 *  21-nov-89  NDG   : set set_result->setlen correctly in all functions when siz1 == siz2
 */

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include "include/ltx_std.h"
#include "include/setlib.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"


/*-f- T_SET *set_and ( set1, set2 )
 *
 *    T_SET *set1    - Set pointer
 *    T_SET *set2    - Set pointer
 *    
 *  Performs a bitwise AND between two sets.  If the sets are not of
 *  equal size, the extend bit of the smaller set is used to extend
 *  the smaller set to the larger size. 
 *  Returns a pointer to a T_SET structure.
 */

T_SET *set_and (T_SET *set1, T_SET *set2)
{
    WORD *st1 ;
    WORD *st2 ;
    WORD *st ;
    T_SET  *set_result ;
    WORD n ;
    WORD siz1 ;
    WORD siz2 ;
         
    set_result = ( T_SET *)( calloc ( 1, sizeof ( T_SET )) ) ;
                 
/* Pointers to actual sets */

    st1 = set1->setptr ;
    st2 = set2->setptr ; 

/* Convert sizes from bits to words */

    siz1 = ( set1->setlen + 15 ) / 16 ;
    siz2 = ( set2->setlen + 15 ) / 16 ;
                 
/* If set sizes equal, AND all words. */

    if ( siz1 == siz2 )
        {
        st = ( WORD *)( calloc ( siz1 , sizeof( WORD )) ) ;
        set_result->setptr = st ;
        set_result->setlen =  ( set2->setlen > set1->setlen ) ? set2->setlen : set1->setlen ;

        for ( n = siz1 ; n ; n-- )
            *st++ = ( *st1++ ) & ( *st2++ ) ;
        }

/* If set1 smaller than set2, AND left over upper words of set2 with 
 * the extend bit of set1.  Result set length is length of set2. */

    else if ( siz1 < siz2 )
        {
        st = ( WORD *)( calloc ( siz2 , sizeof( WORD )) ) ;
        set_result->setptr = st ;
        set_result->setlen = set2->setlen ;

        if ( set1->extend )
            {
            for ( n = siz2 - siz1 ; n ; n-- )
                *st++ = *st2++ ;
            }
        else
            {
            for ( n = siz2 - siz1 ; n ; n--, st2++ )
                *st++ = 0 ;
            }
        
        for ( n = siz1 ; n ; n-- )
            *st++ = ( *st1++ ) & ( *st2++ ) ; 
        }
         
/* If set1 larger than set2, AND left over upper words of set1 with
 * the extend bit of set2.  Result set length is length of set1. */

    else   
        {
        st = ( WORD *)( calloc ( siz1 , sizeof( WORD )) ) ;
        set_result->setptr = st ;
        set_result->setlen = set1->setlen ;

        if ( set2->extend )
            {
            for ( n = siz1 - siz2 ; n ; n-- )
                *st++ = *st1++ ;
            }
        else
            {
            for ( n = siz1 - siz2 ; n ; n--, st1++ )
                *st++ = 0 ;
            }
        
        for ( n = siz2 ; n ; n-- )
            *st++ = ( *st1++ )  & ( *st2++ ) ;        

        }                    

    set_result->extend = set1->extend && set2->extend ;
	return ( set_result ) ;
}	


/*-h- T_SET *set_or ( set1, set2 )
 *
 *    T_SET *set1    - Set pointer
 *    T_SET *set2    - Set pointer
 *
 *  Performs a bitwise OR between two sets.  If the sets are not
 *  of equal size, the extend bit of the smaller set is used to
 *  extend the smaller set to the larger size.
 *  Returns a T_SET pointer.
 */

T_SET *set_or (T_SET *set1, T_SET *set2)
{
    WORD *st1 ;
    WORD *st2 ;
    WORD *st ;
    T_SET  *set_result ;
    WORD n ;
    WORD siz1 ;
    WORD siz2 ;
                           
    set_result = ( T_SET *)( calloc ( 1, sizeof ( T_SET )) ) ;

/* Pointers to actual sets. */

    st1 = set1->setptr ;
    st2 = set2->setptr ;

/* Convert set sizes from bits to words. */

    siz1 = ( set1->setlen + 15 ) / 16 ;
    siz2 = ( set2->setlen + 15 ) / 16 ;

/* If set sizes equal, OR all words. */

    if ( siz1 == siz2 ) 
        {
        st = ( WORD *)( calloc ( siz1 , sizeof( WORD )) ) ;
        set_result->setptr = st ;
        set_result->setlen =  ( set2->setlen > set1->setlen ) ? set2->setlen : set1->setlen ;

        for ( n = siz1 ; n ; n-- )
            *st++ = ( *st1++ ) | ( *st2++ ) ;
        }

/* If set1 is smaller than set2, the left over upper bits of set2
 * are OR'ed with the extend bit of set1.  The result set size is
 * the size of set2.  */

    else if ( siz1 < siz2 )
        {
        st = ( WORD *)( calloc ( siz2 , sizeof( WORD )) ) ;
        set_result->setptr = st ;
        set_result->setlen = set2->setlen ;

        if ( set1->extend )
            {
            for ( n = siz2 - siz1 ; n ; n--, st2++ )
                *st++ = 0xffff ;
            }
        else
            {
            for ( n = siz2 - siz1 ; n ; n-- )
                *st++ = *st2++ ;
            }
        
        for ( n = siz1 ; n ; n-- )
            *st++ = ( *st1++ ) | ( *st2++ ) ; 
        }
                      
/* If set1 is larger than set2, the left over upper bits of set1
 * are OR'ed with the extend bit of set2.  The result set size is
 * the size of set1.  */

    else                     
        {
        st = ( WORD *)( calloc ( siz1 , sizeof( WORD )) ) ;
        set_result->setptr = st ;
        set_result->setlen = set1->setlen ;

        if ( set2->extend )
            {
            for ( n = siz1 - siz2 ; n ; n--, st1++ )
                *st++ = 0xffff ;
            }
        else
            {
            for ( n = siz1 - siz2 ; n ; n-- )
                *st++ = *st1++ ;
            }
        
        for ( n = siz2 ; n ; n-- )
            *st++ = ( *st1++ ) | ( *st2++ ) ;        
        }                    

    set_result->extend = set1->extend || set2->extend ;
	return ( set_result ) ;
}	



/*-h- BOOL set_equal ( set1, set2 )
 *
 *    T_SET *set1         - Set pointer
 *    T_SET *set2         - Set pointer
 *
 *  Compares two sets for equality.  If the sets are not of equal
 *  size, the extend bit of the smaller set is used to extend the
 *  smaller set to the larger size.
 *  Returns a boolean value YES or NO.
 */                            

BOOL set_equal (T_SET *set1, T_SET *set2)
{
    WORD *st1 ;
    WORD *st2 ;
    WORD n ;
    WORD siz1 ; 
    WORD siz2 ;
         
/* Pointers to actual sets. */

    st1 = set1->setptr ;
    st2 = set2->setptr ;

/* Convert sizes from bits to words. */

    siz1 = ( set1->setlen + 15 ) / 16 ;
    siz2 = ( set2->setlen + 15 ) / 16 ;

/* If set sizes equal, check if all words equal. */

    if ( siz1 == siz2 ) 
        {
        for ( n = siz1 ; n ; n-- )
            {
            if ( *st1++ != *st2++ )
                return ( NO ) ;
            }         

        return ( YES ) ;
        }

/* If set1 is smaller than set2, the left over upper bits of set2
 * must be zero for the two sets to be equal. */

    else if ( siz1 < siz2 )
        {
        for ( n = siz2 - siz1 ; n ; n-- )
            {
            if ( *st2++ != 0 )
                return ( NO ) ;
            }         

        for ( n = siz1 ; n ; n-- )
            {
            if ( *st1++ != *st2++ )
                return ( NO ) ;
            }

        return ( YES ) ;
        }

/* If set1 is larger than set2, the left over upper bits of set1
 * must be zero for the two sets to be equal.  */


    else        
        {
        for ( n = siz1 - siz2 ; n ; n-- )
            {
            if ( *st1++ != 0 )
                return ( NO ) ;
            }         

        for ( n = siz2 ; n ; n-- )
            {
            if ( *st1++ != *st2++ )
                return ( NO ) ;
            }

        return ( YES ) ;
        }
}
		
   
/*-h- T_SET *set_not ( set1 )
 *
 *    T_SET *set1     - set pointer
 *
 *  Complements a set.  Returns a pointer to a set containing the
 *  complement of the set.  The extend bit is also complemented.
 */   
 

T_SET *set_not (T_SET *set1)
{

    WORD *st1 ;
	WORD *st ;
    T_SET  *set_result ;
	WORD n ;
    WORD siz1 ;    

    st1 = set1->setptr ;                 /* Pointer to actual set */
    siz1 = ( set1->setlen + 15 )/ 16 ;    /* Convert size to words */

    set_result = ( T_SET *)( calloc ( 1, sizeof ( T_SET )) ) ;                           
    st = ( WORD *)( calloc ( siz1 , sizeof( WORD )) ) ;
    set_result->setptr = st ;
    set_result->setlen = set1->setlen ;
    set_result->extend = !( set1->extend ) ;

	for ( n = siz1 ; n ; n-- )
		*st++ = ~( *st1++ ) ;

	return ( set_result ) ;
}
			               
   
/*-h- T_SET *set_remove ( set1, set2 )
 *
 *    T_SET *set1     - master set
 *    T_SET *set2     - set to remove from master set
 *
 *  Removes all elements in set2 from set1.  If the sets are not
 *  of equal size, the extend bit of the smaller set is used to
 *  extend the smaller set to the larger size.
 *  Returns a T_SET pointer.
 */


T_SET *set_remove (T_SET *set1, T_SET *set2)
{

	WORD *st1 ;
	WORD *st2 ;
	WORD *st ;
         T_SET  *set_result ;
	WORD n ;
    WORD siz1 ;
    WORD siz2 ;
                           
    set_result = ( T_SET *)( calloc ( 1, sizeof ( T_SET )) ) ;

/* Pointers to actual sets. */

    st1 = set1->setptr ;
    st2 = set2->setptr ;

/* Converts sizes from bits to words. */

    siz1 = ( set1->setlen + 15 )/ 16 ;
    siz2 = ( set2->setlen + 15 )/ 16 ;

/* If set sizes equal, AND set1 with complement of set2. */

    if ( siz1 == siz2 )
        {
        st = ( WORD *)( calloc ( siz1 , sizeof( WORD )) ) ;
        set_result->setptr = st ;
        set_result->setlen =  ( set2->setlen > set1->setlen ) ? set2->setlen : set1->setlen ;

        for ( n = siz1 ; n ; n-- )
            *st++ = *st1++ & ~( *st2++ ) ;
        }

/* If set1 is smaller than set2, the upper bits of the result beyond
 * the size of set1 are the complements of the corresponding bit of
 * set2 if the extend bit of set1 is set.  If the extend bit of set1
 * is not set, the upper bits are zero.  */

    else if ( siz1 < siz2 ) 
        {
        st = ( WORD *)( calloc ( siz2 , sizeof( WORD )) ) ;
        set_result->setptr = st ;
        set_result->setlen = set2->setlen ;

        if ( set1->extend )
            {
            for ( n = siz2 - siz1 ; n ; n-- )
                *st++ = ~( *st2++ ) ;
            }
        else
            {
            for ( n = siz2 - siz1 ; n ; n--, st2++ )
                *st++ = 0 ;
            }

        for ( n = siz1 ; n ; n-- )
            *st++ = *st1++ & ~( *st2++ ) ;
        }
                      
/* If set1 is larger than set2, the upper bits of the result beyond
 * the size of set2 are zero if the extend bit of set2 is set.  If
 * the extend bit of set2 is not set, the upper bits are set 
 * according to the corresponding bits of set1.  */

    else      
        {
        st = ( WORD *)( calloc ( siz1 , sizeof( WORD )) ) ;
        set_result->setptr = st ;
        set_result->setlen = set1->setlen ;

        if ( set2->extend )
            {
            for ( n = siz1 - siz2 ; n ; n--, st1++ )
                *st++ = 0 ;
            }
        else
            {
            for ( n = siz1 - siz2 ; n ; n-- )
                *st++ = *st1++ ;
            }

        for ( n = siz2 ; n ; n-- )
            *st++ = *st1++ & ~( *st2++ ) ;
        }

    set_result->extend = set1->extend && !( set2->extend ) ;
	return ( set_result ) ;
}
              


/*-h- T_SET *set_right_shift ( set1, ct )
 *
 *    T_SET  *set1        - set to shift
 *    WORD  ct          - number of bits to shift
 *                      
 *  Shifts the set to the right by (ct) bits.  The extend bit of
 *  the set is shifted in from the left.
 *  Returns a T_SET pointer.
 */


T_SET *set_right_shift (T_SET *set1, WORD ct)
{
    WORD   size ;     
    WORD  *from ;     
    WORD  *st ;     
    T_SET   *set_result ;
    WORD   words ;  
    WORD   bits ;   
    LWORD  n ;    
    WORD   mask ;
    WORD   left_bits ;

/* Converts size from bits to words. */
                       
    size = ( set1->setlen + 15 )/ 16 ;

/* Allocate result set. */
                            
    set_result = ( T_SET *)( calloc ( 1, sizeof ( T_SET )) ) ;         
    st = ( WORD *)( calloc ( size , sizeof( WORD )) ) ;
    set_result->setptr = st ;
    set_result->setlen = set1->setlen ;
    set_result->extend = set1->extend ;

/* If number of bits to shift is greater or equal to the set size, 
 * then the result is simply the extend bit shifted in.  */

    if ( ct >= set1->setlen )
        {
        mask = ( set1->extend ?  0xffff : 0 ) ;

        for ( n = size ; n ; n-- )
                *st++ = mask ;
        }
               
/* If number of bits to shift is smaller than the set size, then 
 * calculate number of whole words to shift and the bits left over.
 * The set is shifted by words first then shifted by the left 
 * over bits.  */

    else
        {
        words = ct / 16 ;        
        bits = ct % 16 ;

/* Copy the set into the result set by words, offsetting the pointer
 * by the number of whole words to shift.  */

        from = set1->setptr ;
        st += words ;

        for ( n = size - words ; n ; n-- )
            *st++ = *from++ ;              
                                  
/* Fill upper words shifted out with the extend bit.  */

        if ( words )
            {
            st = set_result->setptr ;
            mask = ( set1->extend ?  0xffff : 0 ) ;
            for ( n = words ; n ; n-- )
                *st++ = mask ;
            }

/* Shift the set by the number of bits to shift. */

        if ( bits ) 
            {
            if ( size > 1 )
                {
                st = set_result->setptr + size - 1 ;
                
                for ( n = size - words - 1 ; n ; n--, st-- )
/* EYM casted */ *st = *( WORD *)( st - 1 ) >> bits ;
                }
            else
                st = set_result->setptr ;
 
/* If the extend bit is set, fill in the bits beyond the last bit
 * of the set with ones. */
                    
            if ( set1->extend )
                {
                left_bits = set1->setlen % 16 ;
                
                if ( left_bits == 0 )
                    left_bits = 16 ;

                if ( left_bits <= bits )
                    {
                    *st++ = 0xffff ;
                    *st |= 0xffff << ( 16 + left_bits - bits ) ;
                    }
                else
                    *st = (*st >> bits) | 0xffff << (left_bits - bits) ;
                }
            else
                *st >>= bits ;
            }
        }

    return ( set_result ) ;
}



/*-h- T_SET *set_left_shift ( set1, ct )
 *
 *    T_SET  *set1         - set to shift
 *    WORD ct            - number of bits to shift
 *                  
 *  Shifts the set to the left by (ct) bits.  Zeros are shifted
 *  in from the right.
 *  Returns a T_SET pointer.
 */

 
T_SET *set_left_shift (T_SET *set1, WORD ct)
{
    WORD   size ;     
    WORD  *from ;     
    WORD  *st ;     
    T_SET   *set_result ;
    WORD   words ;  
    WORD   bits ;   
    WORD   n ;    

/* Conver size from bits to words. */
                       
    size = ( set1->setlen + 15 )/ 16 ;

/* Allocate result set. */
                            
    set_result = ( T_SET *)( calloc ( 1, sizeof ( T_SET )) ) ;
    st = ( WORD *)( calloc ( size , sizeof( WORD )) ) ;
    set_result->setptr = st ;
    set_result->setlen = set1->setlen ;
    set_result->extend = set1->extend ;                   

/* If the number of bits to shift is greater than the set size, the whole set is 
 * filled with zeros.  */

    if ( ct >= set1->setlen )
        {
        for ( n = size ; n ; n-- )
            *st++ = 0 ;
        }         
                     
/* If the number of bits to shift is smaller than the set size, then 
 * calculate the number of whole words to shift and the number of
 * left over bits.  The set is shited by words first then by the 
 * left over bits.  */

    else
        {
        words = ct / 16 ; 
        bits = ct % 16 ;

        st = set_result->setptr ;
        from = set1->setptr + words ;

        for ( n = size - words ; n ; n-- )
            *st++ = *from++ ; 
                 
/* Fill the lower words with zeros. */

        if ( words )
            {
            for ( n = words ; n ; n-- )
                *st++ = 0 ;
            }
                                         
        if ( bits ) 
            {
            st = set_result->setptr ;

/* Shift each word by the number of bits. */

            for ( n = size - words - 1 ; n ; n--, st++ )
/* EYM casted */ *st = *( WORD *)st >> ( 16 - bits )  ;
                                            
/* Shift the last (lower elements) word. */

            *st <<= bits ;
            }
        }

    return ( set_result ) ;
}


/*-h- BOOL set_subset ( set1, set2 )
 *
 *    T_SET *set1          - subset
 *    T_SET *set2          - master set
 *
 *  Checks if set1 is a subset of set2.  The extend bit is used to
 *  extend the smaller set to the larger size.
 *  Returns a boolean YES or NO.
 */


BOOL set_subset (T_SET *set1, T_SET *set2)
{
    WORD n ;
    WORD *st1 ;
    WORD *st2 ;
    WORD siz1 ;
    WORD siz2 ;

/* Convert set sizes from bits to words. */

    siz1 = ( set1->setlen + 15 )/ 16 ;
    siz2 = ( set2->setlen + 15 )/ 16 ;

/* If the extend bit of set1 is set but the extend bit of set2 is not, then
 * set1 is NOT a subset of set2.  */

	if ( set1->extend && !( set2->extend )) 
        return ( NO ) ;

/* If set1 is larger than set2, then check if each word of set1 is a subset of
 * the corresponding word of set2 up to the size of set2.  The words are matched
 * from the lower word up.  If the extend bit of set2 is not set, then set1
 * must be all zeros beyond the size of set2.  If the extend bit of set2 is
 * set, there is no need to check beyond the size of set2.  */

	else  if ( siz1 > siz2 ) 
		{   
        st1 = set1->setptr ;
        st2 = set2->setptr ;

        if ( !( set2->extend ))
            {
            for ( n = siz1 - siz2 ; n ; n-- )
                {
                if ( ( *st1++ ) != 0 )
                    return ( NO ) ;
                }
            }
        else
            st1 += siz1 - siz2 ;
            
		for ( n = siz2 ; n ; n-- , st1++, st2++ )
            {
            if ( ( *st1 & *st2 ) != *st1 )
                return ( NO ) ;
		    }

        return ( YES ) ;
        }
                                
/* If set1 is smaller or the same size as set2, then check if each word of
 * set1 is a subset of the corresponding word of set2.  The words are "matched"
 * from the lower word up.  */

    else
        {
        st1 = set1->setptr ;
        st2 = set2->setptr ;

        if ( siz1 < siz2 ) 
            st2 += siz2 - siz1 ;

        for ( n = siz1 ; n ; n--, st1++, st2++ )
            {
            if ( ( *st1 & *st2 ) != *st1 )
                return ( NO ) ;
            }         

        return ( YES ) ;
        } 
}


                                  
/*-h- BOOL set_element ( set1, num )
 *
 *    T_SET *set1     - set
 *    WORD num      - element
 *       
 *  Checks if num is an element of the set.  The extend bit of the
 *  set is used, if needed, to extend the set far enough to contain
 *  the element.
 *  Returns a boolean YES or NO.
 */

BOOL set_element (T_SET *set1, WORD num)
{
    WORD index ;
    WORD *st ;
    WORD siz1 ;
    WORD element ;

/* Convert size from bits to words. */

    siz1 = ( set1->setlen + 15 )/ 16 ; 

   
/* Point to the last word in the set - the lowest elements - and calculate the
 * negative word offset from this pointer to determine in which word the element
 * is located. */

    st = set1->setptr + siz1 - 1 ;  
	index = ( num-1 ) / 16 ;                        

/* If the set is large enough to contain the element, then check if the
 * corresponding bit in the set is set. */ 

	if ( siz1 >= index + 1 )
		{            
        element = 1 << ( ( num - 1 ) % 16 ) ;
        return ( *( st - index ) & element ?  YES : NO ) ;
		}

/* If the set is too small, then check if the extend bit is set. */

	else
        return ( set1->extend ?  YES : NO ) ;
}
            
   
/*-h- T_SET *set_build ( ct, ptr )
 *
 *    WORD ct        - number of elements to include
 *    WORD *ptr      - pointer to first element
 *
 *  Builds a set containing (ct) elements.  The set is sized to 
 *  contain the largest element.  The extend bit of the set is zero.
 *  Returns a T_SET pointer.
 */



T_SET *set_build (WORD ct, WORD *ptr)
{
    T_SET  *set_result ;
    WORD *st ;
    WORD *val ;
    WORD  size ;
    WORD  n ;

/* Find the largest element to determine the set size required. */

	for ( n = ct, size = 0, val = ptr ; n ; n--, val++ )
		{     
		if ( *val > size )
			size = *val ;
		}

/* Convert set size from bits to words and allocate result set. */
                                    
    set_result = ( T_SET *)( calloc ( 1, sizeof( T_SET )) ) ;
    set_result->setlen = size ;
    size = ( size + 15 )/ 16 ;
    st = ( WORD *)( calloc ( size , sizeof( WORD )) ) ;
    set_result->setptr = st ;
    set_result->extend = NO ;

/* Point to the last word in the set. */

    st += size - 1 ;
    val = ptr ;

/* For each element, calculate the negative offset from the set pointer
 * and set the appropriate bit. */
           
    for ( n = ct ; n ; n-- )
		{
		*( st - ( (*val-1) / 16 )) |= 1 << ( (*val-1) % 16 ) ;
		val++ ;
		}

	return ( set_result ) ;
}


/*-h- T_SET *list_to_set ( list1 )
 *
 *    LIST *list1        - list to convert to set
 *
 *  Converts a list to a set.  The set is sized to contain the 
 *  largest list member.
 *  Returns a T_SET pointer.
 */


T_SET *list_to_set (LIST *list1)
{

    WORD *st ;
    WORD *lst ;
    T_SET  *set_result ;
    WORD  size ;
    WORD n ;
                
    lst = list1->listptr ;
                                   
/* Find largest list member to determine set size required. */

    for ( lst = list1->listptr, n = list1->list_len, size = 0 ; n ; n-- , lst++ )
        {
        if ( *lst > size )
            size = *lst ;
        }

/* Convert size from bits to words and allocate result set. */

    set_result = ( T_SET *)( calloc ( 1, sizeof ( T_SET )) ) ;
    set_result->setlen = size ;
    size = ( size + 15 )/ 16 ;
    st = ( WORD *)( calloc ( size , sizeof( WORD )) ) ;
    set_result->setptr = st ;
    set_result->extend = NO ;

/* Point to last word of set. */                 

    st += size - 1 ;

/* For each list element, calculate the negative offset from the set pointer
 * and set appropriate bit in the set.  */

    for ( lst = list1->listptr , n = list1->list_len ; n ; n--, lst++ )
        *( st - ( (*lst-1) / 16 )) |= 1 << ( (*lst-1) % 16 ) ;

    return ( set_result ) ;
}
   

/*-h- T_SET *num_to_set ( num )
 *
 *    LWORD num        - number to convert ot set
 *                         
 *  Converts a number to a set.  The set elements correspond to
 *  the bits in the binary pattern which represents the number.
 *  Returns a T_SET pointer.
 */


T_SET *num_to_set (LWORD num)
{
    
    LWORD *st ;
    T_SET   *set_result ;

    set_result = ( T_SET *)( calloc ( 1, sizeof ( T_SET )) ) ;                                      
    st = ( LWORD *)( calloc ( 1 , sizeof( LWORD )) ) ;

    *st = num ;

    set_result->setptr = ( WORD *)st ;
    set_result->setlen = 32 ;
    set_result->extend = NO ;

	return ( set_result ) ;
}



/*-h- T_SET *set_adjust_size ( set1, new_len )
 *
 *    T_SET *set1         - original set
 *    WORD new_len      - new size in bits
 *                                                          
 *  Adjusts the set size to a new size where the new size is in bits.
 *  Upper bits are discarded and filled to the next word boundary
 *  with the extend bit if the new size is smaller.  If the new
 *  size is larger, the bits beyond the old set size is filled
 *  with the extend bit. 
 *  Returns a T_SET pointer.
 */


T_SET *set_adjust_size (T_SET  *set1, WORD new_len)
{

    WORD *old ;
    WORD *new_mem ;
    T_SET  *set_result ;
    WORD  old_size ;
    WORD  new_size ;
    WORD  n ;
         WORD  mask ; 

/* Convert sizes from bits to words. */

    new_size = ( new_len + 15 ) / 16 ;
    old_size = ( set1->setlen + 15 ) / 16 ;

/* Allocate result set. */
                           
    set_result = (T_SET *) calloc (1, sizeof (T_SET));
    new_mem = (WORD *) calloc (new_size, sizeof (WORD));
    set_result->setptr = new_mem ;
    set_result->extend = set1->extend ;
    set_result->setlen = new_len ;

/* Point to last word of sets. */

    new_mem += new_size - 1 ;
    old = set1->setptr + old_size - 1 ;

/* If the new size is smaller than the old size, copy the set up to the new 
 * size by words to the result and adjust the upper bits according to the 
 * extend bit of the set.  */
                                      
    if ( new_size <= old_size )
        {
        for ( n = new_size ; n ; n-- )
            *new_mem-- = *old-- ;
        }

/* If the new size is larger than the old size, copy the set up to the old
 * size by words and fill the upper words with the extend bit.  */
              
    else 
        {
        for ( n = old_size ; n ; n-- )
            *new_mem-- = *old-- ;

        mask = ( set1->extend ?  0xffff : 0 ) ;

        for ( n = new_size - old_size ; n ; n-- )
            *new_mem-- = mask ;
        } 

/* Clear the bits beyond the new set size.  */
                                               
    mask = new_len % 16 ;
    new_mem++ ;

    if ( mask )
        *new_mem &= 0xffff >> ( 16 - mask ) ;


    return ( set_result ) ;
}



/*-h- T_SET *set_rt_rotate ( set1, ct )
 *
 *    T_SET *set1     - set to rotate
 *    WORD ct       - number of bits to rotate
 * 
 *  Rotate set to the right by the specified number of bits.  Bits
 *  shifted out from the right are shifted into the left.  The
 *  bits beyond the size of the set are ignored during the rotation
 *  and are set to the extend bit.
 */

T_SET *set_rt_rotate (T_SET *set1, WORD ct)
{
    WORD *from ;         /* Pointers to actual sets */
    WORD *st ;            
    T_SET  *set_result ;   /* Pointer to result set */
    WORD size ;          /* Set size in words */
    WORD words ;         /* No. of words to rotate */
    WORD bits ;          /* No. of bits to rotate */
    WORD bits_left ;     /* No. of bits beyond word boundary */
    WORD void_bits ;     /* No. of bits beyond actual set */
    WORD temp ;         
    WORD n ;
                             
/* Convert set size into words and allocate result set.  */

    size = ( set1->setlen + 15 )/ 16 ;

    set_result = ( T_SET *)( calloc ( 1, sizeof ( T_SET )) ) ;         
    st = ( WORD *)( calloc ( size , sizeof( WORD )) ) ;
    set_result->setptr = st ;
    set_result->setlen = set1->setlen ;
    set_result->extend = set1->extend ;

/* Calculate number of words to rotate and number of bits leftover. */
    
    ct = ct % set1->setlen ;
    words = ct / 16 ;
    bits = ct % 16 ;
 
/* Calculate number of bits in upper most word which are in the set
 * and the number of bits which are not.  */

    bits_left = set1->setlen % 16 ;
    void_bits = 16 - bits_left ;
                                            
/* Set up pointers and rotate by words first.  */

    from = set1->setptr ;
    st += words ;

    for ( n = size - words ; n ; n-- )
        *st++ = *from++ ;

    if ( words )
        {
        st = set_result->setptr ;

        for ( n = words ; n ; n-- )
            *st++ = *from++ ;

/* If set size not on word boundary then shift the words. */

        if ( bits_left )
            {
            st = set_result->setptr + words ;

/* EYM casted */ *st = ( ( *( WORD *)(st - 1) >> void_bits ) & 
                    ( 0xffff << bits_left ) ) |
                  ( *st & ( 0xffff >> void_bits ) ) ;
            st-- ;
            
            for ( n = words - 1 ; n ; n--, st-- )
/* EYM casted */ *st = *( WORD *)(st - 1) >> void_bits ;

            *st >>= void_bits ;
            }
        }

/* If bits to rotate, shift the set, keeping the lower bits in a
 * temporary location and then shift them in from the left.  */              

    if ( bits )
        {
        st = set_result->setptr ;
        
        if ( size > 1 )
            {
            st += size - 1 ;
            temp = *st ;

            for ( n = size - 1 ; n ; n-- , st-- )
/* EYM casted */ *st = *( WORD *)(st - 1) >> bits ;
                   
            }
        else
            temp = *st ;

        if ( bits_left >= bits )
            {
            *st = ( *st >> bits ) |
                  ( temp << ( bits_left - bits ) ) ;
            }
        else 
            {
            *st++ = temp >> ( bits - bits_left ) ;
            *st = ( temp << ( 16 - ( bits - bits_left )) ) |
                  ( *st & ( 0xffff >> ( bits - bits_left )) ) ;
            }
        }
                                  
/* Set or clear the upper bits beyond the set size according to the
 * extend bit of the set.  */

    st = set_result->setptr ;

    if ( set1->extend )
        *st |= 0xffff << bits_left ;
    else
        *st &= 0xffff >> void_bits ;
     
    return ( set_result ) ;
}
                      


/*-h- T_SET *set_lf_rotate ( set1, ct )
 *
 *    T_SET *set1     - set to rotate
 *    WORD ct       - number of bits to rotate
 *
 *  Rotate set to the leftt by the specified number of bits.  Bits
 *  shifted out from the left are shifted into the right.  The
 *  bits beyond the size of the set are ignored during the rotation
 *  and are set to the extend bit.
 */

T_SET *set_lf_rotate (T_SET *set1, WORD ct)
{

    WORD *from ;         /* Pointers to actual sets */
    WORD *st ;            
    T_SET  *set_result ;   /* Pointer to result set */
    WORD size ;          /* Set size in words */
    WORD words ;         /* No. of words to rotate */
    WORD bits ;          /* No. of bits to rotate */
    WORD bits_left ;     /* No. of bits beyond word boundary */
    WORD void_bits ;     /* No. of bits beyond actual set */
    WORD temp ;
    WORD n ;
                
/* Convert size from bits to words and allocate result set.  */
             
    size = ( set1->setlen + 15 )/ 16 ;

    set_result = ( T_SET *)( calloc ( 1, sizeof ( T_SET )) ) ;         
    st = ( WORD *)( calloc ( size , sizeof( WORD )) ) ;
    set_result->setptr = st ;
    set_result->setlen = set1->setlen ;
    set_result->extend = set1->extend ;

    ct = ct % set1->setlen ;
    words = ct / 16 ;
    bits = ct % 16 ;
                
    bits_left = set1->setlen % 16 ;
    void_bits = 16 - bits_left ;

    from = set1->setptr + words ;

    for ( n = size - words ; n ; n-- )
        *st++ = *from++ ;

/* Rotate by words first.  */

    if ( words )
        {
        from = set1->setptr ;

        for ( n = words ; n ; n-- )
            *st++ = *from++ ;

        if ( bits_left )
            {
            st = set_result->setptr + size - words ;
                         
            for ( n = words - 1 ; n ; n--, st++ )
/* EYM casted */ *st = *( WORD *)st >> bits_left ;

            *st = ( *st << void_bits ) |
                  ( *( WORD *)(set_result->setptr ) >> bits_left ) ;
            }
        }
                             
/* Rotate by the leftover number of bits.  */

    if ( bits )
        {
        st = set_result->setptr ;

/* EYM casted */ temp = *( WORD *)st >> ( 16 + bits_left - bits ) ;
        
        for ( n = size - 1 ; n ; n-- , st++ )
/* EYM casted */ *st = *( WORD *)st >> ( 16 - bits ) ;
                   
        *st = ( *st << bits ) | 
              ( temp & ( 0xffff >> ( 16 - bits )) );
        }
                                             
/* Set or clear the bits beyond the set according to the extend bit
 * bit of the set.  */

    st = set_result->setptr ;

    if ( set1->extend )
        *st |= 0xffff << bits_left ;
    else
        *st &= 0xffff >> void_bits ;
     
    return ( set_result ) ;
}

/*-h- WORD get_set_ones ( set1 ) .......................................
 *                                                                     .
 *        T_SET *set1 ;                                                  .
 *                                                                     .
 *  Return the number of active elements [ones] in a set. The extend   .
 *  flag is ignored.                                                   .
 *                                                                     .
 *  The T_SET structure is defined in /user/ltx21/include/ltx2.h as      .
 *  follows :                                                          .
 *                                                                     .
 *      typedef struct                                                 .
 *          {                                                          .
 *          BOOL    extend ;     Extend flag                           .
 *          COUNT   setlen ;     Set size in bits                      .
 *          WORD    *setptr ;    Pointer to actual constant set        .
 *          } SET;                                                     .
 *                                                                     .
 *......................................................................
 */
 
WORD get_set_ones (T_SET *set1)
{
    WORD *st ;
    WORD  n ;
    WORD  mask ;
    WORD  cntr;
                          
/* Set up pointers to start at element 1. */
    
    st = set1->setptr + ( (set1->setlen + 15)/16 ) - 1 ; 
         
/* For each word of the set, start at the lsb and use the mask to
 * check if each bit it set.  If the bit is set, increment the count
 * and continue.
 */

    for ( n = 1, cntr = 0, mask = 1 ; n <= set1->setlen ; n++, mask<<=1 )
        {
        if ( !mask )
            {
            mask = 1 ;
            st-- ;
            }

        if ( *st & mask )
            {
            cntr++;
            }
        }            

    return ( cntr ) ;
}



/*-h- WORD get_set_elem ( n, set1 ) ....................................
 *                                                                     .
 *        WORD n;      Number of the active elem you want 1 = first    .
 *        T_SET *set1 ;                                                  .
 *                                                                     .
 *  Return the value of the n th active element in the set.  Return    .
 *  zero if there are less than n active elements.                     .
 *                                                                     .
 *......................................................................
 */
 
WORD get_set_elem (WORD n, T_SET *set1)
{
    WORD *st ;
    WORD  mask ;
    WORD  cntr;
    WORD  loop;
               
/* Set up pointers to start at element 1. */
    
    st = set1->setptr + ( (set1->setlen + 15)/16 ) - 1 ; 
         
/* For each word of the set, start at the lsb and use the mask to
 * check if each bit it set.  If the bit is set, decrement the index count
 * until the n th element is found and return the value.
 */

    for ( loop = 1, cntr = n - 1, mask = 1 ; loop <= set1->setlen ; loop++, mask<<=1 )
        {
        if ( !mask )
            {
            mask = 1 ;
            st-- ;
            }

        if ( *st & mask )
            {
            if (cntr)
                cntr--;
            else   
                return(loop);
            }
        }            

    return ( NO ) ;
}
/*-h- T_SET *set_copy ( set_s, set_d )  *************************************
 *                                                                          *
 *        T_SET *set_s                                                      *
 *        T_SET *set_d                                                      *
 *                                                                          *
 *  SET_D = SET_S                                                           *
 *                                                                          *
 *  Copies the size & extend bit set_s to set_d, allocates memory           *
 *   sufficient to copy the set from set_s into, and assigns the ptr        *
 *   to that memory to the setptr of set_d.                                 *
 *                                                                          *
 *   struct T_SET                                                           *
 *       {                                                                  *
 *       BOOL	extend;		                                                *
 *       COUNT	setlen;		                                                *
 *       WORD	*setptr;	                                                *
 *       };                                                                 *
 ****************************************************************************
 */
T_SET *set_copy (T_SET *set_s, T_SET *set_d)
{
    WORD *src ;
    WORD *dest ;
    WORD  set_size ;
    WORD  n ;

/* Copy the direct things directly */

    set_d->setlen = set_s->setlen;
    set_d->extend = set_s->extend;

/* Convert sizes from bits to words. */

    set_size = ( set_s->setlen + 15 ) / 16 ;

/* Allocate new set. */
                           
    dest = set_d->setptr = (WORD *) calloc (set_size, sizeof (WORD));

/* Copy the set. */

    src = set_s->setptr;
    for ( n = set_size ; n ; n-- )
        *dest++ = *src++ ;

    return ( set_d ) ;
}



