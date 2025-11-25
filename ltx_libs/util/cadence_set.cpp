/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1985, LTX Corporation
 */

/*********************************************************************
 *
 *  REVISION HISTORY:
 *  
 *  05-07-03    jvf     SPR 74551 - fixed ltx_set_union for rfp cal
 *  09-01-99    gjr     Changed set_assign and set_union to get rid of
 *                          dynamic allocations.
 *  10-05-97    gjr     Copied tc_bifs/setfct.c to util/cadence_set.c and
 *                          began porting it so we can have a general purpose
 *                          channel set tool in the TC.  I have ifdef'ed out
 *                          all the code I don't need right now so I can
 *                          continue porting it later.
 *  01-27-92    FLB     Corrected ANSIfication mistakes in set_push and set_min 
 *                          that I missed previously.
 *  01-20-92    FLB     Corrected mistakes made during ANSIfication.
 *  12-04-91    HCM     ANSI Task Force
 *  11-22-91    Wendy   ANSI task force
 *  01-11-91    AMM     Changed all references that set "intp_err" to a
 *                          specific error value, to calling "gen_fault"
 *                          which does some needed cleanup. (per FLB)
 *  06-22-89    ALEX    Corrected "set_list()" to copy temporary results
 *                      backwards to avoid writing over in the case of
 *                      "list_len < set_len". Also replaced "2" with
 *                      "sizeof(WORD)" in same routine.
 *
 *  New routines introduced : 
 *
 *  2.  set_rt_rotate ()        Alex    8/8/88
 *  1.  set_lf_rotate ()        Alex    8/8/88
 *
 *  Existing routines corrected :
 *
 *  6.  set_remove ()           Alex    8/19/88
 *  5.  set_xor ()              Alex    8/17/88 
 *  4.  set_and ()              Alex    8/16/88
 *  3.  set_or ()               Alex    8/15/88
 *  2.  set_left_shift ()       Alex    8/10/88 
 *  1.  set_right_shift ()      Alex    8/10/88
 *
 */
/*********************************************************************
 *                                                                    
 *  cadence_set.c                                                          
 *        
 *  TC Built-In Set Functions :
 *
 *  Cadence Operator     TC Opcode                'C' Function
 *
 *      &              : F_AND_SET                set_and          
 *      |              : F_OR_SET                 set_or           
 *      %              : F_XOR_SET                set_xor          
 *      -              : F_REMOVE_SET             set_remove       
 *      ~              : F_NOT_SET                set_not          
 *      >>             : F_RIGHT_SHIFT_SET        set_right_shift  
 *      <<             : F_LEFT_SHIFT_SET         set_left_shift   
 *      ->             : F_RT_ROTATE_SET          set_rt_rotate    
 *      <-             : F_LFT_ROTATE_SET         set_lf_rotate    
 *      =              : F_EQUALITY_SET           set_equal        
 *      in             : F_INCLUSION_SETELEM      set_element      
 *      <=, >=         : F_INCLUSION_SET          set_subset       
 *      max (set)      : F_MAX_SET                set_max          
 *      min (set)      : F_MIN_SET                set_min          
 *      set (list)     : F_LIST_TO_SET            set_list         
 *      set (word)     : F_WORD_TO_SET            set_word         
 *      set (int)      : F_NUM_TO_SET             set_num          
 *      word (set)     : F_SET_TO_WORD            set_to_word      
 *      unsigned (set) : F_SET_TO_LWORD           set_to_lword     
 *      integer (set)  : F_SET_TO_INTEGER         set_to_lword     
 *      float (set)    : F_SET_TO_FLOAT           bad_bif          
 *      double (set)   : F_SET_TO_DOUBLE          bad_bif          
 *      assign         : F_S_TO_A_SET             set_array_assign 
 *      
 *********************************************************************
 *
 * Set Operators (from the Cadence manual)
 * 
 * The following chart outlines how to use various set operators and
 * functions in set ex- pressions. A discussion of examples follows the
 * chart.
 * 
 *  Operator Example       Result
 *                         A set that is the union (|) of sets a and b,
 *  |        c = a | b     meaning the new set contains all the elements of
 *                         sets a and b.
 * 
 *                         A set that is the intersection (\) of sets a and b,
 *  &        c = a & b     meaning the new set contains those elements common
 *                         to both set a and set b.
 * 
 *  %        c = a % b     A set containing those elements of set a and set b
 *                         that are not common to both (exclusive OR).
 * 
 *                         Shifts set a elements 2 positions to the right (as
 *                         with bit-shift). For example, set[6] : a = [3,6] is
 *  >>       c = a >> 2    100100. An operation a>>2 yields 001001, and now c
 *                         = [1,4]. Note: set a cannot be declared as a
 *                         constant set; shift does not work on constant
 *                         sets.
 * 
 *                         Rotates 3 right-most elements of set a to the
 *                         left-most positions and shifts other elements to
 *  ->       c = a -> 3    the right. For example, set[8] : a = [2,3,7] is
 *                         01000110. An operation a->3 yields 11001000, and
 *                         now c = [4,7,8].
 * 
 *                         Shifts set a elements 2 positions to the left.
 *  <<       c = a << 2    Note: set a cannot be declared as a constant set;
 *                         shift does not work on constant sets.
 * 
 *                         Rotates 3 left-most elements of set a to the
 *  <-       c = a <- 3    right-most positions and shifts other ele- ments to
 *                         the left.
 * 
 *  -        c = a - b     A set containing those elements of set a that are
 *                         not also in set b.
 * 
 *  ~        c = ~ a       A set containing all of those elmts not in set a.
 * 
 *  <>       if a <> b     TRUE if set a is not equal to set b.
 *           then
 * 
 *  <=       bool1= a<=b   TRUE if set a is a subset of set b.
 * 
 *  >=       if a >= b     TRUE if set b is a subset of set a.
 *           then
 * 
 *  in       if x in b     TRUE if x is an element of set b.
 *           then
 * 
 *  maxlen   i = maxlen(a) Integer equal to dimension size of set a.
 * 
 *  set()    c = set(d)    A set containing all of those elements in list d.
 * 
 *                         A set containing those elements that corre- spond
 *                         to the bits of integer e. For example, if e = 22
 *  set()    c = set(e)    (which in binary is 0010110), then the elements of
 *                         the set c corresponds to the 2nd, 3rd, and 5th
 *                         bits; thus c = [2,3,5].
 */

#include <stdio.h>
#include <string.h>
#include "include/strlib.h"
#include "include/cadence_set.h"

#define   SET_SIZE     MASK_EXTEND_BIT 
#define   EXTEND_FLAG  MASK_EXTEND_FLAG
#define   IMMED        0x80000000
/* SET_SIZE is the max element representable */
#define   WORDS_TO_SET_MAX_ELEM(wd)   ( ((wd * BITS(WORD)) > SET_SIZE) ? SET_SIZE : (wd * BITS(WORD)) )
#define   TC_STACK_SET_WORDS(set)     (1 + (( (set).set_size & SET_SIZE )-1)/BITS(WORD) )
#define   TC_STACK_SET_MAX_SIZE(set)  ( (TC_STACK_SET_WORDS (set)) * BITS(WORD) )
#define   LAST_SET_WORD(set)          ( (set).set_data + ( (TC_STACK_SET_WORDS (set)) - 1 ) )
#define   CHAR_LIM     10


/*-h- BOOL ltx_set_is_empty ( TC_STACK_SET set ) 
 * 
 *       set - The input set
 *
 *  Returns TRUE if the set is not extended and empty
 */
BOOL ltx_set_is_empty ( TC_STACK_SET set )
    {
    if ( ! (set.set_size & EXTEND_FLAG) )
        {
        if ( 0 == ltx_chan_next_one ( 0, set ) ) return TRUE;
        }
    return FALSE;
    }

/*-h- WORD ltx_set_words ( TC_STACK_SET set ) ....
 *                                                      .
 *       set - The set input                            .
 *                                                      .
 *  This function gives the number of words in a set.   .
 *.......................................................
 */
WORD ltx_set_words ( TC_STACK_SET set )
    {
    return (WORD) ( TC_STACK_SET_WORDS(set) );
    }


/*-h- BOOL ltx_set_element ( WORD elem, TC_STACK_SET *set ) 
 * 
 *       elem - The element to set
 *       *set - The set to set the element in
 *
 *    This function sets the specified set bit to '1'.  It returns
 *    TRUE if there are no problems, and FALSE if there is.
 *
 *    The progression here is as follows:
 *    if ( the element is higher than the set max size )
 *        if ( the extend bit is set )   return TRUE
 *        else                           return FALSE
 *    else
 *        set pointer to first word of data
 *        set pointer back the number of words for elem
 *        shift 0x01 mask left by ((elem - 1)%16)
 *        set pointer |= mask
 *    return TRUE
 */
BOOL ltx_set_element ( WORD elem, TC_STACK_SET *set )
    {
    WORD *set_ptr = NULL;
    WORD mask     = 0x01;
    
    if ( ( ! set ) || ( ! set->set_data ) || ( elem == 0 ) )
        {
        return FALSE;
        }

    if ( elem > TC_STACK_SET_MAX_SIZE (*set) )
        {
        if ( set->set_size & EXTEND_FLAG )    return TRUE;
        else                                  return FALSE;
        }

    set_ptr  =  LAST_SET_WORD (*set);
    set_ptr  -= (elem - 1)/BITS(WORD);
    mask     =  mask <<  (elem - 1)%BITS(WORD);
    *set_ptr |= mask;

    return TRUE;
    }

/*-h- BOOL ltx_set_assign ( TC_STACK_SET *assigned_to,
 *                                 TC_STACK_SET copied_from ) ...
 *                                                              .
 *       *assigned_to - The set to copy to.                     .
 *       copied_from  - The set to copy from                    .
 *                                                              .
 *  This function copies a set into a new set. It returns       .
 *  false if there is a problem.                                .
 *...............................................................
 */
BOOL ltx_set_assign ( WORD allocated_set_words,
                             TC_STACK_SET *assigned_to, TC_STACK_SET copied_from )
    {
    /*WORD assign_wd;*/
    /*WORD copy_wd;*/
    
    if ( ( ! assigned_to ) || ( ! copied_from.set_data ) ) return FALSE;

    /* The sets must be the same size to copy */
    /*assign_wd = allocated_set_words;*/
    /*copy_wd   = TC_STACK_SET_WORDS( copied_from  );*/
    /*if ( assign_wd != allocated_set_words ) return FALSE;*/

    /* copy the set data */
    memcpy ( assigned_to->set_data, copied_from.set_data,
             allocated_set_words * sizeof (WORD) );

    /* This captures the extend bit as well */
    assigned_to->set_size = copied_from.set_size;
    return TRUE;
    }

/*-h- BOOL ltx_set_union ( TC_STACK_SET *out_set, TC_STACK_SET in_set1,
 *                                TC_STACK_SET in_set2 ) ...............
 *                                                                     .
 *       *out_set - The set that is output                             .
 *       in_set1  - One set that is input                              .
 *       in_set2  - The other set that is input                        .
 *                                                                     .
 *  This function finds the union of two sets.  It returns FALSE if    .
 *  there is a problem.                                                .
 *                                                                     .
 *  The extend bit of the smaller set is used to extend the smaller    .
 *  set to the larger set size and the two sets are OR'ed together.    .
 *  The result set size is the larger set size and the extend bits     .
 *  are OR'ed together.                                                .
 *......................................................................
 */
BOOL ltx_set_union ( WORD allocated_set_words, TC_STACK_SET *out_set,
                            TC_STACK_SET in_set1, TC_STACK_SET in_set2 )
    {
    WORD  size1 ;       /* Set sizes in bits     */
    WORD  size2 ;
    WORD  maxlen;
    WORD  len1  ;       /* Set sizes in words    */
    WORD  len2  ;
    WORD  val1  ;
    WORD  val2  ;
    WORD  from_end;

    if ( ( ! out_set )          || ( ! out_set->set_data ) ||
         ( ! in_set1.set_data ) || ( ! in_set2.set_data  ) )
        {
        return FALSE;
        }

    /* Convert set sizes from bits to words, and point to the right-most word of
     * each set
     */
    size2 = in_set2.set_size;
    len2  = TC_STACK_SET_WORDS( in_set2 );

    size1 = in_set1.set_size;
    len1  = TC_STACK_SET_WORDS( in_set1 );

    if ( len1 > len2 )   maxlen = len1;
    else                 maxlen = len2;

    /* Check the size of set_out, then clear the set */
    if ( maxlen > allocated_set_words ) return FALSE;

    /* If the two sets are of equal size, move the output set pointer at the
     * left-most word of set 1. Then set the output set 
     * size with the extend bits OR'ed together.
     */
    for (from_end = maxlen; from_end; from_end--)
        {
        if (len1 < from_end)
            {
            if (size1 & EXTEND_FLAG) val1 = 0xffff;
            else                     val1 = 0;
            }
        else  val1 = in_set1.set_data[len1 - from_end];

        if (len2 < from_end)
            {
            if (size2 & EXTEND_FLAG) val2 = 0xffff;
            else                     val2 = 0;
            }
        else val2 = in_set2.set_data[len2 - from_end];

        out_set->set_data[maxlen - from_end] = val1 | val2;
        }

    /* Now figure the set size */
    if ( (size1 & MASK_EXTEND_BIT) > (size2 & MASK_EXTEND_BIT) )
        {
        out_set->set_size = size1;
        if (size2 & EXTEND_FLAG) out_set->set_size |= EXTEND_FLAG;
        }
    else
        {
        out_set->set_size = size2;
        if (size1 & EXTEND_FLAG) out_set->set_size |= EXTEND_FLAG;
        }
    
    return TRUE ;
    }	


/*-h- BOOL ltx_isset_element ( TC_STACK_SET *set, INT elem )   .....
 *                                                                 .
 *  x in set  --  SET element inclusion.                           .
 *                                                                 .
 *  Checks if specified element is in the set.  Returns a boolean. .
 *  If the element value is an invalid set element,                .
 *  less than zero or greater than 32,767 (7fff), the extend       .
 *  bit is checked and it's value is returned.                     .
 *..................................................................
 */

BOOL ltx_isset_element ( TC_STACK_SET *set, INT elem )
    {
    WORD       size ;
    FAST WORD  len ;
    FAST WORD  index ;
    FAST WORD  *st ;             

    /* check if valid set element. */
    if (( elem < 0 )
        || ( elem > 0x7fff )
        || ( set == NULL)
        || ( set->set_size == 0)
        || ( set->set_data == NULL))
        {
        return NO;
        }

    /* convert size to words. */
    size = set->set_size;
    len = TC_STACK_SET_WORDS( *set );

    /* Point to last word in set ( lower set elements ) */
    st = set->set_data + len - 1 ;
                                
    /* Find which word in the set contains the element by calculating
     * the negative offset from the beginning of the set.
     */ 
    index = ( elem-1 )/ BITS(WORD) ;

    /* If element within set size, check if bit is set within set.  */
    if ( len >= index + 1 )
        {
        if ( *( st - index ) & ( 1 << ( ( elem-1 ) % BITS(WORD) )) ) return YES;
        else  return NO;
        }                    

    /* If element beyond the set size, check extend bit. */
    return ( size & EXTEND_FLAG ?  YES : NO ) ;
    }

/*-h- TEXT *ltx_settoa ( TEXT *str, WORD limit, TC_STACK_SET in_set ) ...
 *                                                                      .
 *       *str   - The string to output                                  .
 *       limit  - The max number of characters to add to the string     .
 *       in_set - The set to be expressed as a string                   .
 *                                                                      .
 *  This function creates a string representing the set in_set.         .
 *  It returns the address of the string.                               .
 *.......................................................................
 */

TEXT *ltx_settoa ( TEXT *str, WORD limit, TC_STACK_SET in_set )
    {
    INT  start_index    = 0;
    INT  cur_index      = 0;
    TEXT buffer[CHAR_LIM];     /* up to 9 chars in each numeric arg of a set */

    if ( limit < 2 )   return (NULL);  /* Min for "[" to be returned */
    limit --;      /* leave room for the null */
    
    str[0] = '\0';
    strncat_ltx ( str, "[", limit - strlen(str) );
    
    /* loop until we either:
     *     1) reach the end of the set
     *     2) exceed the string length limit
     */
    for ( ; ; )
        {
        /* If the string is at its limit, we're outta here */
        if ( limit  <= strlen ( str ) )    break;
        
        /* Get the start of the increment */
        start_index = ltx_chan_next_one ( cur_index, in_set );
        if ( ! start_index )  /* We are at the end of the run */
            {
            strncat_ltx ( str, "]", limit - strlen(str) );
            break;
            }

        /* Convert the start index to a string, and add it to the output string */
        itoa_ltx ( start_index, buffer, CHAR_LIM );
        strncat_ltx ( str, buffer, limit - strlen(str) );
       
        /* Get the end of the increment, which is the index of the first zero
         * after a bunch of 1's, minus 1
         */
        cur_index = ltx_chan_next_zero ( start_index, in_set ) - 1;

        if ( cur_index == -1 )    /* there are all 1's to the end of the set */
            {
            cur_index = in_set.set_size & SET_SIZE;
            }
            
        if ( cur_index > start_index )   /* There are several bits set in a row */
            {
            strncat_ltx ( str, "..", limit - strlen(str) );

            /* If the extend flag isn't set, or if we are not at the end of the
             * run, add an ending number after the ..
             */
            if ( ( cur_index != ( in_set.set_size & SET_SIZE ) ) ||
                 ( ! ( in_set.set_size & EXTEND_FLAG ) ) )
                {
                itoa_ltx ( cur_index,  buffer, CHAR_LIM );
                }
            else  /* The evil extend bit strikes again ! */
                {
                itoa_ltx ( SET_SIZE,  buffer, CHAR_LIM );
                }
            strncat_ltx ( str, buffer, limit - strlen(str) );
            }

        if ( ltx_chan_next_one ( cur_index, in_set ) ) /* if there is still a bit left */
            {
            strncat_ltx ( str, ",", limit - strlen(str) );
            }
            
        }   /* end for */
    return (str);
    }


/*-h- INT ltx_chan_next_one ( INT cur_index, TC_STACK_SET in_set ) .............
 *                                                                                    .
 *       cur_index - The index to start after                                         .
 *       in_set    - The set to look in                                               .
 *                                                                                    .
 *   This function begins searching in a set at the cur_index+1, and looks for the    .
 *   next occurrence of a 1. To initialize the search, use a value of 0 as the        .
 *   argument.  Returns the index of the next bit whose index is greater than the     .
 *   argument whose value is set to one.  If there are no more bits set to a one, a   .
 *   zero is returned.                                                                .
 *.....................................................................................
 */

INT ltx_chan_next_one ( INT cur_index, TC_STACK_SET in_set )
    {
    INT i;

    if ( cur_index < 0 ) return 0;
    
    for ( i = cur_index + 1; i <= (in_set.set_size & SET_SIZE); i++ )
        {
        if ( ltx_isset_element ( &in_set, i ) )  return ( i );
        }
    return ( 0 );
    }

/*-h- INT ltx_chan_next_zero ( INT cur_index, TC_STACK_SET in_set ) ..............
 *                                                                                      .
 *       cur_index - The index to start after                                           .
 *       in_set    - The set to look in                                                 .
 *                                                                                      .
 *   This function begins searching in a set at the cur_index+1, and looks for the      .
 *   next occurrence of a 0. To initialize the search, use a value of 0 as the          .
 *   argument.  Returns the index of the next bit whose index is greater than the       .
 *   argument whose value is set to zero.  If there are no more bits set to a zero, a   .
 *   zero is returned.                                                                  .
 *.......................................................................................
 */

INT ltx_chan_next_zero ( INT cur_index, TC_STACK_SET in_set )
    {
    INT i;

    if ( cur_index < 0 ) return 0;
    
    for ( i = cur_index + 1; i <= (in_set.set_size & SET_SIZE); i++ )
        {
        if ( ! ltx_isset_element ( &in_set, i ) )  return ( i );
        }
    return ( 0 );
    }

/*-h- BOOL ltx_set_and ( TC_STACK_SET in_set1, TC_STACK_SET in_set2,
 *                        TC_STACK_SET *in_set3 )  ...................
 *                                                                   .
 *  SET1 & SET2 :                                                    .
 *                                                                   .
 *  Set bitwise AND function.  The extend bit of the smaller set is  .
 *  used to extend the smaller set to the larger set size.           .
 *  The set3 variable must be pre-allocated before passing into      .
 *  this routine.                                                    .
 *....................................................................
 */

BOOL ltx_set_and ( TC_STACK_SET in_set1, TC_STACK_SET in_set2,
                           TC_STACK_SET *in_set3 )
    {
    WORD *set1  ;       /* Set pointers             */
    WORD *set2  ;     
    WORD *set3  ;     
    WORD  size1 ;       /* Size of sets in bits     */
    WORD  size2 ;   
    WORD  size3 ;   
    WORD  len1  ;       /* Size of sets in words    */
    WORD  len2  ;      
    WORD  len3  ;      
    WORD  n     ;       /* Looping variable         */
    WORD  max_size;
    
   /* Convert sizes from bits to words, and
    * point to the right-most word of each set.
    */
    size1 = in_set1.set_size & SET_SIZE ;
    len1  = TC_STACK_SET_WORDS( in_set1 );
    set1  = &in_set1.set_data[len1 - 1] ;
                             
    size2 = in_set2.set_size & SET_SIZE;
    len2  = TC_STACK_SET_WORDS( in_set2 );
    set2  = &in_set2.set_data[len2 - 1] ;

    size3 = in_set3->set_size & SET_SIZE;
    len3  = TC_STACK_SET_WORDS( *in_set3 );
    set3  = &in_set3->set_data[len3 - 1] ;

    /* Make sure set 3 is clear */
    memset(in_set3->set_data, 0, len3 * sizeof(WORD));
    in_set3->set_size = in_set3->set_size & SET_SIZE;

    /* If both extend bits are set, then set the extend bit of the third set */
    if (( in_set1.set_size & EXTEND_FLAG ) && ( in_set2.set_size & EXTEND_FLAG ))
        {
        in_set3->set_size |= EXTEND_FLAG;
        }
    
    /* Check to make sure that set 3 can hold the intersection of 1 and 2 */
    if ( size1 > size2 ) max_size = size1;
    else                 max_size = size2;

    if ( size3 < max_size )  return FALSE;

    /* Carry out the intersection */
    for ( n = 1; n <= max_size; n++ )
        {
        if ( ltx_isset_element ( &in_set1, n )  &&
             ltx_isset_element ( &in_set2, n ) )
            {
            if ( ! ltx_set_element ( n, in_set3 ) )
                {
                /* If there is a problem */
                return FALSE;
                }
            }
        }
    return TRUE ;
    }	

#ifdef CADENCE_SET_FILE_TOTALLY_CONVERTED
/*-h- BOOL util_set_xor ( TC_STACK_SET in_set1, TC_STACK_SET in_set2,
 *                        TC_STACK_SET *in_set3 )  ...................
 *                                                                   .
 *  SET1 % SET2 :                                                    .
 *                                                                   .
 *  Set bitwise XOR function.  The extend bit of the smaller set is  .
 *  used to extend the smaller set to the larger set size. The same  .
 *  operation is performed on the extend bits. Returns a set.        .
 *....................................................................
 */

BOOL util_set_xor ( TC_STACK_SET in_set1, TC_STACK_SET in_set2,
                           TC_STACK_SET *in_set3 )
    {

    FAST WORD *set1  ;       /* Set pointers             */
    FAST WORD *set2  ;
    FAST WORD *set3  ;
         WORD  size1 ;       /* Size of sets in bits     */
         WORD  size2 ;
	 WORD  size3 ;
    FAST WORD  len1  ;       /* Size of sets in words    */
    FAST WORD  len2  ;
    FAST WORD  len3  ;
    FAST WORD  n     ;       /* Looping variable         */
         WORD  mask  ;

   /* Convert sizes from bits to words, and
    * point to the right-most word of each set.
    */
    size1 = in_set1.set_size & SET_SIZE ;
    len1  = TC_STACK_SET_WORDS( in_set1 );
    set1  = &in_set1.set_data[len1 - 1] ;
                             
    size2 = in_set2.set_size & SET_SIZE;
    len2  = TC_STACK_SET_WORDS( in_set2 );
    set2  = &in_set2.set_data[len2 - 1] ;

    size3 = in_set3->set_size & SET_SIZE;
    len3  = TC_STACK_SET_WORDS( *in_set3 );
    set3  = &in_set3->set_data[len3 - 1] ;

    /* Make sure set 3 is clear */
    memset(in_set3->set_data, 0, len3 * sizeof(WORD));
    in_set3->set_size = in_set3->set_size & SET_SIZE;

    /* If either extend bit is set, then set the extend bit of the third set */
    if (( in_set1.set_size & EXTEND_FLAG ) || ( in_set2.set_size & EXTEND_FLAG ))
        in_set3->set_size |= EXTEND_FLAG;
    
    /* Check to make sure that set 3 can hold the exclusive or of 1 and 2 */
    if ( ( size1 > size3 ) ||
         ( size2 > size3 ) )
        {
        return FALSE;
        }
    
    /* If the two sets are of equal size, move the output set pointer at the
     * left-most word of set 1. 
     */
    if ( len1 == len2 )    
        {
        for ( n = len1 ; n ; n--, set3--, set1--, set2-- )
            {
            *set3 = *set1 ^ *set2 ;
            }
        }

    /*  If set 1 is smaller than set 2, move the output set pointer up by the size
     *  of set 2, write the contents of the output set by set 1 XOR'ed with the equal
     *  size lower-most-part of set 2.  Then, if an extend flag is set on set 1, set
     *  the rest of the output set equal to set 2.
     */ 
    else if ( len1 < len2 )
        {
        for ( n = len1 ; n ; n--, set3--, set1--, set2-- )
            {
            *set3 = *set1 ^ *set2 ;
            }
        
        if ( in_set1.set_size & EXTEND_FLAG )
            {
            for ( n = len2 - len1, mask  = 0xffff; n; n--, set3--, set2-- )
	        {
		*set3 = mask ^ (*set2);
		}
	    }
	else
	    {
	    for ( n = len2 - len1 ; n ; n-- )
                {
                *set3-- = *set2-- ;
                }
            }
        }

    /*  If set 2 is smaller than set 1, move the output set pointer up by the size
     *  of set 1, write the contents of the output set by set 2 XOR'ed with the equal
     *  size lower-most-part of set 1.  Then, if an extend flag is set on set 2, set
     *  the rest of the output set equal to set 1.
     */ 
    else        
        {
        for ( n = len2 ; n ; n--, set3--, set1--, set2-- )
            {
            *set3 = *set1 ^ *set2 ;
            }
        if ( in_set2.set_size & EXTEND_FLAG )
            {
            for ( n = len1 - len2, mask = 0xffff; n; n--, set3--, set1-- )
	        {
		*set3 = mask ^ (*set1);
		}
	    }
	else
	    {
	    for ( n = len1 - len2 ; n ; n-- )
                {
                *set3-- = *set1-- ;
                }
            }
        }

    return TRUE ;
    }	

/*-h- BOOL util_set_equal ( TC_STACK_SET in_set1, TC_STACK_SET in_set2)
 *                                                                   .
 *  set1 == set2  --  SET equality.                                  .
 *                                                                   .
 *  Check if set1 and set2 are equal.  The smaller set is extended   .
 *  using its extend bit to the larger set size.  The extend bits    .
 *  are not compared.  Returns a boolean.                            .
 *.................................................................... 
 */

BOOL util_set_equal ( TC_STACK_SET in_set1, TC_STACK_SET in_set2 )
    {

    FAST WORD *set1 ;
    FAST WORD *set2 ;
         WORD  size1 ;
         WORD  size2 ;
    FAST WORD  len1 ;
    FAST WORD  len2 ;
    FAST WORD  n ;

    /* Convert sizes from bits to words, and
       point to the right most word of each set.
     */ 
    size1 = in_set1.set_size & SET_SIZE;
    len1  = TC_STACK_SET_WORDS( in_set1 );
    set1  = &in_set1.set_data[len1 - 1];
    
    size2 = in_set2.set_size & SET_SIZE;
    len2  = TC_STACK_SET_WORDS( in_set2 );
    set2  = &in_set2.set_data[len2 - 1];

/*  len1 == len2  */

    if ( len1 == len2 )      
        {
        for ( n = len1 ; n ; n--, set1--, set2-- )
            {
            if ( (*set1) != (*set2) )
	        {
	        return FALSE;
		}
	    }
        }
                             
/*  len1 < len2  */

    else if ( len1 < len2 )  
        {
        for ( n = len1 ; n ; n--, set1--, set2-- )
            {
            if ( (*set1) != (*set2) )
	        {
	        return FALSE;
	        }
	    }
        if ( in_set1.set_size & EXTEND_FLAG )
	    {
            for ( n = len2 - len1 ; n ; n--, set1-- )
                {
                if ( (*set2) != 0 )
                    return FALSE;
                }
	    }
	}
                             
/*  len1 > len2  */

    else                      
        {
        for ( n = len2 ; n ; n--, set1--, set2-- )
            {
            if ( (*set1) != (*set2) )
                return FALSE;
            }
        if ( in_set2.set_size & EXTEND_FLAG )
	    {
            for ( n = len1 - len2 ; n ; n--, set1-- )
                {
                if ( (*set1) != 0 )
                    return FALSE;
                }
	    }
        }

	return TRUE;
}

/*-h- BOOL util_set_remove ( TC_STACK_SET in_set1, TC_STACK_SET in_set2,
 *                           TC_STACK_SET *in_set3 )   ...............
 *                                                                   .
 *  set1 - set2  ---  SET remove.                                    .
 *                                                                   .
 *  The elements of set2 that belong to set1 are removed from set1   .
 *  i.e. ( set1 & (~set2 ) ). The smaller set is extended to the     .     
 *  larger set size using its extend bit. The same operation is done .       
 *  on the extend bits. Returns a set.                               .                        
 *....................................................................
 */
           
BOOL util_set_remove ( TC_STACK_SET in_set1, TC_STACK_SET in_set2,
			      TC_STACK_SET *in_set3 )
    {

    FAST WORD *set1  ;       /* Set pointers             */
    FAST WORD *set2  ;
    FAST WORD *set3  ;
         WORD  size1 ;       /* Size of sets in bits     */
         WORD  size2 ;
	 WORD  size3 ;
    FAST WORD  len1  ;       /* Size of sets in words    */
    FAST WORD  len2  ;
    FAST WORD  len3  ;
    FAST WORD  n     ;       /* Looping variable         */

/*  Convert sizes from bits to words, and
 *  point to the right-most word of each set.
 */
    size1 = in_set1.set_size & SET_SIZE ;
    len1  = TC_STACK_SET_WORDS( in_set1 );
    set1  = &in_set1.set_data[len1 - 1] ;
                             
    size2 = in_set2.set_size & SET_SIZE;
    len2  = TC_STACK_SET_WORDS( in_set2 );
    set2  = &in_set2.set_data[len2 - 1] ;

    size3 = in_set3->set_size & SET_SIZE;
    len3  = TC_STACK_SET_WORDS( *in_set3 );
    set3  = &in_set3->set_data[len3 - 1] ;

    /* Make sure set 3 is clear */
    memset(in_set3->set_data, 0, len3 * sizeof(WORD));
    in_set3->set_size = in_set3->set_size & SET_SIZE;

    /* If either extend bit is set, then set the extend bit of the third set */
    if (( in_set1.set_size & EXTEND_FLAG ) || ( in_set2.set_size & EXTEND_FLAG ))
        in_set3->set_size |= EXTEND_FLAG;
    
    /* Check to make sure that set 3 can hold the removal of set2 from set1 */
    if ( ( size1 > size3 ) ||
         ( size2 > size3 ) )
        {
        return FALSE;
        }

/*  If the two sets are of same size, replace set 1 by set 1 AND'ed
 *  with the complement of set 2. 
 */

    if ( len1 == len2 )     
        {
        for ( n = len1 ; n ; n--, set3--, set1--, set2-- )
	    {
	    *set3 = ( *set1 ) & (~( *set2 ));
	    }
        }                   

/*  If set 1 is smaller than set 2, replace set 1 by set 1 AND'ed with
 *  the comlement of the lower-most part of set 2 of size equal to that
 *  of set 1, and either fill the rest of the space with the comlement 
 *  of the rest of set 2 or with 0's, depending on whether the extend
 *  bit of set 1 is 1 or 0.  
 */
    
    else if ( len1 < len2 )  
        {
        for ( n = len1 ; n ; n--, set3--, set1--, set2-- )
	    {
	    *set3 = ( *set1 ) & (~( *set2));
            }          
        if ( in_set1.set_size & EXTEND_FLAG ) 
            {
            for ( n = len2 - len1 ; n ; n-- )
	        {
	        *set3-- = ~( *set2-- ) ;
		}
            }
        else
            {
            for ( n = len2 - len1 ; n ; n-- )
	        {
	        *set3-- = 0 ;
		}
            }
        }
                                            
/*  If set 2 is smaller than set 1, replace the lower-most part of set 1,
 *  of size equal to that of set 2, by itself AND'ed with the comlement 
 *  of set 2, and fill the rest of the space with 0's if the extend bit   
 *  of set 2 is 1, otherwise leave on the stack the rest of set 1.  
 */

    else                                    
        {
        for ( n = len2 ; n ; n--, set3--, set1--, set2-- )
	    {
	    *set3 = ( *set1 ) & (~( *set2 ));
	    }
        if ( in_set2.set_size & EXTEND_FLAG )
            {
            for ( n = len1 - len2 ; n ; n-- )
	        {
	        *set3-- = 0 ;
		}
            } 
        else
	    {
	    for ( n = len1 - len2 ; n ; n-- )
	        {
		*set3-- = *set1--;
		}
	    }
	}

	return TRUE;                                      
}

/*-h- BOOL util_set_not ( TC_STACK_SET in_set1, TC_STACK_SET *in_set2 )
 *                                                                  .
 *  ~set --  SET complement.                                        .
 *                                                                  .
 *  Complements set and its extend bit.  Returns a set              .
 *...................................................................
 */
		                                                        
BOOL util_set_not ( TC_STACK_SET in_set1, TC_STACK_SET *in_set2 )
    {

    FAST WORD *set1  ;      /* Pointer to set */
    FAST WORD *set2  ;
         WORD  size1 ;      /* Set size in bits */
         WORD  size2 ;
    FAST WORD  len1  ;      /* Set size in words */
    FAST WORD  len2  ;
    FAST WORD  n     ;    

    size1 = in_set1.set_size & SET_SIZE;
    len1  = TC_STACK_SET_WORDS( in_set1 );
    set1  = &in_set1.set_data[len1 - 1];

    size2 = in_set2->set_size & SET_SIZE;
    len2  = TC_STACK_SET_WORDS( *in_set2 );
    set2  = &in_set2->set_data[len2 - 1];

    /* Make sure set 2 is clear */
    memset(in_set2->set_data, 0, len2 * sizeof(WORD));
    in_set2->set_size = in_set2->set_size & SET_SIZE;

    /* Check to make sure that set2 can hold the complement of set1 */
    if ( size1 > size2 )
        {
        return FALSE;
        }

    for ( n = len1 ; n ; n-- , set2--, set1-- )
        *set2 = ~( *set1 ) ;                       

    in_set2->set_size = in_set1.set_size ^ EXTEND_FLAG;

    return TRUE;
}

/*-h- BOOL util_set_right_shift ( TC_STACK_SET in_set1, TC_STACK_SET *in_set2, INT ct )
 *                                                                   .
 *  set >> x  --  SET right shift.                                   .
 *                                                                   .
 *  Set is shifted to right by specified number of bits and filled   .
 *  with its extend bit.                                             .
 *  If x < 0, intp_err is set and shifting is not done.              .
 *  Returns a set.                                                   .
 *....................................................................
 */

BOOL util_set_right_shift ( TC_STACK_SET in_set1, TC_STACK_SET *in_set2, INT ct )
    {

    FAST WORD  *set1;       /* Set pointers */
    FAST WORD  *set2;
         WORD  size1;       /* Set sizes in bits */
	 WORD  size2;
    FAST WORD  len1 ;       /* Set sizes in words */
    FAST WORD  len2 ;
         WORD  words;       /* Number of words to shift */
         WORD  bits ;       /* Number of bits left over to shift */
    FAST WORD  n    ;
    FAST WORD  mask ;
    LWORD      temp ;       /* Used to shift the leftover bits */

/*  Convert sizes from bits to words, and
 *  point to the left-most word of each set.
 */
    size1 = in_set1.set_size & SET_SIZE;
    len1  = TC_STACK_SET_WORDS( in_set1 );
    set1  = &in_set1.set_data[0];
    
    size2 = in_set2->set_size & SET_SIZE;
    len2  = TC_STACK_SET_WORDS( *in_set2 );
    set2  = &in_set2->set_data[0];

    /* Make sure set 2 is clear */
    memset(in_set2->set_data, 0, len2 * sizeof(WORD));
    in_set2->set_size = in_set2->set_size & SET_SIZE;

    /* Check to make sure that set2 can hold the shift of set1 */
    if ( size1 > size2 )
        {
        return FALSE;
        }

    /* If first's extend bit is set, then set the extend bit of the second set */
    if ( in_set1.set_size & EXTEND_FLAG )
        in_set2->set_size |= EXTEND_FLAG;

/* If number of bits to shift is negative, get out. 
 * If zero do nothing. */

    if ( ct < 0 )
        { 
        return FALSE;
        }
    else if ( ct == 0 )
        {
	set2 += ( len2 - len1 );
	
        for ( n = len1; n; n--, set1++, set2++ )
	    {
	    *set2 = *set1;
	    }
	  return TRUE;
        }

/* If set is empty, do nothing and exit. */

    if ( size1  == 0 )
        {
	return TRUE;
        }

/* If all bits shifted out, shift in extend bit. */

    if ( ct >= size1 )
        {
        mask = ( in_set2->set_size & EXTEND_FLAG ?  0xffff : 0 ) ;

        for ( n = len1; n; n--, set1++ )
	    {
	    *set2 = mask ;
	    }
        }
                     
/* Calculate number of words to shift and the bits left over and
 * move by words.  */

    else
        {
        words = ct / 16 ;                  
        bits = ct % 16 ;

	set2 += ( words + len2 - len1 ) ;
	
        for ( n = len1 - words ; n ; n--, set1++, set2++ )
	    {
            *set2 = *set1 ;
	    }

/* Fill upper words shifted out with the extend bit. */

        if ( words )
            {
            mask = ( in_set2->set_size & EXTEND_FLAG ?  0xffff : 0 ) ;

            set2  = &in_set2->set_data[0];
	    
            for ( n = words ; n ; n--, set2++ )
	        {
                *set2 = mask ;
		}

            set2  = &in_set2->set_data[len2 - 1];
	    } 

/* Shift set by left over bits. */
	
	if ( bits )
	    {
	    for ( n = ( len1 - words ); n > 0; n--, set2-- )
	        {
                temp = alignGetLong((set2 - 1)) >> bits;
		*set2 = (WORD)( temp & 0xffff );
		}
	    
/* If the extend bit is set, fill in the bits beyond the last
 * bit of the set with one.  */                
	    
           if ( in_set2->set_size & EXTEND_FLAG ) 
                {
                mask = in_set2->set_size % 16 ;
                if ( mask == 0 )
		    {
                    mask = 16 ;
		    }
                if ( mask <= bits )
                    {
                    *set2-- = 0xffff ;
                    *set2 |= ( 0xffff << ( 16 + mask - bits )) ;
                    }
                else
                    *set2 = (*set2 >> bits) | 0xffff << (mask - bits) ;
		}
            else
                *set2 >>= bits ;
            }
        }    
    return TRUE;
}

/*-h- BOOL util_set_left_shift ( TC_STACK_SET in_set1, TC_STACK_SET *in_set2, INT ct )
 *                                                                   .
 *  set << x  --  SET left shift.                                    .
 *                                                                   .
 *  Shift set by specified number of bits to the left.               .
 *  Zeros are shifted in from the right.                             .
 *  If x < 0, shifting is not done.  Returns a set.                  .
 *....................................................................
 */

BOOL util_set_left_shift ( TC_STACK_SET in_set1, TC_STACK_SET *in_set2, INT ct )
    {

    FAST WORD  *set1;       /* Set pointers */
    FAST WORD  *set2;
         WORD  size1;       /* Set size in bits */
	 WORD  size2;
    FAST WORD  len1 ;       /* Set size in words */
    FAST WORD  len2 ;
         WORD  words;       /* Number of words to shift */
         WORD  bits ;       /* Number of bits left over to shift */
    FAST WORD  n    ;
    FAST WORD  mask ;
    LWORD      temp ;       /* Used to shift the leftover bits */

/*  Convert sizes from bits to words, and
 *  point to the right-most word of each set.
 */
    size1 = in_set1.set_size & SET_SIZE;
    len1  = TC_STACK_SET_WORDS( in_set1 );
    set1  = &in_set1.set_data[len1 - 1];
    
    size2 = in_set2->set_size & SET_SIZE;
    len2  = TC_STACK_SET_WORDS( *in_set2 );
    set2  = &in_set2->set_data[len2 - 1];

    /* Make sure set 2 is clear */
    memset(in_set2->set_data, 0, len2 * sizeof(WORD));
    in_set2->set_size = in_set2->set_size & SET_SIZE;

    /* Check to make sure that set2 can hold the shift of set1 */
    if ( size1 > size2 )
        {
        return FALSE;
        }

    /* If first's extend bit is set, then set the extend bit of the second set */
    if ( in_set1.set_size & EXTEND_FLAG )
        in_set2->set_size |= EXTEND_FLAG;

/* If number of bits to shift is negative, get out. 
 * If zero do nothing. */

    if ( ct < 0 )
        { 
        return FALSE;
        }
    else if ( ct == 0 )
        {
        for ( n = len1; n; n--, set1--, set2-- )
	    {
	    *set2 = *set1;
	    }
	  return TRUE;
        }

/* If set is empty, do nothing and exit. */

    if ( size1  == 0 )
        {
	return TRUE;
        }

/* If all bits shifted out, shift in zeros. */

    if ( ct >= size1 )
        {
        for ( n = len1 ; n ; n--, set2-- )
	    {
	    *set2 = 0 ;
	    }
        }
                     
/* Calculate number of words to shift and the bits
 * left over and move by words.  */

    else
        {
        words = ct / 16 ;                  
        bits = ct % 16 ;

	set2 -= words ;
	
        for ( n = len1 - words ; n ; n-- )
	    {
            *set2-- = *set1-- ;
	    }
        set2  = &in_set2->set_data[len2 - 1];

/* Fill upper words shifted out with zeros. */

        if ( words )
            {
            for ( n = words ; n ; n--, set2-- )
	        {
                *set2 = 0 ;
		}

            set2  = &in_set2->set_data[len2 - 1];
	    } 

/* Shift set by left over bits. */
	
	if ( bits )
	    {
            set2  = &in_set2->set_data[len2 - len1];
	    
	    for ( n = ( len1 - words - 1 ); n > 0; n--, set2++ )
	        {
                temp = alignGetLong( set2 ) << bits ;
		temp >>= 16 ;
		*set2 = (WORD)( temp & 0xffff );
		}
	    
	    *set2 <<= bits ;
	    }
	  
/* Clean up bits beyond the size of the set. */

        mask = ( size1 % 16 );

        if ( mask )
            {
            set2 -= len1 ;    /* point to left most word */

            if ( in_set2->set_size & EXTEND_FLAG )
                *set2 |= 0xffff << mask ;
            else
                *set2 &= 0xffff >> ( 16 - mask ) ;
	    }
	}
    return TRUE;
}
	 

/*-h- VOID set_rt_rotate ()  ........................................
 *                                                                  . 
 *  set -> x  --  SET right rotate.                                 .
 *                                                                  .
 *  Set is rotated to right by specified number of bits, and extra  .
 *  bits not in set are filled with the extend bit.                 .
 *  If x < 0, intp_err is set and rotation is not done.             .
 *  Returns a set and its size on the stack.                        .
 *                                                                  .
 *...................................................................
 */                                                                 

VOID util_set_rt_rotate ( VOID )
    {

         INT   ct        ;     /* Number of bits to rotate by */
         WORD  size      ;     /* Set size in bits, with extend bit */
         WORD  test_size ;     /* Set size in bits, without extend bit */
    FAST WORD  len       ;     /* Set size in words */
    FAST WORD *to        ;     /* Set pointers */
    FAST WORD *st        ;
         WORD  words     ;     /* Number of whole words to rotate by */
         WORD  bits      ;     /* Number of bits left over to rotate by */
         WORD  bits_left ;     /* Number of bits in upper most word of set */
         WORD  void_bits ;     /* Number of bits beyond actual set */
    FAST WORD  n         ;     /* Looping variable */
    FAST WORD  mask      ;     /* Zero or non-zero variable according 
                                * to Extend bit */

/* Pop off number of bits to rotate. If negative, signal error and
 * get out. If zero, do nothing.
 */

    ct = pop_int () ;          

    if ( ct < 0 )
        { 
        gen_fault( MATH_BAD_SET_RNG, NO ) ;
        return ;
        } 
    else
        {
        if ( ct == 0 )
            return ;
        }

/* Pop off set size. If set is empty push size on stack and get out, 
 * else convert from bits to words and point at upper most word of 
 * set (i.e. top of the stack).
 */

    size = pop_word () ;
    test_size = size & SET_SIZE ;

    if ( test_size == 0 )
        {
        push_word ( size ) ;
        return ;
        }
    len = ( test_size + 15 ) / 16 ; 
    mask = size & EXTEND_FLAG ;
    st = tos.wptr ;                  
                                         
/* Reduce number of bits to rotate by, by multiples of set size, and  
 * calculate number of whole words and number of extra bits to
 * rotate by.
 */
    
    ct = ct % size ;
    words = ct / 16 ;
    bits = ct % 16 ;

/* Calculate number of bits in upper most word which are in set and
 * number of bits which are not. 
 */

    bits_left = size % 16 ;
    void_bits = 16 - bits_left ;

/* Set up pointers to rotate by whole words (i.e. save lower part of
 * set temporarily above `top of the stack', and then move the set
 * down).
 */

    if ( words )
        {
        to = st - 1 ;
        st += ( len - 1 ) ;

        for ( n = words ; n ; n-- )
            *to-- = *st-- ;

        to += ( words + len ) ;

        for ( n = len ; n ; n-- )
            *to-- = *st-- ;

/* If set size not on word boundary then shift upper part by `void_
 * bits'.
 */

        if ( bits_left )
            {
            st += ( 2 * words ) + 1 ;
            *st = (WORD)( (alignGetLong((st - 1)) >> void_bits ) & 
                    ( 0xffff << bits_left ) ) |
                  ( *st & ( 0xffff >> void_bits ) ) ;
            st-- ;

            for ( n = words - 1 ; n ; n--, st-- )
                *st = (WORD)(alignGetLong((st - 1)) >> void_bits ) ;

            *st >>= void_bits ;
            }
        } 

/* If the size of the set is multiple of 16, make `bits_left' 16
 * and `void_bits' 0.
 */ 

    if ( bits_left == 0 )
        {
        bits_left = 16 ;
        void_bits = 0  ;
        }

/* If bits to rotate, shift the set, keeping the lower bits in a
 * temporary location above `top of the stack' and then shift them 
 * in from the left. 
 */              

    if ( bits )
        { 
        st = tos.wptr ;
        to = st - 1 ;

        if ( len > 1 )
            {
            st += ( len - 1 ) ;
            *to = *st ;

            for ( n = len - 1 ; n ; n--, st-- )
                *st = (WORD)(alignGetLong((st - 1)) >> bits ) ;
                   
            }
        else
            *to = *st ;

        if ( bits_left >= bits )
            {
            *st = ( *st >> bits ) | 
                  ( *to << ( bits_left - bits ) ) ;
            }
        else 
            {
            *st++ = ( *to >> ( bits - bits_left ) ) ;
            *st = ( *to << ( 16 - ( bits - bits_left ) ) ) |
                  ( *st & ( 0xffff >> ( bits - bits_left ) ) ) ;
            }
        }
                                  
/* Set or clear the upper bits beyond the set size according to the
 * extend bit of the set. 
 */ 

    st = tos.wptr ;

    if ( mask )
        *st |= 0xffff << bits_left ;
    else
        *st &= 0xffff >> void_bits ;

    push_word( size ) ; 
    return ;
}


 
/*-h- VOID set_lf_rotate ()  ........................................
 *                                                                  .
 *  set <- x  --  SET left rotate.                                  .
 *                                                                  .             .
 *  Set is rotated to left by specified number of bits, and extra   .
 *  bits not in set are filled with the extend bit.                 .
 *  If x < 0, intp_err is set and rotation is not done.             .
 *  Returns a set and its size on the stack.                        .
 *                                                                  .
 *...................................................................
 */

VOID util_set_lf_rotate ( VOID )
    {

         INT   ct        ;     /* Number of bits to rotate by */
         WORD  size      ;     /* Set size in bits, with extend bit */
         WORD  test_size ;     /* Set size in bits, without extend bit */
    FAST WORD  len       ;     /* Set size in words */
    FAST WORD *to        ;     /* Set pointers */
    FAST WORD *st        ;
         WORD  words     ;     /* Number of whole words to rotate by */
         WORD  bits      ;     /* Number of bits left over to rotate by */
         WORD  bits_left ;     /* Number of bits in upper most word of set */
         WORD  void_bits ;     /* Number of bits beyond actual set */
    FAST WORD  n         ;     /* Looping variable */
    FAST WORD  mask      ;     /* Zero or non-zero variable according 
                                * to Extend bit */

/* Pop off number of bits to rotate. If negative, signal error and
 * get out. If zero, do nothing.
 */

    ct = pop_int () ;          

    if ( ct < 0 )
        { 
        gen_fault( MATH_BAD_SET_RNG, NO ) ;
        return ;
        }
    else
        {
        if ( ct == 0 )
            return ;
        }

/* Pop off set size. If set is empty push size on stack and get out, 
 * else convert from bits to words and point at upper most word of 
 * set (i.e. top of the stack).
 */

    size = pop_word () ;
    test_size = size & SET_SIZE ;   

    if ( test_size == 0 )
        {
        push_word (size ) ;
        return ;
        }

    len = ( test_size + 15 ) / 16 ; 
    mask = size & EXTEND_FLAG ;
    st = tos.wptr ;                  
                                         
/* Reduce number of bits to rotate by, by multiples of set size, and  
 * calculate number of whole words and number of extra bits to
 * rotate by.
 */
    
    ct = ct % size ;
    words = ct / 16 ;
    bits = ct % 16 ;

/* Calculate number of bits in upper most word which are in set and
 * number of bits which are not. 
 */

    bits_left = size % 16 ;
    void_bits = 16 - bits_left ;

/* Set up pointers to rotate by whole words (i.e. move the whole set
 * temporarily `words' above `top of the stack', and then move the 
 * part which is above `top of the stack' down).
 */

    if ( words )
        {
        to = st - words ;

        for ( n = len ; n ; n-- )
            *to++ = *st++ ;

        st = tos.wptr - words ;

        for ( n = words ; n ; n-- )
            *to++ = *st++ ; 

/* If set size not on word boundary then shift lower part by `void_
 * bits'.
 */

        if ( bits_left )
            {
            st += ( len - words ) ;

            for ( n = words - 1 ; n ; n--, st++ )
                *st = (WORD)( alignGetLong(st) >> bits_left ) ;

            *st = ( *st << void_bits ) | ( *tos.wptr >> bits_left ) ;
            }
        }

/* If the size of the set is multiple of 16, make `bits_left' 16
 * and `void_bits' 0.
 */ 

    if ( bits_left == 0 )
        {
        bits_left = 16 ;
        void_bits = 0  ;
        }

/* If bits to rotate, save bits from upper most word temporarily above
 * `top of the stack', shift everything to the left by `bits' and
 * and place the saved bits at the lower most part of set.
 */

    to = st = tos.wptr ;

    if ( bits )
        {
        *( st - 1 ) = (WORD)( alignGetLong(st) >> ( 16 - bits + bits_left ) ) ;

        for ( n = len - 1 ; n ; n--, st++ )
            *st = (WORD)( alignGetLong(st) >> ( 16 - bits ) ) ;

        *st = ( *st << bits ) | 
              ( *( to - 1 ) & ( 0xffff >> ( 16 - bits ) ) ) ;
        }
                                  
/* Set or clear the upper bits beyond the set size according to the
 * extend bit of the set. 
 */
          
    if ( mask )
        *to |= 0xffff << bits_left ;
    else
        *to &= 0xffff >> void_bits ;

    push_word( size ) ; 
    return ;
}

/*-h- VOID set_max ()  ................................................
 *
 *  Pops a set off the stack and returns the largest set element.
 *  Returns an integer on the stack.  Returns zero if set is empty.
 *.....................................................................
 */

VOID util_set_max ( VOID )
    {

    FAST WORD  size ;
    FAST WORD  len ;
    FAST WORD  mask ;
    FAST BYTE *set_ptr ;
    COUNT      bits ;

/* Pop off the set size in bits off the stack, convert to byte length
 * and pop off the set.
 */
    size    = pop_word () & SET_SIZE ;
    len     = 2 * (WORD)(( size + 15 )/16 );
    set_ptr = tos.bptr ;
    tos.uns += len ;
/*
 * Calculate the starting mask.
 */           
    /* Calculate how many bits outside the last word boundary. */
    bits = size % 16 ;

    /* If on word boundary, start with full byte. */
    if ( !bits )
        {
        mask = 0x80 ;
        bits = 8 ;
        }
    /* If less than 8 bits then skip past the first byte. */
    else if ( bits <= 8 )
        {
        len-- ;
        set_ptr++ ;
        mask = 1 << ( bits - 1 ) ;
        }
    /* If more than 8 bits, start with the first byte. */
    else 
        {
        bits -= 8 ;
        mask  = 1 << ( bits - 1 ) ;
        }
/*                                           
 * Start from the left-most bit of the set (last element) and look
 * for the first bit set.  Return zero if none found.
 */
    for ( ; len ; len--, set_ptr++, mask = 0x80, bits = 8 )
        {
        /* For each byte, check if any bits set. */
        if ( *set_ptr )
            {
            /* Look for the first bit set. */
            for ( ; mask ; mask >>= 1, size-- )
                {
                if ( *set_ptr & mask )
                    {
                    push_int ( size ) ;
                    return ;
                    }
                }
            }
        /* Skip over the byte if no bits set. */
        else
            size -= bits ;
        }
    push_int ( 0 ) ;   /* empty set */
    return ;
}


/*-h- VOID set_min ()  ................................................
 *
 *  Pops a set off the stack and returns the smallest set element.
 *  Returns an integer on the stack.  Returns zero if set is empty.
 *.....................................................................
 */

VOID util_set_min ( VOID )
    {

    FAST WORD  size ;
    WORD       len ;
    FAST WORD  mask ;
    FAST BYTE *set_ptr ;
    FAST COUNT bit ;

/* Pop off the set size in bits off the stack, convert to byte length
 * and pop off the set.
 */
    size    = pop_word () & SET_SIZE ;
    len     = 2 * (WORD)(( size + 15 )/16 );
    set_ptr = tos.bptr + len - 1 ;
    tos.uns += len ;
/*
 * Start from the right most bit (element 1) and look for the first
 * bit set.  Return zero if none found.
 */
    for ( bit = 1 ; len ; len--, set_ptr-- )
        {
        /* Check if any bits set in the byte. */
        if ( *set_ptr )
            {
            /* Look for the first set bit or the end of the set. */
            for ( mask = 1 ; ( mask <= 0x80 ) && ( bit <= size ) ; 
                  mask <<= 1, bit++ )
                {
                if ( *set_ptr & mask )
                    {
                    push_int ( bit ) ;
                    return ;
                    }
                }
            }
        /* Skip over the whole byte if no bits set. */
        else
            bit += 8 ;
        }

    push_int ( 0 ) ;      /* empty set */
    return ;
}



/*-h- VOID set_build ()  .............................................
 *                                                                   .
 *  [ a, b, c, ... ]  --  build set.                                 .
 *                                                                   .
 *  Builds set given the number of elements and the elements.        .
 *  Returns a set on the stack.  If a specified element is an        .
 *  invalid set element - less than zero or greater than 32,767      .
 *  (7fff) - intp_err is set and that element is ignored.            .
 *                                                                   .
 *  Stack format when function is called :                           .
 *                                                                   .
 *        tos -> [  number of elements  (int)  ]                     .
 *               [     element 1        (int)  ]                     .
 *               [     element 2        (int)  ]                     . 
 *               [        .                    ]                     .
 *               [        .                    ]                     .
 *               [     element n        (int)  ]                     .
 *                                                                   .
 *....................................................................
 */

VOID util_set_build ( VOID )
    {
    
         INT   ct ;
    FAST INT  *val ;
    FAST WORD *set_ptr ;
    FAST WORD *st ;
    FAST WORD  size ;
    FAST WORD  len ;
    FAST WORD  n ;
             
/* Pop off number of elements and point to the first element. */

	ct = pop_int () ;    
	val = tos.iptr ;  
    
/* Determine the set size by finding the maximum element value.
 * Convert the set size to words to determine how many words are
 * required to store the set. */

	for ( n = ct, size = 0 ; n ; n--, val++ )
		{
        if (( *val <= 0x7fff ) && ( *val > size ))
			size = (WORD)( *val ) ;
		}
                     
    len = ( size + 15 )/ 16 ;

/* The set is built on the stack above the integer array.  When the
 * whole array has been processed, the array is popped off the stack
 * and the set is moved down on the stack. (set_ptr) points to the
 * area where the set is being built. */

    set_ptr = tos.wptr - len ;

    for ( n = len, st = set_ptr ; n ; n-- )
        *st++ = 0 ;

/* Build set, checking that each element value is a valid set
 * element.  */

    val = tos.iptr ;
    st = set_ptr + len - 1 ;

    for ( n = ct ; n ; n--, val++ )
		{
        if (( *val < 0 ) || ( *val > 0x7fff ))
            gen_fault( MATH_BAD_SET_RNG, NO ) ;
        else
            *( st - ( ( *val-1 )/ 16 )) |= 1 << ( ( *val-1 ) % 16 ) ;
		}

/* Pop off the integer array and move the set to the appropriate
 * area on the stack.  */

    tos.uns += ( 4 * ct ) - ( 2 * len ) ;
    st = tos.wptr + len - 1 ;       /* copy from high to low */
    set_ptr += len - 1 ;                /* in case areas overlap */

    for ( n = len ; n ; n-- )
        *st-- = *set_ptr-- ;

	push_word ( size ) ;
	return ;
}



/*-h- VOID set_list ()   ...............................................
 *                                                                     .
 *  set (list)  --  Convert list to set.                               .
 *                                                                     .
 *  Stack format when function is called :                             .
 *                                                                     .
 *        tos ->  [  list addr or IMMED (lword)  ]                     .
 *                [  list if immed               ]                     .
 *                                                                     .
 *  REVISION HISTORY:                                                  .
 *                                                                     .
 *  06/22/89    ALEX    Corrected routine to copy temporary results    .
 *                      backwards to avoid writing over in the case of .
 *                      "list_len < set_len". Also replaced "2" with   .
 *                      "sizeof(WORD)".
 *......................................................................
 */

VOID util_set_list ( VOID )
    {

    FAST WORD *lst ;
         WORD *list_ptr ;    
    FAST WORD *st ;
    FAST WORD *set_ptr ;
         WORD  list_len ;
         WORD  size ;
    FAST WORD  len ;
    FAST WORD  n ;
         LWORD addr ;
             
/* Pop off list address and set up pointer to the list.
 */
    addr = pop_uns () ;

    if ( addr & IMMED )
        {
        list_len = pop_word () ;
        list_ptr = tos.wptr ;
        }
    else
        {
        list_ptr = ( WORD *)addr ;
        list_len = *list_ptr++ ;
        }

/* Determine the set size by finding the largest list element.
 * Convert size to words to determine how many words needed to
 * store the set.
 */                      
    for ( n = list_len, lst = list_ptr, size = 0 ; n ; n--, lst++ )   
        {
        if ( *lst > size )
            size = *lst ;
        }
                
    len = ( size + 15 )/ 16 ;

/* If the list is on the stack, use temporary area on the stack to
 * build the set.  If the list is not on the stack, build the set
 * at the top of stack.
 */
    if ( addr & IMMED )
        {
        set_ptr = tos.wptr - len ;
        tos.uns += sizeof(WORD) * ( list_len - len ) ;
        }
    else
        {
        tos.uns -= 2 * len ;
        set_ptr = tos.wptr ;
        }

    for ( n = len, st = set_ptr ; n ; n-- )
        *st++ = 0 ;

/* Build the set from the list.
 */
    lst = list_ptr ;
    st = set_ptr + len - 1 ;

    for ( n = list_len ; n ; n--, lst++ )                
		*( st - ( ( (LCOUNT) (*lst) - 1 )/ 16 )) |= 1 << ( ( (LCOUNT) (*lst) - 1 ) % 16 ) ;

/* If set built in temporary area on the stack, move to the top
 * of stack. The copying is done from bottom to top to avoid writing
 * over the temporary results in the case "list_len < len" (by ALEX).
 */
    if ( addr & IMMED )
        {
        st = ( WORD *)(tos.uns + (sizeof(WORD) * (len - 1))) ;    
        set_ptr += len - 1 ;

        for ( n = len ; n ; n-- )
            *st-- = *set_ptr-- ;
        }

	push_word ( size ) ;
	return ;
}
        
    
/*-h- VOID set_num ()  ...............................................
 *                                                                   .
 *  set ( int )  --  Convert 32-bit INT value to set.                            .
 *                                                                   .
 *.................................................................... 
 */

VOID util_set_num ( VOID )
    {
                                       
/* Push on set size. */

	push_word ( 32 ) ;
	return ;
}


/*-h- VOID set_word ()  ...............................................
 *
 *  set ( word )  -- Convert 16-bit WORD value to a set. 
 *
 *.....................................................................
 */  

VOID util_set_word ( VOID )
    {

/* Push on the set size. */

    push_word ( 16 ) ;
    return ;
}


/*-h- VOID set_to_word ()  ............................................
 *
 *  word ( set )  --  Convert a set to a WORD value.
 *
 *.....................................................................
 */

VOID util_set_to_word ( VOID )
    {       

    FAST WORD size ;

/* Pop off the set size in bits and convert to size in words, then
 * pop off all but the last word of the set. */

    size = pop_word () ;
    size = (( size & SET_SIZE ) + 15 ) / 16 ;
    tos.uns += ( size - 1 ) * 2 ;
    return ;
}

/*-h- VOID set_to_lword ()  ...........................................
 *
 *  unsigned ( set )  --  Convert a set to a 32-bit value.
 *  integer ( set )
 *
 *.....................................................................
 */    

VOID util_set_to_lword ( VOID )
    {

    FAST WORD size ;
    FAST WORD len ;

/* Pop off the size in bits and convert to words. */

    size = pop_word () ;
    len = (( size & SET_SIZE ) + 15 ) / 16 ;
              
/* If set size is two words, do nothing.
 * If the set is larger then two words, pop off all but the lower
 * two words. */

    if ( len > 2 )
        tos.uns += ( len - 2 ) * 2 ;

/* If set size if one word, push on another word filled with the
 * extend bit. */

    else if ( len == 1 )
        push_word ( size & EXTEND_FLAG ? 0xffff : 0 ) ;

/* If the set size is zero, push on an lword filled with the
 * extend bit. */

    else if ( len == 0 )
        push_uns ( size & EXTEND_FLAG ? 0xffffffff : 0 ) ;

    return ;
}



/*-h- VOID set_array_assign ()
 *
 *  Assign single set to an array of sets.
 *  It is assumed that the set on the stack is sized correctly to
 *  correspond to the size of the set element in the array.
 *
 *  Stack format:
 *
 *          tos ->  [ array size in bytes (lword) ]
 *                  [ array address         (ptr) ]
 *                  [ set size in bits     (word) ]
 *                  [ set                   (set) ]
 */

VOID util_set_array_assign ( VOID )
    {

    WORD       bsize ;
    WORD       set_size ;
    LWORD      arr_size ;
    FAST WORD *arr_ptr ;
    FAST WORD *set_ptr ;
    FAST LWORD n ;
               
/* Pop the arguments off the stack.
 */
    arr_size = pop_uns () ;
    arr_ptr  = (WORD *)pop_uns () ;
    set_ptr  = pop_aset (&bsize, &set_size) ;

/* Calculate the number of elements in the array and copy the set
 * into each element.  (NOTE: `cpw` returns pointer to the next word
 * in the destination after the copy.)
 */
    for (n = arr_size/set_size ; n ; n--)
        arr_ptr = cpw (set_size, set_ptr, arr_ptr) ;

    return ;
}




/*-h- VOID set_adjust_size ()  ........................................ 
 *                                                                    .
 *  Adjust set size.                                                  .
 *                                                                    .
 *  Adjusts set size to the specified new size in bits.  If the new   .
 *  size is larger, the set is extended with its extend bit.  If      .
 *  the new size is smaller, the higher order bits are thrown out.    .
 *  The returned set is sized exactly -- the bits beyond the set      .
 *  size is cleared even if the extend bit is set.                    .
 *  The msb of the old size is the extend flag.  The new size has no  .
 *  extend flag.                                                      .
 *                                                                    .
 *  Stack format when function is called :                            .
 *                                                                    .
 *        tos -> [ new size in bits     (word) ]                      .
 *               [ current size in bits (word) ]                      .
 *               [ set                         ]                      .
 *                                                                    .
 *.....................................................................
 */

VOID util_set_adjust_size ( VOID )
    {               
                           
	     WORD  old_size ;        /* Set sizes in bits */
	     WORD  new_size ;
    FAST WORD  old_len ;         /* Set sizes in words */
    FAST WORD  new_len ;
	FAST WORD *st ;              /* Set pointer */
    FAST WORD  n ;
         WORD  mask ;

/* Pop off new set size and old set size, and convert sizes from
 * bits to words.  */

	new_size = pop_word () ;
	old_size = pop_word () ;

    old_len = ( ( old_size & SET_SIZE ) + 15 ) / 16 ;
    new_len = ( new_size + 15 ) / 16 ;


/* If new size smaller, truncate. */

    if ( new_len < old_len )
        tos.uns += 2 * ( old_len - new_len ) ;

/* If new size larger, adjust the top of stack to allow for the
 * larger set and fill the upper words with the extend bit. */

    else if ( new_len > old_len )
        {
        tos.uns -= 2 * ( new_len - old_len ) ;
        st = tos.wptr ;        

        mask = ( old_size & EXTEND_FLAG ?  0xffff : 0 ) ;                                      

        for ( n = new_len - old_len ; n ; n-- )
            *st++ = mask ;
        }

/* Clear the bits beyond the new set size.  */

    mask = new_size % 16 ;
    if ( mask )
        {
        st = tos.wptr ;
        *st &= 0xffff >> ( 16 - mask ) ;
        }
                            
	return ;
}


#endif 
