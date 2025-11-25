/*
 *  This source file is the property of LTX Corporation.
 *
 *          Copyright 1985 - 1991, LTX Corporation
 *
 */

/*********************************************************************
 *                                                                   *
 *  listlib.c                                                        *
 *                                                                   *
 *  LIST function subroutines.                                       *
 *                                                                   *
 *  The LIST structure is defined in /user/integ/include/ltx2.h      *
 *  as follows :                                                     *
 *                                                                   *
 *         typedef struct                                            *
 *             {                                                     *
 *             WORD  list_len ;    Number of elements in list        *
 *             WORD *listptr ;     Pointer to actual constant list   *
 *             } LIST;                                               *
 *                                                                   *
 *  Functions which return a list will return a pointer to the       *
 *  above LIST structure.  Area for the result list is allocated     *
 *  at run time using calloc.                                        *
 *                                                                   *
 *********************************************************************
 */
/*
 *  Revision History:
 *  	07-28-94    Ken     Added list_copy function
 *  	 ???         ??	    created
 */

#include <util/ltx_trans_path.h>
#include <stdarg.h>
#include <stdlib.h>
#include "include/ltx_std.h"
#include "include/listlib.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/dseg.h"


/*-h- LIST *list_add ( list1, list2 )  ...............................
 *                                                                   .
 *        LIST *list1                                                .
 *        LIST *list2                                                .
 *                                                                   .
 *  LIST1 + LIST2 :                                                  .
 *  Cancatenates list1 and list2 and returns a pointer to result     .
 *  list.                                                            .
 *                                                                   .
 *....................................................................
 */

EXPORT LIST *list_add (LIST *list1, LIST *list2)
{      

    WORD *l1 ;
    WORD *l2 ;
    WORD *lst ;
    LIST *result ;
    WORD  n ;

/* Allocate area for result. */

    result = ( LIST *)( calloc ( 1, sizeof(LIST)) ) ;
    result->list_len = list1->list_len + list2->list_len ;
    result->listptr = ( WORD *)
                      ( calloc ( result->list_len, sizeof(WORD)) ) ;

/* Set up pointers. */

    l1 = list1->listptr ;
    l2 = list2->listptr ;
    lst = result->listptr ;

/* Build new list. */

    for ( n = list1->list_len ; n ; n-- )
        *lst++ = *l1++ ;

    for ( n = list2->list_len ; n ; n-- )
        *lst++ = *l2++ ;
                    
    return ( result ) ;
}




/*-h- LIST *list_remove ( list1, list2 )   .............................
 *                                                                     .
 *        LIST *list1 ;                                                .
 *        LIST *list2 ;                                                .
 *                                                                     .
 *  LIST1 - LIST2 :                                                    .
 *  Remove any element in list1 which is also an element in list2.     .
 *  Returns a list pointer.                                            .
 *                                                                     .
 *......................................................................
 */
      
EXPORT LIST *list_remove (LIST *list1, LIST *list2)
{

    WORD *l1 ;
    WORD *l2 ;
    WORD *lst ;
    LIST *result ;
    WORD  n, i ;
    BOOL  flag ;            

/* Allocate area for result - use the size of list1 since it's the
 * largest possible size of the result.  */

    result = ( LIST *)( calloc ( 1, sizeof(LIST)) ) ;
    result->listptr = ( WORD *)
                      ( calloc ( list1->list_len, sizeof(WORD)) ) ;
    result->list_len = 0 ;

/* Set up pointers. */

    l1 = list1->listptr ;
    lst = result->listptr ;

/* For each element in list1, check if the element is also in list2.
 * If it isn't, add element into the result list and increment the
 * element counter for the new list. */
                      
    for ( n = list1->list_len ; n ; n--, l1++ )
        {
        l2 = list2->listptr ;

        for ( i = list2->list_len, flag = NO  ; 
              i && ( flag == NO ) ; i-- )
            {
            if ( *l1 == *l2++ )
                flag = YES ;
            }

        if ( flag == NO )
            {
            *lst++ = *l1 ;
            result->list_len++ ;
            }
        }
 
    return ( result ) ;
}


/*-h- BOOL list_equal ( list1, list2 )  ..............................
 *
 *        LIST *list1 ;
 *        LIST *list2 ;
 *                                                                   .
 *  LIST1 == LIST2 :                                                 .
 *  Checks if list1 is equal to list2.  Sizes must be equal and all  .
 *  of the elements must be equal and in the same order.  Returns    .
 *  a boolean.                                                       .
 *                                                                   .
 *....................................................................
 */
              
EXPORT BOOL list_equal (LIST *list1, LIST *list2)
{
    WORD *l1 ;
    WORD *l2 ;
    WORD  n ;

/* Check if sizes are equal. */

    if ( list1->list_len != list2->list_len )
        return ( NO ) ;
    
/* If sizes are equal, check if all elements are equal. */
                    
    l1 = list1->listptr ;
    l2 = list2->listptr ;

    for ( n = list1->list_len ; n ; n-- )
        {
        if ( *l1++ != *l2++ )
            return ( NO ) ;
        }

    return ( YES ) ;
}
            

/*-h- BOOL list_include ( list1, element )  ..........................
 *                                                                   .
 *        LIST *list1                                                .
 *        WORD  element                                              .
 *                                                                   .
 *  n IN LIST :                                                      .
 *  Checks if element is in the list.  Returns a boolean.            .
 *                                                                   .
 *....................................................................
 */

/* EYM EXPORT VOID list_include ( list1, element ) */
       EXPORT BOOL list_include (LIST *list1, WORD  element)
{                
    WORD *lst ;  
    WORD  n ;
                        
    lst = list1->listptr ;

    for ( n = list1->list_len ; n ; n-- )
        {
        if ( element == *lst++ )
            return ( YES ) ;
        }

    return ( NO ) ;
}


/*-h- WORD list_len ( list1 )   ........................................
 *                                                                     .
 *        LIST *list1 ;                                                .
 *                                                                     .
 *  len (LIST) :                                                       .
 *  Returns the size (number of elements) of the list.                 .
 *                                                                     .
 *......................................................................
 */

EXPORT WORD list_len (LIST *list1)
{
    return ( list1->list_len ) ;
}



/*-h- LIST *list_set ( set1 ) ..........................................
 *                                                                     .
 *        T_SET *set1 ;                                                  .
 *                                                                     .
 *  list (SET_TYPE) :                                                       .
 *  Convert a set to a list containing elements of the set in numeric  .
 *  order.  The list is sizes to contain just the number of elements   .
 *  in the set.  The extend flag of the set is ignored.                .
 *                                                                     .
 *  The SET_TYPE structure is defined in /user/ltx21/include/ltx2.h as      .
 *  follows :                                                          .
 *                                                                     .
 *      typedef struct                                                 .
 *          {                                                          .
 *          BOOL    extend ;     Extend flag                           .
 *          COUNT   setlen ;     Set size in bits                      .
 *          WORD    *setptr ;    Pointer to actual constant set        .
 *          } SET_TYPE;                                                     .
 *                                                                     .
 *......................................................................
 */
 
EXPORT LIST *list_set ( T_SET *set1 )
{
    WORD *st ;
    WORD *lst ;
    LIST *result ;
    WORD  n ;
    WORD  mask ;

/* Allocate area for result - use the set size since it's the
 * largest possible size of the result.  */

    result = ( LIST *)( calloc ( 1, sizeof(LIST)) ) ;
    result->listptr = ( WORD *)
                      ( calloc ( set1->setlen, sizeof(WORD)) ) ;
                                             
    result->list_len = 0 ;
                          
/* Set up pointers to start at element 1. */
    
    lst = result->listptr ;                                    
    st = set1->setptr + ( (set1->setlen + 15)/16 ) - 1 ; 
         
/* For each word of the set, start at the lsb and use the mask to
 * check if each bit it set.  If the bit is set, add the 
 * corresponding element number to the list and increment the
 * list element counter.  When all 16 bits in the current word of
 * the set have been checked, decrement the set pointer to the next
 * word in the set. */

    for ( n = 1, mask = 1 ; n <= set1->setlen ; n++, mask<<=1 )
        {
        if ( !mask )
            {
            mask = 1 ;
            st-- ;
            }

        if ( *st & mask )
            {
            *lst++ = n ;
            result->list_len++ ;
            }
        }            

    return ( result ) ;
}
        
/*-h- LIST *list_copy ( list_s, list_d )  ***********************************
 *                                                                          *
 *        LIST *list_s                                                      *
 *        LIST *list_d                                                      *
 *                                                                          *
 *  LIST_D = LIST_S                                                         *
 *                                                                          *
 *  Copies the size of list_s to list_len of list_d, allocates memory       *
 *   sufficient to copy the list from list_s into, and assigns the ptr      *
 *   to that memory to the listptr of list_d.                               *
 *                                                                          *
 ****************************************************************************
 */

EXPORT LIST *list_copy (LIST *list_s, LIST *list_d)
    {      
    WORD *l_s ;
    WORD *l_d ;
    WORD  n ;

/* Allocate area for copy. */

    l_d = ( WORD *)( calloc ( list_s->list_len, sizeof(WORD)) ) ;
    list_d->listptr = l_d;

/* Set up pointers. */

    l_s = list_s->listptr ;

/* Copy the length  */

    list_d->list_len = list_s->list_len;

/* Copy the list. */

    for ( n = list_s->list_len ; n ; n-- )
        *l_d++ = *l_s++ ;

    return (list_d);
    }
