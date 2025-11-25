/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* chan_set.c : Implementation of channel set routines.
 *
 * A lot of this is stolen from <sys/select.h>, the fd_set used
 * by select().
 *
 * Revision History:
 * 02-09-24  yux       Moved all the "define"s into the header file inv_chan_set.h
 * 96-11-20  tbuswell  Changed cs_op() return values ( hopefully for
 *                     the better ).  Previously, AND had returned
 *                     boolean indicating equivalence.
 * 96-10-22  tbuswell  Changed cs_display() to no longer output a newline
 * 96-10-21  tbuswell  Fixed to work with g++
 * 96-10-14  tbuswell  Created.
 * 
 */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "include/sts.hxx"
#include "inv_chan_set.h"
#include "include/strlib.h"

    
/*-h- CHAN_SET *cs_create(BOOL full) 
 * 
 *       full - Should the chanset be full (all one's) or empty (all zeros)
 *
 * Return a new structure.  It is initialized with either all one's or
 * all zeros, depending on the 'full' argument.
 */
CHAN_SET *cs_create(BOOL full)
    {
    CHAN_SET *ret = (CHAN_SET *) malloc( sizeof( CHAN_SET ) );

    if( !ret )
        {
        exit(1); 
        }
    
    if ( ! cs_init ( ret, full ) )
        {
        free ( ret );
        return NULL;
        }

    return ( ret );
    }

/*-h- BOOL cs_init ( CHAN_SET *ret, BOOL full) 
 * 
 *  *ret -  The channel set to initialize
 *  full -  Should the chanset be full (all one's) or empty (all zeros)
 *
 *  This function allocates memory to the set_ptr of the
 *  previously allocated channel set.  It is initialized with either 
 *  all one's or all zeros, depending on the 'full' argument. 
 */
BOOL  cs_init ( CHAN_SET *ret, BOOL full)
    {
    /* Allocate storage for the first byte.  This is done because
     * the first bit indicates the 'fill' value
     */
    ret->setptr = (BYTE *) malloc( sizeof( BYTE ) );

    if( ! ret->setptr )
        {
        return (FALSE);
        }

    /* We've got 8 bits, but one of them is the fill bit */
    ret->setlen = NBBY - 1;

    /* Initialize the bitmask */
    if( full )
        CS_ONES(ret);
    else
        CS_ZERO(ret);

    return (TRUE);
    }

/*-h- VOID cs_destroy(CHAN_SET *cs) 
 * 
 *       *cs - The channel set to destroy.
 *
 * Free all storage associated with the given channel set. 
 */
VOID cs_destroy(CHAN_SET *cs)
    {
    if ( cs )
        {
        cs_setptr_destroy(cs);
        free(cs);
		cs = NULL;
        }
    }

/*-h- VOID cs_setptr_destroy(CHAN_SET *cs) 
 * 
 *       *cs - The channel set to destroy.
 *
 * Free all storage associated with the given channel set. 
 */
VOID cs_setptr_destroy(CHAN_SET *cs)
    {
    if ( cs->setptr )
        {
        free(cs->setptr);
		cs->setptr = NULL;
        }
    }




/*-h- static VOID cs_resize(CHAN_SET *cs, WORD position ) 
 * 
 *       *cs      - The channel set to modify
 *       position - The width that needs to be supported.
 *
 * This routine widens the given channel set so that the structure
 * can support at least 'position' bits aside from the FILL_BIT.
 *
 * If the channel set was already sufficient, no action is taken.
 */
static VOID cs_resize(CHAN_SET *cs, WORD position )
    {
    /* Only valid input, please */
    if( position < 1 )
        {
        return;
        }

    if( position > cs->setlen )
        {
        BOOL ones = ( CS_ISSET(cs, FILL_BIT) ? YES : NO );
        WORD oldlen = cs->setlen;
        BYTE *oldptr = cs->setptr;

        /* Allocate the new storage */
        cs->setlen = NBITS * howmany( position+1, NBITS ) - 1;
        cs->setptr = (BYTE *) malloc( (cs->setlen+1)/NBITS );

        if( ! cs->setptr )
            {
            exit(1);
            }

        /* New bit positions are updated to reflect the value that a
         * call to 'cs_isset()' immediately preceding this function
         * call would have returned.
         */
        if( ones )
            CS_ONES( cs );
        else
            CS_ZERO( cs );
        
        /* Update the bits that were already defined */
        memcpy( cs->setptr, oldptr, (oldlen+1) / NBITS );

        /* Lose the storage for the old chan set */
        free(oldptr);
        }
    }

/*-h- BOOL cs_set(CHAN_SET *cs, WORD position) 
 * 
 *       *cs      - The channel set to modify
 *       position - The position to set to '1'
 *
 * This routine sets the given bit to a '1' within the given channel
 * set.  It returns the previous value for that position.
 */
BOOL cs_set(CHAN_SET *cs, WORD position)
    {
    BOOL ret;

    /* Only valid input, please */
    if( position < 1 )
        {
        return FALSE;
        }

    cs_resize( cs, position );

    ret = ( CS_ISSET(cs, position ) ? YES : NO );
    CS_SET( cs, position );
    return ret;
    }

/*-h- BOOL cs_clear(CHAN_SET *cs, WORD position) 
 * 
 *       *cs      - The channel set to modify
 *       position - The bit to set to '0'
 *
 * This routine sets the given bit to a '0' within the given channel
 * set.  It returns the previous value for that position.
 */
BOOL cs_clear(CHAN_SET *cs, WORD position)
    {
    BOOL ret;

    /* Only valid input, please */
    if( position < 1 )
        {
        return FALSE;
        }

    cs_resize(cs, position);

    ret = ( CS_ISSET(cs, position ) ? YES : NO );
    CS_CLR( cs, position );
    return ret;
    }

/*-h- BOOL cs_isset(CHAN_SET *cs, WORD position) 
 * 
 *       *cs      - The channel set to query.
 *       position - The bit to examine.
 *
 * Return the state of the bit in 'position'.
 */
BOOL cs_isset(CHAN_SET *cs, WORD position)
    {
    BOOL ret;

    /* Only valid input, please */
    if( position < 1 )
        {
        return FALSE;
        }

    if( position > cs->setlen )
        ret = ( CS_ISSET(cs, FILL_BIT) ? YES : NO );
    else
        ret = ( CS_ISSET(cs, position ) ? YES : NO );
    return ret;
    }

/*-h- BOOL cs_op(CHAN_SET *op_a, CHAN_SET_OP operation, CHAN_SET *op_b, CHAN_SET *result) 
 * 
 *       *op_a    - The first operand.
 *       operation - The operator.
 *       *op_b    - The second operand.
 *       *result  - The place to store the result.
 *
 * This routine performs various bitwise operations.  It takes two
 * operands, an operation, and a place to store the result.  The
 * 'operation' indicates which bitwise operation to perform.  The
 * result will contain the result upon return.
 * The two operands will be unaffected.
 *
 * It returns a boolean that says if the result of the operation
 * is non-zero.
 */
BOOL cs_op(CHAN_SET *op_a, CHAN_SET_OP operation, CHAN_SET *op_b,
           CHAN_SET *result)
    {
    BOOL ret = NO;
    BYTE a, b;
    WORD size = LTX_MAX(op_a->setlen, op_b->setlen);
    INT i;

    /* Resize the result so that it has adequate storage */
    cs_resize(result, size);

    /* Handle everything a byte at a time */
    for(i=NBBY-1; i <= size; i += NBITS )
        {
        /* Create two BYTE representations of the operands */
        a = ( (i <= op_a->setlen) ? op_a->setptr[ i / NBITS ] :
              ( CS_ISSET(op_a, FILL_BIT) ? BYTE_ONES : 0 ) );
        b = ( (i <= op_b->setlen) ? op_b->setptr[ i / NBITS ] :
              ( CS_ISSET(op_b, FILL_BIT) ? BYTE_ONES : 0 ) );

        /* Branch according to the operation to be performed */
        switch( operation )
            {
            case AND:
                result->setptr[ i / NBITS ] = a & b;
                break;
            case OR:
                result->setptr[ i / NBITS ] = a | b;
                break;
            case XOR:
                result->setptr[ i / NBITS ] = a ^ b;
                break;
            default:
                {
                STS sts(STS_DIE);
                sts.error(INVENTORY_STS,
                              "Invalid argument 0x%04x to cs_op()",
                              operation);
/*                 fprintf(stderr, "Invalid argument 0x%04x to cs_op()", */
/*                         operation ); */
                /*                 exit(1); */
                }
                break;
            }
        
        ret = ret || ( result->setptr[ i / NBITS ] ? YES : NO);
        }
    
    /* Just in case result was bigger than either of the arguments to
     * begin with, update the tail end of the bits */
    while( i <= result->setlen )
        {
        result->setptr[ i / NBITS] =
            ( CS_ISSET(result, FILL_BIT) ? BYTE_ONES : 0 );
        i += NBITS;
        }

    /* Tell the caller if the result in non-zero */
    return ret;
    }

/*-h- WORD cs_last(CHAN_SET *cs) 
 * 
 *       *cs - The chan set to examine.
 *
 * Returns the last channel that is set.
 * Returns zero if no channels are set.
 * Returns -1 if the fill bit is set.
 */
WORD cs_last(CHAN_SET *cs)
    {
    if( CS_ISSET(cs, FILL_BIT) )
        return (WORD) -1;
    else
        {
        INT i;

        /* Work from the end to the beginning, checking each byte
         * to see if it's non-zero.
         */
        for( i = cs->setlen; (i > 0) && (! cs->setptr[i/NBITS] ); i -= NBITS);
        if( i < 0 )
            return 0;
        else
            {
            /* We found a byte in setptr that is non-zero. So
             * now determine which bit is actually set.
             */
            while( !CS_ISSET(cs, i) ) i--;
            return i;
            }
        }
    }


/*-h- CHAN_SET *cs_copy ( CHAN_SET *cs_to, CHAN_SET *cs_from ) 
 * 
 *       *cs_to   - The chan set to copy to
 *       *cs_from - The chan set to copy from
 *
 *  This function copies one channel set to another.  It only
 *  sets bits, so two different sets copied to the same set will
 *  result in the union of the two.  To copy over something, one
 *  should first clear the set.  Sets must be previously created
 *  before using this function.
 *  Returned is a pointer to the resulting set, or NULL for failure.
 */
CHAN_SET *cs_copy ( CHAN_SET *cs_to, CHAN_SET *cs_from )
    {
    INT i;
    
    if ( ( ! cs_to ) || ( ! cs_from ) )   return NULL;

    for( i = 1; i <= cs_from->setlen; i++ )
        {
        if ( cs_isset ( cs_from, i ) )
             {
             cs_set ( cs_to, i );
             }
        }
    return cs_to;
    }
             
             


/*-h- VOID cs_display(FILE *output, CHAN_SET *cs) 
 *
 *    output - Where to display the chan set
 *       *cs - The channel set to display
 *
 * Display a binary representation of the channel set.
 */
VOID cs_display(FILE *output, CHAN_SET *cs, BOOL zero_based )
    {
    INT i;
    BOOL inside_range=NO;
    BOOL last= NO;
    BOOL firstone = YES;
    BOOL cur=NO;
        

    fputs("[",output);
    
    if( cs->setptr[0] == 0xFF )
        {
        fputs("all", output);
        firstone = NO;
        }
    else
        {
        for( i=1; i <= cs->setlen; i++)
            {
            cur = (CS_ISSET(cs,i)) ? YES : NO;
            
            switch( cur )
                {
                case YES :
                    if( ! last )
                        {
                        if( !firstone )
                        {
                            fputs(",",output);
                        }
                        else
						{
                            firstone = NO;
						}
						if ( zero_based == TRUE )
						{
							fprintf(output, "%d", i - 1 );
						}
						else
						{
							fprintf(output, "%d", i );
						}
                        }
                    
                    break;
                case NO:
                    if( inside_range )
                        {
                        fputs("..",output);
						if ( zero_based == TRUE )
						{
							fprintf(output, "%d", i - 2 );
						}
						else
						{
							fprintf(output, "%d", i - 1 );
						}
                        }
                    break;
                }     

            if (cur && inside_range && (i == cs->setlen)) /* if last channel and present SPR 94522 */  
                {  
                fputs("..",output);
				if ( zero_based == TRUE )
				{
					fprintf(output, "%d", i - 1 );
				}
				else
				{
					fprintf(output, "%d", i );
				}
                }

            inside_range = (last && cur);
            last = cur;
            }

        if( CS_ISSET(cs, FILL_BIT) )
            {
            if( ! last )
			{
				if ( zero_based == TRUE )
				{
					fprintf(output, "%d", cs->setlen );
				}
				else
				{
					fprintf(output, "%d", cs->setlen + 1 );
				}
			}
            fputs("+", output);
            }
        }

    if( firstone )
        fputs("none", output);
    fputs("]",output);
    }


/* These functions are provided for similarity to classlib/kset.cxx */


/*-h- WORD cs_next_one (WORD chan, CHAN_SET *cs) 
 * 
 *  chan - The current chan
 *       *cs -
 *
 *  The argument to the method is the chan beyond which to start the search for the 
 *  the next one bit in the set.  To initialize the search, use a value of 0 as the
 *  argument.  Returns the chan of the next bit whose chan is greater than the 
 *  argument whose value is set to one.  If there are no more bits set to a 
 *  one, a zero is returned.
 *
 *  e.g.     for (int chan = 0; chan = cs_next_one( chan, cs ); )
 */
WORD cs_next_one (WORD chan, CHAN_SET *cs)
    {
    WORD index;

    if ( ( ! cs ) || ( cs->setlen <= chan ) )  return 0;
    
    for ( index = ++chan; index <= cs->setlen; index++ )
        {
        if ( cs_isset ( cs, index ) )   return index;
        }
    return 0;
    }


    
/*-h- WORD cs_last_contig_one (WORD chan, CHAN_SET *cs) 
 * 
 *       chan -
 *       *cs -
 * 
 *   The argument to the method is the chan beyond which to start the search      
 *   for the the last '1' in a series of ones.  This method is made to be used in  
 *   conjunction with the next_one method.  It returns the chan of the last       
 *   '1' before a '0' occurs.  Starting the search on a '0' will result in         
 *   a return value of zero.                                                       
 */
WORD cs_last_contig_one (WORD chan, CHAN_SET *cs)
    {
    WORD index;

    if ( ( ! cs )               ||
         ( cs->setlen <  chan ) ||
         ( ! cs_isset ( cs, chan ) ) )
        {
        return 0;
        }
    
    for ( index = ++chan; index <= cs->setlen; index++ )
        {
        if ( ! cs_isset ( cs, index ) )  break;
        }

    return (index - 1);
    }
    

     

    


/*-h- INT cs_size (CHAN_SET *cs) 
 * 
 *       *cs -
 * 
 *  Returns the declared size of the set as the highest allowable chan into
 *  the set.
 */
INT cs_size (CHAN_SET *cs)
    {
    return ( cs ? cs->setlen : 0 );
    }


/*-h-  TEXT *cs_settoa ( TEXT *str, WORD limit , CHAN_SET *cs) 
 * 
 *       *str  -
 *       limit -
 *       *cs -
 * 
 *    This function walks along a set and turns the set into a string.  If
 *    the string is too long, it is truncated at 'limit'.  NULL is returned if
 *    there is a failure.  Otherwise, the resulting string is returned.
 */
TEXT *cs_settoa ( TEXT *str, WORD limit , CHAN_SET *cs)
    {
#define CHAR_LIM 10
    INT i;
    BOOL inside_range=NO;
    BOOL last= NO;
    BOOL firstone = YES;
    BOOL cur=NO;
    TEXT buffer[CHAR_LIM];     /* up to 9 chars in each numeric arg of a set */
         
    if ( limit < 2 )   return (NULL);  /* Min for "[" to be returned */
    limit--;      /* leave room for the null */
    
    str[0] = '\0';
    strcat ( str, "[" );
    
    if( cs->setptr[0] == 0xFF )
        {
        strncat ( str, "all", limit - strlen(str) );
        firstone = NO;
        }
    else
        {
        for( i=1; i <= cs->setlen; i++)
            {
            if (  limit  <= strlen ( str ) )    break;
            
            cur = (CS_ISSET(cs,i)) ? YES : NO;
            
            switch( cur )
                {
                case YES :
                    if( ! last )
                        {
                        if( !firstone )
                            {
                            strncat ( str, ",", limit - strlen(str) );
                            }
                        else
                            firstone = NO;
                        sprintf(buffer, "%d", i);
                        strncat ( str, buffer, limit - strlen(str) );
                        }
                    
                    break;
                case NO:
                    if( inside_range )
                        {
                        strncat ( str, "..", limit - strlen(str) );
                        sprintf(buffer, "%d", i-1);
                        strncat ( str, buffer, limit - strlen(str) );
                        }
                    break;
                }

            if (cur && inside_range && (i == cs->setlen)) /* if last channel and present SPR 94522 */
                {
                strncat ( str, "..", limit - strlen(str) );
                sprintf(buffer, "%d", i-1);
                strncat ( str, buffer, limit - strlen(str) );
                }

            inside_range = (last && cur);
            last = cur;
            }

        if( CS_ISSET(cs, FILL_BIT) )
            {
            if( ! last )
                {
                sprintf(buffer, "%d", cs->setlen + 1 );
                strncat ( str, buffer, limit - strlen(str) );
                }
            strncat ( str, "+", limit - strlen(str) );
            }
        }

    if( firstone )
        {
        strncat ( str, "none", limit - strlen(str) );
        }
    strncat ( str, "]", limit - strlen(str) );

    return (str);
    }


/*-h- BOOL chan_set_to_tc_stack_set ( CHAN_SET *iu_chans, TC_STACK_SET *tc_set ) 
 *
 * iu_chans   - the channel set in the iu_database format to
 *              convert to the TC stack format
 *
 * This function creates a channel set in the TC stack format 
 * from a channel set in the inventory iu database format.  It returns a bool
 * indicating if the Fill bit is set or not.
 *
 * NOTE: This routine callocs an TC_STACK_SET which must be freed outside
 *       this routine
 */
BOOL chan_set_to_tc_stack_set ( CHAN_SET *iu_chans, TC_STACK_SET *tc_set )
    {
    WORD    tc_words;  /* The number of WORDS that make up the set */
    WORD    *set;      /* The TC_STACK_SET channel set utility pointer */
    WORD    size;      /* The size (bits) of the set of channels rounded 
                        *   up to the nearest multiple of sizeof(WORD)
                        */
    WORD    mask;      /* The mask that is used to compare a single bit 
                        *   in the set at a time 
                        */

    if ( CS_ISSET(iu_chans, FILL_BIT) )
        {
        tc_set->set_size = (WORD) iu_chans->setlen | EXTEND_FLAG ;
        }
    else
        {
        tc_set->set_size = (WORD) iu_chans->setlen;
        }
    
    tc_words = SET_NUM_WORDS(tc_set->set_size);
    tc_set->set_data = (WORD *) calloc ( ( sizeof(WORD) / sizeof(BYTE) ),  
                                            tc_words );
    if ( ! tc_set->set_data )
        {
        STS sts = STS_DIE;
        sts.error ( INVENTORY_STS, (TEXT *)"TCIF out of memory, calloc failed\n" );
        }

    /* Initialize the mask to point to the last set member.  Then go
    *  through the set from left to right (descending order), adding
    *  the element to the tc set if found in the iu set.  
    */
    size  = tc_words * BITS(WORD);
    set   = tc_set->set_data;
    
    while ( size )
        {
        for ( mask = TC_SET_SELECT_MASK; mask;  mask >>= 1 )
            {
            if ( cs_isset( iu_chans, (COUNT) size ) )
                {
                *set |= mask;
                }
            size--;
            }
        set++;
        }
    
    return ( CS_ISSET(iu_chans, FILL_BIT) );
    }

/*-h- TEXT *ltx_strtoset ( TEXT *str, TC_STACK_SET *out_set ) ...
 *                                                                     
 *       *str   - The input string                                   
 *      * out_set - The set to be expressed by the string                  
 *                                                                     
 *  This function creates an out_set from a string representing the set
 * the form of the string must be [1..2,4,88.54]         
 * 
 * NOTE: This routine callocs a TC_STACK_SET which must be freed outside
 *       this routine                       
 *.......................................................................
 */
     
BOOL ltx_strtoset ( TEXT *str, TC_STACK_SET *out_set )
    {
    TEXT *tok_ptr[CHAR_LIM] = {NULL};
    TEXT *tok_ptr_cont[CHAR_LIM] = {NULL};
    TEXT new_string[80];
    COUNT mult_seg=0;
    COUNT dots=0;
    INT i,elem;
    WORD chan_last = 0,chan_first = 0,chan_temp=0;
    WORD chan_single = 0;
    WORD setsize=0;
    WORD tc_words;
    COUNT chan_elem[SET_SIZE+1]={0};

    if (*str != '[') return FALSE;
    strcpy ( new_string, str );
    strip (new_string, '[',0);
    mult_seg = char_count (new_string,',');
    
    /* Break out the , separated channel segments */
    char* l;
    if (mult_seg)
        {   
        tok_ptr[0] = strtok_r (new_string,",", &l);
        for ( i = 1; i < mult_seg; i++ )
            {
            tok_ptr[i] = strtok_r (NULL,",", &l);
            }
        tok_ptr[mult_seg] = strtok_r (NULL,"]", &l);
        }
    else   /* We have a single segment */
        tok_ptr[0] = strtok_r (new_string,"]", &l);

    /* Determine continuos chan segments */
    if (mult_seg)
        {
        for ( i = 0; i <= mult_seg; i++ )
            { 
            dots=0;
            if (tok_ptr[i]) dots = char_count (tok_ptr[i],'.');
            else return FALSE;

            if (dots)
                {
                tok_ptr_cont[i] = NULL;
                tok_ptr_cont[i+1] = NULL;
                tok_ptr_cont[i] = strtok_r (tok_ptr[i],"..", &l);
                tok_ptr_cont[i+1] = strtok_r (NULL,"", &l);
                strip (tok_ptr_cont[i+1], '.',0);
                if (! tok_ptr_cont[i])  return FALSE;
                if (! tok_ptr_cont[i+1]) return FALSE;
                if ( !isdigit (*tok_ptr_cont[i]) )  return FALSE;
                if ( !isdigit (*tok_ptr_cont[i+1]) )  return FALSE;
                chan_first = 0;
                for ( ; isdigit(*tok_ptr_cont[i]); tok_ptr_cont[i]++)
                    {
                    chan_first = (10 * chan_first) + (*tok_ptr_cont[i] - '0');
                    } 
                chan_last = 0;
                for ( ; isdigit(*tok_ptr_cont[i+1]); tok_ptr_cont[i+1]++)
                    {
                    chan_last = (10 * chan_last) + (*tok_ptr_cont[i+1] - '0');
                    } 

                if (chan_last<chan_first)
                    {
                    chan_temp = chan_first;
                    chan_first = chan_last;
                    chan_last=chan_temp;
                    }
                for ( elem = chan_first; elem <= chan_last; elem++ )
                    {
                    if (elem >SET_SIZE) return FALSE;
                    chan_elem[elem]=1;
                    if (elem >setsize)  setsize=elem;
                    }
                }
            else
                {             
                if (! isdigit (*tok_ptr[i]) )  return FALSE;             
                chan_single = 0;
                for ( ; isdigit(*tok_ptr[i]); tok_ptr[i]++)
                    {
                    chan_single = (10 * chan_single) + (*tok_ptr[i] - '0');
                    } 
                if (chan_single >SET_SIZE )return FALSE;
                chan_elem[chan_single]=1;
                if (chan_single > setsize)  setsize=chan_single;
                }
            }
        }
    else  /* Single Segment */
        { 
        if (tok_ptr[0]) dots = char_count (tok_ptr[0],'.');
        else return FALSE;
        if (dots)
            {                 
            tok_ptr_cont[0] = NULL;
            tok_ptr_cont[1] = NULL;
            tok_ptr_cont[0] = strtok_r (tok_ptr[0],".", &l);
            tok_ptr_cont[1] = strtok_r (NULL," ", &l);
            strip (tok_ptr_cont[1], '.',0);
            if (!tok_ptr_cont[0])  return FALSE;
            if (!tok_ptr_cont[1])  return FALSE;
            if (! isdigit (*tok_ptr_cont[0]) )  return FALSE;
            if (! isdigit (*tok_ptr_cont[1]) )  return FALSE;                 
            chan_first = 0;
            for ( ; isdigit(*tok_ptr_cont[0]); tok_ptr_cont[0]++)
                {
                chan_first = (10 * chan_first) + (*tok_ptr_cont[0] - '0');
                } 
            chan_last = 0;
            for ( ; isdigit(*tok_ptr_cont[1]); tok_ptr_cont[1]++)
                {
                chan_last = (10 * chan_last) + (*tok_ptr_cont[1] - '0');
                } 

            if (chan_last<chan_first)
                {
                chan_temp = chan_first;
                chan_first = chan_last;
                chan_last=chan_temp;
                }                    
            for ( elem = chan_first; elem <= chan_last; elem++ )
                {
                if (elem >SET_SIZE+1) return FALSE;
                chan_elem[elem]=1;
                if (elem >setsize)  setsize=elem;
                }
            }
        else
            {
            if (! isdigit (*tok_ptr[0]) )  return FALSE;             
            chan_single = 0;
            for ( ; isdigit(*tok_ptr[0]); tok_ptr[0]++)
                {
                chan_single = (10 * chan_single) + (*tok_ptr[0] - '0');
                } 

            if (chan_single >SET_SIZE )return FALSE;
            if (chan_single > setsize)  setsize=chan_single; 
            chan_elem[chan_single]=1;
            }
        }
      
    out_set->set_size=setsize;   
    tc_words = SET_NUM_WORDS(out_set->set_size);
    out_set->set_data = (WORD *) calloc ( ( sizeof(WORD) / sizeof(BYTE) ),  
                                      tc_words );
    if ( ! out_set->set_data )
          return (FALSE);    
    for ( elem = 1; elem <= setsize; elem++ )
          if (chan_elem[elem])
              {
              if ( ! ltx_set_element (elem, out_set) )
              return FALSE;
              }

    return (TRUE);
    }

/*-h- CHAN_SET *tc_stack_set_to_chan_set ( TC_STACK_SET *channel ) 
 *
 * chan_set    - the channel set in the TC stack format to
 *               convert to the iu_database format
 *
 * This function creates a channel set in the inventory iu database format 
 * from a channel set in the TC stack format.
 *
 * NOTE: This routine creates a channel set which must be freed outside
 *       this routine.
 */
CHAN_SET *tc_stack_set_to_chan_set ( TC_STACK_SET *channel )
    {
    CHAN_SET *chan_set_ptr;
    WORD     size;      /* The size (bits) of the set of channels */
    WORD     *set;      /* The TC_STACK_SET channel set utility pointer */
    WORD     tc_words;   /* The number of words in the set rounded up to
                         * the nearest multiple of # bits per WORD
                         */
    WORD     mask;      /* The mask that is used to compare a single bit 
                         *   in the set at a time 
                         */

    chan_set_ptr = cs_create( FALSE );

    /* if either pointer is NULL, get out of here */
    if ( ! ( chan_set_ptr && channel ) )
        {
        return NULL;
        }

    /* Initialize the mask to point to the last set member.  Then go
    *  through the set from left to right (descending order), adding
    *  the element to the iu set if found in the tc set.
    */
    tc_words = SET_NUM_WORDS(channel->set_size);
    size = tc_words * BITS(WORD) ;
    set  = channel->set_data;
    
    while ( size )
        {
        mask = TC_SET_SELECT_MASK;
        for ( mask = TC_SET_SELECT_MASK; mask ;  mask >>= 1 )
            {
            if (*set & mask)
                {
                cs_set( chan_set_ptr, (COUNT) size );
                }
            size--;
            }
        set++;
        }    
    
    return chan_set_ptr;
    }
    
