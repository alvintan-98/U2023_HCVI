/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* hash.c : Implementation for store-one-copy handling of strings.
 *
 * Revision History:
 * 97-02-05  gjr       Broke hash_list_insert() into the functions 
 *                     hash_list_insert() and find_string_in_hash_table()
 * 96-10-21  tbuswell  Fixed to work with g++ (Added casts)
 * 96-10-16  tbuswell  Created.
 *
 */

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include "include/sts.hxx"
#include "inv_generic_list.h"

#define TABLE_SIZE 2011

/* The hash table is a table of linked lists */
static GENERIC_LIST *hash_table[ TABLE_SIZE ];
static GENERIC_LIST *hash_list_insert(GENERIC_LIST *list, const char *string, BOOL *added, TEXT **result);
static GENERIC_LIST *find_string_in_hash_table ( GENERIC_LIST *list, 
                                                  const char *string, 
                                                  BOOL *is_present );


/*-h- static WORD hash (TEXT *string, INT index) 
 * 
 *       *string - The string to hash.
 *       index   - A value used in the key computation.
 *
 * This routine performs the hashing of the string.  It returns the
 * index into a table of TABLE_SIZE that this string should be mapped to.
 *
 * Implementation: "The C Programming Language, 2ed" by K & R.  Page 144.
 * Like they said, not the best hash, but short and effective.
 */
static WORD hash(const char *string)
    {
    WORD hashval;
    
    for( hashval=0; *string != '\0'; string++ )
        hashval = *string + 31 * hashval;

    return hashval % TABLE_SIZE;
    }

/*-h- BOOL is_string_in_hash_table ( TEXT *name );
 *
 *   *name - The name to check for 
 * 
 *  This function outputs TRUE if the name is in the hash table,
 *  and FALSE if it is not.
 */
BOOL is_string_in_hash_table(const char *name)
    {
    WORD key;
    BOOL is_present;
     
    if( ( name == (TEXT *) NULL )  /* Undefined behavior */
        || ( name[0] == '\0' ) )   /* Someone else screwed up */
        {
        return FALSE;
        }

    key = hash( name ); /* Find the key for this string */

    find_string_in_hash_table (  hash_table[key], name, &is_present ); 

    return is_present;
    }

/*-h- TEXT * str2inv(TEXT *name, BOOL *added) 
 * 
 *       *name   - The name to convert to a hashed string
 *       *added - Is this the first time we've seen this string?
 *
 * This function returns a pointer to the string 'name' stored in
 * the hash table.  If 'added' is non-NULL upon return it will
 * indicate that this was the first time the hash function had seen the
 * string 'name'.  If a NULL or empty string "\0" is passed to this
 * function, it will die, so don't do that.
 *
 * If you don't care about the output value for 'added', specify 'NULL'
 * instead of a valid address.
 */
TEXT *str2inv(const char *name, BOOL *added)
    {
    WORD    key; /* The array index of the linked list */
    TEXT * ret;

     key = hash( name ); /* Find the key for this string */

    if( added )
        {
        *added = NO;
        }
    
    if( ( name == (TEXT *) NULL )  /* Undefined behavior */
        || ( name[0] == '\0' ) )   /* Someone else screwed up */
        {
        STS sts(STS_DIE);
        sts.error(INVENTORY_STS, "Empty string passed to str2inv()"); 
        }

    hash_table[key] = hash_list_insert( hash_table[key], name, added, &ret);
    return ret;
    }
    
/*-h- static GENERIC_LIST *find_string_in_hash_table ( GENERIC_LIST *list, 
 *                                                      TEXT *string, 
 *                                                      BOOL *is_present ) 
 * 
 *   *list        - The list to search/add the string to.
 *   *string      - The string to search/add 
 *   *is_present  - Returns YES if the string is present in the hash table
 *
 * This function searches the 'list' for the 'string'.  If a match is
 * not found, then 'is_present' is set to NO, and the list returned
 * is set to the list node that immediately precedes where it should be.
 * Note that NULL is a legal node for this function, which is another way
 * to say, start a new list.  
 *
 * If a match for a string is found, then 'is_present' is set to YES, and 
 * the list returned is the list node of the matching string.
 */
static GENERIC_LIST *find_string_in_hash_table ( GENERIC_LIST *list, 
                                                  const char *string, 
                                                  BOOL *is_present ) 
    {
    GENERIC_LIST *previous_node = NULL;

    /* Sanity -- in case we walk off the end of the list */
    while ( list )
        {
        /* Sort the list in order as defined by strcmp() */
        INT val = strcmp( string, (TEXT *) list_data(list));
        
        if( val < 0 )
            {
            /* The string does not appear in the database. Return the node
             * that precedes where the node should've been.
             */
            if( is_present )           *is_present = NO; 
            return previous_node; 
            }
        else if( val == 0 )
            {
            /* The string is present in the database. */
            if( is_present )           *is_present = YES; 
            return list;
            }
        else
            {
            /* No match yet, walk to the next list node */
            previous_node = list;
            list = list_next ( list );
            }
        }

    /* We walked off the end of the list.  So obviously the
     * string does not exist in the database yet.  Return the previous
     * node to the end.
     */
    if( is_present )            *is_present = NO;

    return previous_node;
    }

/*-h- static GENERIC_LIST *hash_list_insert( GENERIC_LIST *list, TEXT *string, BOOL *added, TEXT * *result ) 
 * 
 *       *list   - The list to search/add the string to.
 *       *string - The string to search/add 
 *       *added  - Returns YES if we just added this string.
 *       *result - Returns the string stored in the database
 *                 (just added or otherwise)
 *
 * This function searches the 'list' for the 'string'.  If a match is
 * not found, then the string is added and 'added' is set to YES.  Otherwise,
 * 'added' is unaffected.  In any case, the unique instance of the
 * string is returned in 'result'.  This function returns the head of the list.
 */
static GENERIC_LIST *hash_list_insert(GENERIC_LIST *list, const char *string, BOOL *added, TEXT **result)
    {
    GENERIC_LIST *returned_list = NULL;
    BOOL         is_present = NO;
    GENERIC_LIST *new_guy = NULL;
    TEXT         *local_buf = NULL;

    returned_list = find_string_in_hash_table ( list, string, &is_present );

    if ( is_present )
        {
        if( added )             *added = NO; 
        *result = (TEXT *) list_data( returned_list );
        }
    else
        {            
        if( added )             *added = YES; 

        /* If returned_list is not NULL, then the addition is to 
         * be made in the middle or at the end of the list.  In that
         * case, the node before the addition must point to the addition.
         */
        if ( returned_list )
            {
            local_buf = (TEXT *) strdup (string);
            new_guy = list_add( returned_list->next, local_buf );
            returned_list->next = new_guy;
            }            

        /* If it is NULL, it is the head of the list */
        else
            {
            local_buf = (TEXT *) strdup (string);
            new_guy = list_add ( list, local_buf );
            list = new_guy;
            }

        *result = (TEXT *) list_data( new_guy );
        }
    return list;
    }
        


