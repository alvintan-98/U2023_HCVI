/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/*
 *  inv_iu_database.c - The functions which manage the inventory iu database
 *
 *  Revision History:
 *
 *  99-09-03    yux     Initialize some data to prevent UMR error
 *  98-01-08    pk      comment out call to clear_tc_database_cache(), per gjr
 *  96-10-10    gjr     created
 */

/*
 * Data Structures 
 * 
 *       The IU database will consist of several nested data structures.
 *       A schematic of the layers of structures is as follows: 
 * 
 * 
 *       iu_database
 *           |
 *           +-head_node [IU_BUCKETS]    |- IU_DATABASE struct
 *               |    
 *               +-iu_name               |
 *               |                       |
 *               +-complete_chan         |- IU_DATA struct
 *               |                       |   
 *               +-first_board           |
 *                   |
 *                   +-board             |
 *                   |                   |- BOARD_LIST struct
 *                   +-channels          |
 */

/*********************************************************************************************/
/* Big Revision: Process Model Change
 *
 * This file was used by TCIF inventory, a copy of the inventory database was sent to TC to be
 * used at runtime.
 *
 * With the "Process Model Change" project, TCIF is removed and this code becomes part of TC.
 * So this database will be directly used by TC. The database that was used by TC (tc_iudb) was
 * very similar to this database, with the exception that this database uses CHAN_SET to store
 * channel set while the TC one used TC_STACK_SET to store it and although these two SETs are
 * almost the same, their use model is very different; it was in this file that the CHAN_SET
 * format is converted into TC_STACK_SET before sending down to TC for it to build it's version
 * of database.
 *
 * We'll internally keep TC to use the CHAN_SET format unless a TC_STACK_SET is required (i.e.
 * to push onto TC stack).
 *
 * Yufeng Xiong       06/17/2002
 *********************************************************************************************/


#include  <stdlib.h>
#include <stdio.h>
#include  <sys/param.h>

#include "include/sts.hxx"
#include "include/proc_args.hxx"
#include "inv_iu_database.h"
#include "inv_hash.h"               /* |- These support the general tools */



/* static consts of the IU database */

#define WD_LIMIT 60
#define IU_BUCKETS        53        /* any relatively prime number */

#define GET_HASH_BUCKET(iu_name)  ((WORD) ( (uintptr_t) (iu_name)  % IU_BUCKETS ))

/* static structs of the IU database */

/* The IU_DATABASE struct stores an entire IU database.  This allows for
 * multiple databases.
 */
typedef struct iu_database
    {
    GENERIC_LIST       *head_node[ IU_BUCKETS ]; /* address of 1st IU.
                                                  * IU_BUCKETS is the number of
                                                  * hash buckets
                                                  */
    } IU_DATABASE;


/************************************************************************
 * GLOBAL VARIABLE -  Declare a database pointer for each head
 *                    Note that head_database[0] is reserved for later
 *                    use.
 ************************************************************************/
static IU_DATABASE *head_database  = {NULL};
                                               //  { {NULL} };    


/************************************************************************
 * static FUNCTION PROTOTYPES 
 ************************************************************************/
static VOID iu_board_free ( IU_DATA_BOARD *iu_board  );
static VOID iu_free( IU_DATA *iu  );

//this will be removed later
static BOOL convert_one_iu_to_tc_format ( IU_DATA *iu);

/*-h- IUDB_HANDLE iudb_create (VOID)
 * 
 *  This function creates a new IU database by calloc'ing a pointer
 *  to the database.  It returns a pointer, IUDB_HANDLE.  This is
 *  the pointer to the private IU_DATABASE structure which only the 
 *  IU database access functions work with directly.  If the calloc
 *  fails, NULL will be returned.
 */
IUDB_HANDLE iudb_create (VOID)
    {
    IUDB_HANDLE database_handle = NULL;  /* IUDB_HANDLE is a pointer */

    database_handle = (IUDB_HANDLE) calloc ( 1, sizeof (IU_DATABASE) );

    if ( ! database_handle )
        {
        STS sts = STS_DIE;
        sts.error ( INVENTORY_STS, (TEXT *)"TCIF out of memory, calloc failed\n" );
        }
           
    return database_handle;
    }



/*-h- VOID iudb_free(IUDB_HANDLE which_db) 
 * 
 *       *which_db - The database to free
 *
 * Free all storage associated with an IU database.
 */
VOID iudb_free(IUDB_HANDLE which_db)
    {
    INT          n;
    IU_DATABASE  *database = (IU_DATABASE *) which_db;
    GENERIC_LIST *next;
    IU_DATA      *iu;

    /* If there is a database, for each head node, free the 
     * linked list of IU data.  Then free the database itself.
     */
    if ( database )
        {
        for ( n = 0; n < IU_BUCKETS ; n++ )
            {
            if (database->head_node[n])
                {
                next = database->head_node[n];
        
                while ( next )
                    {
                    iu = (IU_DATA *) list_data ( next );
                    iu_free ( iu );   
                    next = list_del ( next );
                    }

                database->head_node[n] = ( GENERIC_LIST *) NULL;
                }
            }
        free ( database );
        }

    }


/*-h- IU_DATA *alloc_new_iu ( VOID ) 
 * 
 * This function allocates and initializes an entirely new IU. 
 */
IU_DATA *alloc_new_iu ( VOID )
    {
    IU_DATA    *new_iu_data;

    new_iu_data = (IU_DATA *) calloc ( 1, sizeof ( IU_DATA ) );
    if ( ! new_iu_data )   return NULL;

    new_iu_data->complete_chan = cs_create ( FALSE );
    if ( ! new_iu_data->complete_chan )
        {
        free ( new_iu_data );
        return NULL;
        }

    new_iu_data->iu_name = NULL;
    new_iu_data->first_board = NULL;
    return new_iu_data;
    }

/*-h- IU_DATA_BOARD *alloc_new_iu_data_bd (VOID) 
 * 
 *  This function allocates and initializes a new instance of the IU_DATA_BOARD
 *  struct
 */
IU_DATA_BOARD *alloc_new_iu_data_bd (VOID)
    {
    IU_DATA_BOARD *new_data_bd;

    new_data_bd = (IU_DATA_BOARD *) calloc ( 1, sizeof ( IU_DATA_BOARD ) );
    if ( ! new_data_bd )   return NULL;

    new_data_bd->channels = cs_create ( FALSE );
    if ( ! new_data_bd->channels )
        {
        free ( new_data_bd );
        return NULL;
        }
    return new_data_bd;
    }


/*-h- BOOL merge_iu_entries ( IU_DATA *merge_to, IU_DATA *copy_from ) 
 * 
 *       *merge_to  - The entry to merge to
 *       *copy_from - The entry to copy from
 *
 *  This function works similarly to a copy, except that the merge-to
 *  entry already has some data.  The method here is to copy all the boards
 *  to the merge iu, and then weed out boards that are identical.
 */
BOOL merge_iu_entries ( IU_DATA *merge_to, IU_DATA *copy_from )
    {
    GENERIC_LIST  *bd_list;
    GENERIC_LIST  *bd_list_inner;
    IU_DATA_BOARD *bd;
    IU_DATA_BOARD *bd_inner;

    if ( ( ! merge_to )                 ||
         ( ! copy_from )                ||
         ( strcmp ( merge_to->iu_name, copy_from->iu_name ) ) )
         {
         return FALSE;
         }

    if ( ! iu_copy ( merge_to, copy_from ) )  return FALSE;

    /* Weed out the same boards */
    for ( bd_list = merge_to->first_board;
          bd_list != NULL;
          bd_list = list_next (bd_list) )
        {
        bd = (IU_DATA_BOARD *) list_data ( bd_list ); 
        for ( bd_list_inner = list_next ( bd_list );
              bd_list_inner != NULL;
              bd_list_inner = list_next (bd_list_inner) )
            {
            bd_inner = (IU_DATA_BOARD *) list_data ( bd_list_inner );

            /* If the two boards are equal, consolidate the channels and remove
             *  the more rearward list item
             */
            if ( bd->board == bd_inner->board )
                {
                cs_copy ( bd->channels, bd_inner->channels );
                bd_list_inner = list_del ( bd_list_inner );
                if ( ! bd_list_inner )   break;   /* end of the list */
                }
            }
        }
    return TRUE;
    }
       
         

/*-h- BOOL iu_copy ( IU_DATA *copy_to, IU_DATA *copy_from ) 
 * 
 *       *copy_to   - What to copy to
 *       *copy_from - What to copy from
 *
 *  This function copies the contents of one IU to another.
 */
BOOL iu_copy ( IU_DATA *copy_to, IU_DATA *copy_from )
    {
    GENERIC_LIST  *bd_list;
    IU_DATA_BOARD *new_bd;
    
    if ( ( ! copy_to ) || ( ! copy_from ) ) return FALSE;

    copy_to->iu_name = str2inv ( copy_from->iu_name, NULL );
    cs_copy ( copy_to->complete_chan, copy_from->complete_chan );

    for ( bd_list = copy_from->first_board;
          bd_list != NULL;
          bd_list = list_next (bd_list) )
        {
        new_bd = alloc_new_iu_data_bd ();
        if ( ! new_bd )   return FALSE;
        bd_copy ( new_bd, (IU_DATA_BOARD *) list_data ( bd_list ) );
        copy_to->first_board = list_add ( copy_to->first_board, new_bd );
        }
    return TRUE;
    }

/*-h- BOOL bd_copy ( IU_DATA_BOARD *copy_to, IU_DATA_BOARD *copy_from ) 
 * 
 *       *copy_to   - What to copy to
 *       *copy_from - What to copy from
 * 
 *  This function copies one IU_DATA_BOARD to another
 */
BOOL bd_copy ( IU_DATA_BOARD *copy_to, IU_DATA_BOARD *copy_from )
    {
    if ( ( ! copy_to ) || ( ! copy_from ) ) return FALSE;

    copy_to->board = copy_from->board;
    cs_copy ( copy_to->channels, copy_from->channels );
    return TRUE;
    }
    
/*-h- VOID iu_free( IU_DATA *iu  ) 
 * 
 *   iu - The IU to free
 *
 * Free all storage associated with an IU.
 */
VOID iu_free( IU_DATA *iu  ) 
    {
    GENERIC_LIST   *next;
    IU_DATA_BOARD  *iu_board;
    
    /* If the IU exists, free the complete channel set.  Then
     * free the linked list of boards that make it up.  Finally, 
     * free the IU itself.
     */
    if ( iu )
        {
        cs_destroy ( iu->complete_chan );

        if ( iu->first_board )
            {
            next = iu->first_board;
            
            while ( next )
                {
                iu_board = (IU_DATA_BOARD  *) list_data ( next );
                iu_board_free ( iu_board );
                next = list_del ( next );
                }

            iu->first_board = ( GENERIC_LIST *) NULL;
            }
        free ( iu );
        }        
    }


/*-h- VOID iu_board_free( IU_DATA_BOARD *iu_board  ) 
 * 
 *   iu_board - the board to free
 *
 * Free all storage associated with a board in an IU.
 */
VOID iu_board_free( IU_DATA_BOARD *iu_board )
    {
    if ( iu_board )
        {
        cs_destroy ( iu_board->channels );
        free ( iu_board );
        }
    }        


/*-h- BOOL iudb_append_iu( IU_DATA *iu, IUDB_HANDLE which_db ) 
 * 
 *       iu       - The IU to append.
 *       which_db - The database to append the IU to.
 *
 *  This function appends an IU to the given IU database.  If the IU already
 *  exists, then the function appends the new info to the iu.  If not, then
 *  a new instance of IU_DATA is created and the input iu is copied to it.
 *  False is returned if there is a problem.
 */
BOOL iudb_append_iu( IU_DATA *iu, IUDB_HANDLE which_db ) 
    {
    WORD         hash_bucket;
    IU_DATA      *iu_is_present;
    IU_DATA      *iu_to_add;
    IU_DATABASE  *iu_database;
    GENERIC_LIST *iu_list;
    
    if ( (! iu) || (! which_db) )
        {
        return FALSE;
        }        
   
    iu_is_present = iudb_get_iu ( iu->iu_name, which_db );

    if ( iu_is_present )                              
        {
        merge_iu_entries ( iu_is_present, iu );
        }
    else
        {
        iu_to_add = alloc_new_iu ();
        if ( ! iu_to_add )                  return FALSE;
        if ( ! iu_copy ( iu_to_add, iu ) )
            {
            free ( iu_to_add );
            return FALSE;
            }
        hash_bucket = GET_HASH_BUCKET (iu->iu_name);
        iu_database = (IU_DATABASE *) which_db;
        iu_list = iu_database->head_node[hash_bucket];
        iu_list = list_add( iu_list, (VOID *) iu_to_add);
        iu_database->head_node[hash_bucket] = iu_list;
        }
    
    return TRUE;
    }


/*-h- BOOL iudb_add_iu( IU_DATA *iu, IUDB_HANDLE which_db ) 
 * 
 *       iu       - The IU to add.
 *       which_db - The database to add the IU to.
 *
 *  This function adds an IU to the given IU database.  If the IU already
 *  exists, then the function returns NO and the database is not modified.
 *  If the IU does not already exist, then the function return YES and the
 *  IU_DATA instance 'iu' is added to the database.
 */
BOOL iudb_add_iu( IU_DATA *iu, IUDB_HANDLE which_db ) 
    {
    WORD        hash_bucket;
    IU_DATA     *iu_is_present;
    IU_DATABASE *iu_database;

    if ( (! iu) || (! which_db) )
        {
        return NO;
        }        

    iu_is_present = iudb_get_iu ( iu->iu_name, which_db );

    if ( iu_is_present )                              
        {
        return NO;
        }

    hash_bucket = GET_HASH_BUCKET (iu->iu_name);
        
    iu_database = (IU_DATABASE *) which_db;

    iu_database->head_node[hash_bucket] = 
                 list_add( iu_database->head_node[hash_bucket], (VOID *) iu);
    return YES;
    }

/*-h- BOOL iudb_del_iu( TEXT * iu, IUDB_HANDLE which_db ) 
 * 
 *       *iu      - The name of the IU to delete
 *       which_db - The database to delete the IU from
 *
 * This routine deletes the iu named 'iu' from the database 'which_db'.
 * Returns boolean success of operation (was 'iu' deleted?).
 */
BOOL iudb_del_iu( TEXT * iu, IUDB_HANDLE which_db )
    {
    WORD         hash_bucket;
    IU_DATABASE  *iu_database;
    GENERIC_LIST *current_iu;
    GENERIC_LIST *prev;
    IU_DATA      *iu_buffer;

    if ( (! iu) || (! which_db) )
        {
        return NO;
        }        

    hash_bucket = GET_HASH_BUCKET (iu );
        
    iu_database = (IU_DATABASE *) which_db;

    if( iu_database->head_node[hash_bucket] == (GENERIC_LIST *) NULL  )
        {
        return NO;
        }

    /* Walk down the list of nodes in this bucket, looking for nodes
     * which have the same iu_name as the one we're looking for.
     *
     * This loop exits under the following conditions:
     *
     * 1) Match is found:
     *  A) Match was first node in list
     *  B) Match was other node in list
     * 2) Match was not found:
     *  A) curr == NULL
     *
     * When a match is found, 'iu_buffer' is freed and the
     * list is modified.
     */
    current_iu = iu_database->head_node[hash_bucket];
    prev = current_iu;
    while ( current_iu != (GENERIC_LIST *) NULL )
        {
        iu_buffer = (IU_DATA *) list_data( current_iu );

        if ( iu_buffer )
            {
            if ( iu_buffer->iu_name == iu ||  //compare pointer address
                 strcmp(iu_buffer->iu_name, iu) == 0) //compare string
                break;   /* We have a match */
            }

        prev = current_iu;
        current_iu = list_next(current_iu);
        }    
          
    if( current_iu == (GENERIC_LIST *) NULL ) /* Ran off the end of the list */
        {
        return NO;
        }
    else if( prev == current_iu ) /* Must delete first node */
        {
        iu_free( iu_buffer );
        iu_database->head_node[ hash_bucket ] =
            list_del( iu_database->head_node[ hash_bucket ] );
        }
    else /* Found a node in the middle of the list we need to delete */
        {
        iu_free( iu_buffer );  
        prev->next = list_del( current_iu );
        }
    return YES;
    }

/*-h- IU_DATA *iudb_get_iu( TEXT * iu_name, IUDB_HANDLE which_db ) 
 * 
 *       iu_name   - The name of the IU to retrieve.
 *       which_db  - The pointer to the database to search for the IU in.
 *
 * Searches the IU database for the given IU and returns the IU if it
 * was found.  If it was not found, NULL is returned
 */
IU_DATA *iudb_get_iu(const char *iu_name, IUDB_HANDLE which_db)
    {
    WORD          hash_bucket;
    GENERIC_LIST  *next;
    IU_DATA       *iu;
    IU_DATABASE   *database;

    hash_bucket = GET_HASH_BUCKET (iu_name);

    if ( ! which_db )
        {
        return NULL;
        }

    database = (IU_DATABASE *) which_db;

    next =  database->head_node [hash_bucket];

    while ( next )
        {
        iu = (IU_DATA *) list_data( next );
    
        if ( iu )
            {
            if ( iu->iu_name == iu_name)  //compare pointer address(in hash table)
                {
                return iu;
                }
            }

        next =  list_next ( next );         /* keep on walkin' */
        } 

    return NULL;
    }


/*-h- GENERIC_LIST *iudb_get_iu_list( IUDB_HANDLE which_db ) 
 * 
 *       which_db  - The pointer to the database to search for the IU in.
 *
 *  This routine copies all the IU pointers in the specified database to 
 *  a single list.  It returns the pointer to the list if the database exists.
 *  It returns NULL if the database is not present.
 */
GENERIC_LIST *iudb_get_iu_list( IUDB_HANDLE which_db ) 
    {
    WORD          hash_bucket;
    GENERIC_LIST  *next;
    GENERIC_LIST  *iu_list = NULL;
    IU_DATA       *iu;
    IU_DATABASE   *database;

    database = (IU_DATABASE *)which_db;

    if ( ! database )
        {
        return NULL;
        }
        
    for ( hash_bucket = 0; hash_bucket < IU_BUCKETS; hash_bucket++ )
        {
        if ( database->head_node [ hash_bucket ] )
            {
            next =  database->head_node [hash_bucket];

            while ( next )
                {
                iu = (IU_DATA *) list_data( next );

                iu_list = list_add ( iu_list, (VOID *) iu );
                next =  list_next ( next );         /* keep on walkin' */
                } 
            }
        }

    return iu_list;
    }


/*-h- BOOL init_head_database ( COUNT head )
 * 
 *  head - the head number to be initialized
 *
 *  This initializes the pointers to the specific IU database on the head
 *  that is present in the system at the time that the hw_prober is run.
 */
BOOL init_head_database  ( )
    {
    /* The database shouldn't already exist.  If it does, then
     * free it.
     */
    if ( head_database )
        {
        iudb_free ( head_database );
        head_database = ( IU_DATABASE * ) NULL;   
        }

    head_database = ( IU_DATABASE *) iudb_create();

    return TRUE;
    }
    


/*-h-  IUDB_HANDLE get_iu_database ( COUNT head ) 
 * 
 *   head       - The head number
 * 
 * This function returns the handle of the iu database corresponding to 
 * the specified head if it exists, and errs if it doesn't.  Note that
 * head_database [0] is reserved for possible later use.
 */
IUDB_HANDLE get_iu_database ()
    {
    return head_database;
    }


/*-h- BOOL convert_iu_database_to_tc_format (  ) 
 * 
 *   This function ships the iu database for the specified head
 *   to the TC.  It only ships out the IU name and the complete chans.
 */
BOOL convert_iu_database_to_tc_format ()
    {
    IUDB_HANDLE  which_iudb;
    GENERIC_LIST  *next;
    IU_DATA      *iu;
    IU_DATABASE   *database;
    BOOL         status = TRUE;
    WORD          hash_bucket = 0;

    /* Get the pointer to the TCIF database for the head */
    which_iudb = get_iu_database ();
    if ( ! which_iudb )  return FALSE;

    database = (IU_DATABASE *)which_iudb;

    //we'll directly use the linked list of the IU database instead of create a new list
    //and then destroy as what was done before
    for ( hash_bucket = 0; hash_bucket < IU_BUCKETS; hash_bucket++ )
        {
        if ( database->head_node [ hash_bucket ] )
            {
            next =  database->head_node [hash_bucket];

            while ( next )
                {
                iu = (IU_DATA *) list_data( next );
                if ( ! convert_one_iu_to_tc_format ( iu) )  return FALSE;
                next =  list_next ( next );         /* keep on walkin' */
                } 
            }
        }

    return TRUE;
    }


/*-h- static BOOL send_iu_to_tc ( IU_DATA *iu) 
 * 
 *       *iu - The iu to send to the TC
 * 
 */
static BOOL convert_one_iu_to_tc_format ( IU_DATA *iu)
    {
    BOOL         status = FALSE;
    TC_STACK_SET alloc_set = {0, NULL}; //initialize to prevent UMR
    const char   *iu_name = NULL;

    if ( ( ! iu ) || ( ! iu->iu_name )  ||
         ( ! iu->complete_chan ) || ( 0 == iu->complete_chan->setlen) ) 
        {
        return FALSE;
        }
    
    iu_name = iu->iu_name;
    
    /* Convert the inventory format for sets into the TC format */
    chan_set_to_tc_stack_set ( iu->complete_chan, &alloc_set );

    if ( debug_inventory )
        {
        TEXT         chan_str[WD_LIMIT + 1];
        printf ( "Send TC IU database: IU %s, Chan len %d, Chans %s\n",
                 iu_name, alloc_set.set_size,
                 ltx_settoa ( chan_str, WD_LIMIT, alloc_set) );
        }

    free(alloc_set.set_data); // free the memory used in alloc_set

    //status = call_tc_inv_add_iu(iu_name, alloc_set);

    //free the memory used in alloc_set, or we can change the call_tc_inv_add_iu to
    //directly copy the allocated "TC_STACK_SET", instead of making a copy of this
    //and then we free the memory here
    
    return (status);
    }
    
