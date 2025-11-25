/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */

/* inv_conf_util_iu_data.c : Functions for using the IU_DATA and
 *                           IU_DATA_BOARD structs.
 *
 * Revision History:
 * 97-01-24  tbuswell  Changed to use board_database_display_handle()
 * 96-10-22  tbuswell  Changed because cs_display() no longer outputs a \n
 * 96-10-21  tbuswell  Fixed to work with g++ (added casts)
 * 96-10-15  tbuswell  Created.
 *
 */
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <signal.h>
#include <sys/types.h>
#include "inv_conf_util_iu_data.h"

#include	<vector>
#include	<string>

// lc-comp/core/testerbus
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"       // Core::Resource::Instrument

using namespace LTXC;

/*-h- IU_DATA *iudata_create(TEXT * name) 
 * 
 *       name - The name for the new IU
 *
 * Return a new instance of the IU_DATA structure with 'name'.
 * Complete channels is empty, and so is the list of boards.
 */
IU_DATA *iudata_create(const char * name)
    {
    IU_DATA *ret = (IU_DATA *) malloc( sizeof( IU_DATA ) );

    if( ! ret )
        {
        exit(1); 
        }

    ret->iu_name = name;
    ret->complete_chan = cs_create(NO);
    ret->first_board = (GENERIC_LIST *) NULL;

    return ret;
    }

/*-h- VOID iudata_destroy(IU_DATA *iu) 
 * 
 *       *iu - The IU instance to destroy.
 *
 * Free all storage associated with an instance of the IU_DATA structure.
 */
VOID iudata_destroy(IU_DATA *iu)
    {
    GENERIC_LIST *i;
    
    cs_destroy( iu->complete_chan );

    for( i = iu->first_board; i != NULL; i = list_del( i ) )
        {
        iudata_board_destroy( (IU_DATA_BOARD *) list_data( i ) );
        }

    free( iu );
    }

/*-h- CHAN_SET *iudata_get_channels(IU_DATA *iu) 
 * 
 *       *iu - The IU to examine.
 *
 * Return the complete channels for the given IU.
 */
CHAN_SET *iudata_get_channels(IU_DATA *iu)
    {
    if( iu )
        return iu->complete_chan;
    else
        return (CHAN_SET *) NULL;
    }

/*-h- GENERIC_LIST *iudata_get_boards(IU_DATA *iu) 
 * 
 *       *iu - The IU to examine.
 *
 * Return the list of boards used by the given IU.
 */
GENERIC_LIST *iudata_get_boards(IU_DATA *iu)
    {
    if( iu )
        return iu->first_board;
    else
        return (GENERIC_LIST *) NULL;
    }

/*-h- TEXT * iudata_get_name(IU_DATA *iu) 
 * 
 *       *iu - The IU to examine.
 *
 * Return the name of the given IU.
 */
const char *iudata_get_name(IU_DATA *iu)
    {
    if( iu )
        return iu->iu_name;
    else
        return (TEXT *) NULL;
    }




/*-h- GENERIC_LIST *iudata_list_insert(GENERIC_LIST *list, IU_DATA_BOARD *data) 
 * 
 *       *list - The list to add 'data' to.
 *       *data - The data.
 *
 * A specialized wrapper around 'list_add()' that inserts the elements
 * ordered according to the board handles.  If it encounters a board
 * handle that it already has, it updates the channel set for that board.
 */
static GENERIC_LIST *iudata_list_insert(GENERIC_LIST *list, IU_DATA_BOARD *data)
    {
    IU_DATA_BOARD *ldata;
    
    if( list == NULL )
        return list_add( list, data );
    else
        ldata = (IU_DATA_BOARD *) list_data( list );
    
    if( ldata->board > data->board )
        {
        /* We don't have the board.  Add it to the list */
        GENERIC_LIST *ret = list_add( list, data );
        return ret;
        }
    else if( ldata->board == data->board )
        {
        /* We've already got the board.  Modify existing channels */
        cs_op( ldata->channels, OR, data->channels, ldata->channels );
        /* Throw away the (unneeded) new board. */
        iudata_board_destroy( data );
        return list;
        }
    else
        {
        /* We don't know if we have it yet.  Keep going */
        list->next = iudata_list_insert( list->next, data );
        return list;
        }
    }


/*-h- VOID iudata_add_board( IU_DATA *iu, IU_DATA_BOARD *board ) 
 * 
 *       *iu    - The IU to modify
 *       *board - The board to add to the list.
 *
 * Add a board to the list of boards for this IU.
 */
VOID iudata_add_board( IU_DATA *iu, IU_DATA_BOARD *board )
    {
    iu->first_board = iudata_list_insert( iu->first_board, board );
    }


/*-h- static VOID iudata_merge_board_lists( IU_DATA *op_a, IU_DATA *op_b, IU_DATA *result) 
 * 
 *       *op_a   - Operand A
 *       *op_b   - Operand B
 *       *result - Destination.
 *
 * Places boards in both operands into result.
 */
static VOID iudata_merge_board_lists( IU_DATA *op_a, IU_DATA *op_b,
                                       IU_DATA *result)
    {
    GENERIC_LIST *i;
    
    /* Wipe out the current list of boards */
    if( (result != op_a) && (result != op_b) )
        while( result->first_board )
            {
            iudata_board_destroy( (IU_DATA_BOARD *)
                                  list_data( result->first_board ) );
            result->first_board = list_del( result->first_board );
            }
    
    /* Copy operand A's list of boards */
    if( result != op_a )
        for(i = op_a->first_board; i != NULL; i = i->next )
            iudata_add_board( result, iudata_board_copy( (IU_DATA_BOARD *)
                                                         list_data( i ) ) );
    
    /* Copy operand B's list of boards */
    if( result != op_b )
        for(i = op_b->first_board; i != NULL; i = i->next )
            iudata_add_board( result, iudata_board_copy( (IU_DATA_BOARD *)
                                                         list_data( i ) ) );
    }


/*-h- BOOL iudata_op(IU_DATA *op_a, IU_DATA_OP operation, IU_DATA *op_b, IU_DATA *result) 
 * 
 *       *op_a    - The first operand
 *       operation - The operator
 *       *op_b    - The second operand
 *       *result  - Where the result will be placed.
 *
 * Perform various set operations on the two operands.  The result of
 * the operation is placed in 'result'.  The boolean return value
 * indicates if 'result' has at least one channel complete.
 */
BOOL iudata_op(IU_DATA *op_a, IU_DATA_OP operation,
                      IU_DATA *op_b, IU_DATA *result)
    {
    BOOL ret;

    switch(operation)
        {
        case UNION:
            ret = cs_op( op_a->complete_chan, OR, op_b->complete_chan,
                         result->complete_chan);
            iudata_merge_board_lists( op_a, op_b, result );
            break;
        case INTERSECT:
            ret = cs_op( op_a->complete_chan, AND,op_b->complete_chan,
                         result->complete_chan);
            iudata_merge_board_lists( op_a, op_b, result );
            break;
        case EITHER_OR:
            {
            INT a = cs_last( op_a->complete_chan );
            INT b = cs_last( op_b->complete_chan );
            
            /* If only one of the operands had non-nill values (which
             * is what we want), then effectively copy the valid argument
             * to the result.
             */
            ret = cs_op( op_a->complete_chan, XOR,
                         op_b->complete_chan,
                         result->complete_chan );
            iudata_merge_board_lists( op_a, op_b, result );

            if( a && b )
                {
                fprintf(stderr, 
                        "Inventory Rules Error: %s\n",
                        "EITHER_OR attempted when both operands non-nil");
                fprintf(stderr, "OPERAND A:\n");
                iudata_display ( stdout, op_a);
                fprintf(stderr, "OPERAND B:\n");
                iudata_display ( stdout, op_b);
                fprintf(stderr, "RESULT:\n" );
                iudata_display( stdout, result);
                /* From this point on, you've got garbage on your hands */
                }
            }
            break;
        default:
            fprintf(stderr, "Invalid operation: %d in iudata_op()\n",
                    operation);
            break;
        }

    return ret;
    }

/*-h- COUNT iudata_next_channel( IU_DATA *iu ) 
 * 
 *       *iu - The IU to examine.
 *
 * For sequential setting of channels in an IU, return the next
 * channel that should be set for this IU.
 */
COUNT iudata_next_channel( IU_DATA *iu )
    {
    if( iu )
        return cs_last( iu->complete_chan ) + 1;
    else
        return 1;
    }


/*-h- IU_DATA *iudata_copy(IU_DATA *iu) 
 * 
 *       *iu - The IU to copy.
 *
 * Create a duplicate of the the given IU.  Everything is
 * copied (the returned object does not share any pointers with
 * the original)
 */
IU_DATA *iudata_copy(IU_DATA *iu)
    {
    IU_DATA *ret = iudata_create( iu->iu_name );
    GENERIC_LIST *i;
    
    cs_op(ret->complete_chan, OR, iu->complete_chan,
          ret->complete_chan );

    for( i=iu->first_board; i != NULL; i = list_next(i) )
        {
        iudata_add_board( ret, iudata_board_copy( (IU_DATA_BOARD *)
                                                  list_data(i) ) );
        }

    return ret;
    }

/*-h- VOID iudata_add_single_channel( IU_DATA *iu, WORD chan ) 
 * 
 *       *iu - The IU to add the channels to.
 *       *cs - The channel to add.  Note the singular.
 *
 * Adds a single channel to the IU and all the boards in the IU
 */
VOID iudata_add_single_channel( IU_DATA *iu, WORD chan )
    {
    GENERIC_LIST *i;
    CHAN_SET *c;
    
    cs_set(iu->complete_chan, chan);
    for( i = iu->first_board; i != NULL; i = list_next( i ) )
        {
        c = iudata_board_get_channels( (IU_DATA_BOARD *) list_data( i ) );
        cs_set( c, chan );
        }
    }


/*-h- VOID iudata_set_channels( IU_DATA *iu, CHAN_SET *cs ) 
 * 
 *       *iu - The IU to modify the channels for.
 *       *cs - The replacement channels set.
 *
 * Change all the channel sets (complete_chan and all the channel
 * sets for each of the boards) to have copies of 'cs'.
 */
VOID iudata_set_channels( IU_DATA *iu, CHAN_SET *cs )
    {
    if( iu && cs )
        {
        GENERIC_LIST *i;
        CHAN_SET *c;
    
        cs_destroy(iu->complete_chan);
        iu->complete_chan = cs_create( NO );
        cs_op(iu->complete_chan, OR, cs, iu->complete_chan);
        
        for( i = iu->first_board; i != NULL; i = list_next( i ) )
            {
            c = cs_create(NO);
            cs_op( c, OR, cs, c);
            iudata_board_set_channels( (IU_DATA_BOARD *) list_data(i), c);
            }
        }
    }

/*-h- IU_DATA_BOARD *iudata_board_create(BDB_REF brd) 
 * 
 *       brd - The handle of the board this struct wraps.
 *
 * Create an instance of the IU_DATA_BOARD structure.
 */
IU_DATA_BOARD *iudata_board_create(BDB_REF brd)
    {
    IU_DATA_BOARD *ret = (IU_DATA_BOARD *) malloc( sizeof( IU_DATA_BOARD ) );


    if( ! ret )
        {
        exit(1);
        }

    ret->board = brd;
    ret->channels = cs_create(NO);
    return ret;
    }

/*-h- VOID iudata_board_destroy(IU_DATA_BOARD *brd) 
 * 
 *       *brd - The instance to destroy.
 *
 * Free all storage associated with an instance of the IU_DATA_BOARD
 * structure.
 */
VOID iudata_board_destroy(IU_DATA_BOARD *brd)
    {
    cs_destroy( brd->channels );
    free( brd );
    brd = NULL;
    }


/*-h- BDB_REF iudata_board_get_board(IU_DATA_BOARD *brd) 
 * 
 *       *brd - The board to inspect
 *
 * Return the name for this board.
 */
BDB_REF iudata_board_get_board(IU_DATA_BOARD *brd)
    {
    return (brd) ? brd->board : 0;
    }

/*-h- CHAN_SET *iudata_board_get_channels(IU_DATA_BOARD *brd) 
 * 
 *       *brd - The board to inspect
 *
 * Return the channels this board is used on.
 */
CHAN_SET *iudata_board_get_channels(IU_DATA_BOARD *brd)
    {
    return (brd) ? brd->channels : (CHAN_SET *) NULL;
    }


/*-h- VOID iudata_board_set_channels(IU_DATA_BOARD *brd, CHAN_SET *chans) 
 * 
 *       *brd   - The board to modify
 *       *chans - The new channel set.
 *
 * Modify the channels this board is used on.  The 'chans' channels will
 * be used instead of the existing channels.
 */
VOID iudata_board_set_channels(IU_DATA_BOARD *brd, CHAN_SET *chans)
    {
    if( brd )
        {
        if( brd->channels && ( brd->channels != chans ) )
            cs_destroy( brd->channels );
        brd->channels = chans;
        }
    }

/*-h- IU_DATA_BOARD *iudata_board_copy(IU_DATA_BOARD *brd) 
 * 
 *       *brd - The instance to copy.
 *
 * Create a copy of an existing IU_DATA_BOARD structure.
 */
IU_DATA_BOARD *iudata_board_copy(IU_DATA_BOARD *brd)
    {
    IU_DATA_BOARD *ret = iudata_board_create(brd->board);
    cs_op(ret->channels, OR, brd->channels, ret->channels);
    return ret;
    }


/*-h- VOID iudata_display( FILE *output, IU_DATA *iu) 
 * 
 *       *iu - The IU to display.
 *
 * Dump the IU to stdout in a semi-readable format.
 */
VOID iudata_display( FILE *output, IU_DATA *iu)
    {
    bool bAcceptableCrate = false;
    GENERIC_LIST *i;
    
	BOOL zero_based = FALSE;
	GENERIC_LIST *bds;
	for( bds = iu->first_board; ( bds != NULL ) && ( zero_based != TRUE ); bds = list_next(bds) )
	{
		BDB_REF  board = ((IU_DATA_BOARD *) list_data(bds))->board;
		NAME_FILTER_ENTRY  *name_filter;

		/* Set a pointer to the database entry indexed by the handle */
		SLOT_DATA *board_record = get_slot((board >> BDB_REF_CRATE_SHIFT) & CRATE_NUM_MASK, board & SLOT_NUM_MASK);
		if( board_record )
		{
			name_filter = board_record->name_filter;
		}
		else
		{
			name_filter = (NAME_FILTER_ENTRY  *)NULL;
		}

		int	crateNum = (board >> BDB_REF_CRATE_SHIFT) & CRATE_NUM_MASK;
		switch( crateNum )
		{
			case	 68	:		//	X series zero based for digital only else one based
			case	100	:
			case	101	:
			{
                bAcceptableCrate = true;
				if ( strncmp( "digital", name_filter->filter, 7 ) == 0 )
				{
					if ( (strcmp( "digital", iu->iu_name ) == 0) || (strcmp( "ddp", iu->iu_name ) == 0) )
					{
						zero_based = TRUE;
					}
					if ( (strncmp( "fx", iu->iu_name, 2 ) == 0) 
							&& (strcmp( "fx1_tmu", iu->iu_name ) != 0)
							&& (strcmp( "fx1_cbit", iu->iu_name ) != 0) )
					{
						zero_based = TRUE;
					}
				}
				break;
			}

			case	104	:		//	Diamond always zero based
			case	105	:
			{
                bAcceptableCrate = true;
				if ( strncmp( "digital", name_filter->filter, 7 ) == 0 )
				{
					zero_based = TRUE;
				}
				break;
			}
		}
	}
					
    if (!bAcceptableCrate)
        return;
    fprintf ( output, "\n\tName          : %s\n", iu->iu_name );
    fprintf ( output, "\tComplete Chan : ");
    cs_display( output, iu->complete_chan, zero_based );
    fprintf ( output, 
              "\n------------------------------------------------- BOARDS ------------------------------------------------");
    board_database_display_header ( output );
    for( i = iu->first_board; i != NULL; i = list_next(i) )
        {
        board_database_display_bdb_ref( output, ((IU_DATA_BOARD *) list_data(i))->board, zero_based );
        fprintf ( output, " CHAN:");
        cs_display( output, ((IU_DATA_BOARD *) list_data(i))->channels, zero_based );
        }
    fprintf ( output, "\n\n");
    }


/*-h- VOID iudb_dump(FILE *output, IUDB_HANDLE db) 
 * 
 *   output - The file to dump to.
 *       db - The database to dump.
 *
 * Dump a printing of every IU in the given IU database.
 */
VOID iudb_dump(FILE *output, IUDB_HANDLE db)
    {
    GENERIC_LIST *db_list = iudb_get_iu_list( db );
    GENERIC_LIST *i;

    for( i = db_list; i != NULL; i = list_del(i) )
        {
        iudata_display( output, (IU_DATA *) list_data( i ) );
        }
    }




/*-h- VOID iudb_summary(FILE *output, IUDB_HANDLE db) 
 * 
 *       db - The database to summarize.
 *
 * Print out a listing of what IU's were found in the given IU database.
 */
#include "include/inv_comm_defs.h"

VOID iudb_summary(FILE *output)
	{
    IUDB_HANDLE db;
    GENERIC_LIST *db_list;
    GENERIC_LIST *idx;
    IU_DATA *iu;
    CHAN_SET *c;
    INT hd = 1;  //hard coded

    fprintf(output, IU_DATA_HEADER );    
	std::vector< std::string > aliasedIUs;
	{
        db = get_iu_database( );
        if (!db)
            return;

		//	want to know if the string "__" was found but only if it does not
		//	start the iuName string (even though that would be a silly name
		//
        db_list = iudb_get_iu_list( db );
        for( idx = db_list; idx != NULL; idx = list_del( idx ) )
        {
            iu = (IU_DATA *) list_data( idx );
            c = iudata_get_channels( iu );

			const char *iuName = iudata_get_name( iu );
			if ( iuName != NULL )
			{
				char	nameBuff[ 64 ];
				strcpy( nameBuff, iuName );

				TEXT *iuAlias	= strstr( nameBuff, "__" );
				if ( (iuAlias != NULL) && (iuAlias > nameBuff) )
				{
					*iuAlias = '\0';
					aliasedIUs.push_back( nameBuff );
				}
			}
		}
		int	numAliases = aliasedIUs.size();

        db_list = iudb_get_iu_list( db );
        for( idx = db_list; idx != NULL; idx = list_del( idx ) )
        {
            iu = (IU_DATA *) list_data( idx );
            c = iudata_get_channels( iu );

            if( cs_last( c ) == ((WORD) -1) )
                {
                /* This IU is complete on ALL channels, so we shouldn't
                 * display it.  "Real" IU's are only complete on a finite
                 * range.
                 */
                }
            else if( cs_last( c ) == 0 )
                {
                /* This IU is not complete on ANY channel.. Don't display
                 * it.
                 */
                }
            else
            {
				bool	hasAlias = false;
				const char *iuName = iudata_get_name( iu );
				for ( int alias = 0; alias < numAliases; alias++ )
				{
					if ( aliasedIUs[ alias ].compare( iuName ) == 0 ) 
					{
						hasAlias = true;
						break;
					}
				}
				if ( hasAlias )
				{
					continue;
				}

				char	nameBuff[ 64 ];
				strcpy( nameBuff, iuName );

				TEXT *iuAlias	= strstr( nameBuff, "__" );
				if ( (iuAlias != NULL) && (iuAlias > nameBuff) )
				{
					char	tempBuff[ 64 ];
					*iuAlias = '\0';
					sprintf( tempBuff, "%s(%s)", nameBuff, iuAlias + 2 );
					fprintf(output, IU_DATA_FORMAT, tempBuff );
				}
				else
				{
					fprintf(output, IU_DATA_FORMAT, iuName );
				}

                if( cs_last( c ) > 1 )
                {
					BOOL zero_based = FALSE;
					GENERIC_LIST *bds;
					for( bds = iu->first_board; ( bds != NULL ) && ( zero_based != TRUE ); bds = list_next(bds) )
					{
						BDB_REF  board = ((IU_DATA_BOARD *) list_data(bds))->board;
						NAME_FILTER_ENTRY  *name_filter;

						/* Set a pointer to the database entry indexed by the handle */
						SLOT_DATA *board_record = get_slot((board >> BDB_REF_CRATE_SHIFT) & CRATE_NUM_MASK, board & SLOT_NUM_MASK);
						if( board_record )
						{
							name_filter = board_record->name_filter;
						}
						else
						{
							name_filter = (NAME_FILTER_ENTRY  *)NULL;
						}

						int	crateNum = (board >> BDB_REF_CRATE_SHIFT) & CRATE_NUM_MASK;
						switch( crateNum )
						{
							case	 68	:		//	X series zero based for digital only else one based
							case	100	:
							case	101	:
							{
								if ( strncmp( "digital", name_filter->filter, 7 ) == 0 )
								{
									if ( (strcmp( "digital", iu->iu_name ) == 0) || (strcmp( "ddp", iu->iu_name ) == 0) )
									{
										zero_based = TRUE;
									}
									if ( (strncmp( "fx", iu->iu_name, 2 ) == 0) 
											&& (strcmp( "fx1_tmu", iu->iu_name ) != 0)
											&& (strcmp( "fx1_cbit", iu->iu_name ) != 0) )
									{
										zero_based = TRUE;
									}
								}
								break;
							}

							case	104	:		//	Diamond always zero based
							case	105	:
							{
								if ( strncmp( "digital", name_filter->filter, 7 ) == 0 )
								{
									zero_based = TRUE;
								}
								break;
							}
						}
					}

					/* This IU has more complete channels than just channel
					 * number one.  So display the chan set.
					 */
                    cs_display( output, c, zero_based );
                }
                putc('\n', output);
            }
        }

#if 0
        db = get_iu_database( );
        if (!db)
            return;
        db_list = iudb_get_iu_list( db );

		bool	firstBoard	= true;
        for( idx = db_list; idx != NULL; idx = list_del( idx ) )
            {

            iu = (IU_DATA *) list_data( idx );
            c = iudata_get_channels( iu );
            if( cs_last( c ) == ((WORD) -1) )
                {
                /* This IU is complete on ALL channels, so we shouldn't
                 * display it.  "Real" IU's are only complete on a finite
                 * range.
                 */
				continue;
                }
            else if( cs_last( c ) == 0 )
                {
                /* This IU is not complete on ANY channel.. Don't display
                 * it.
                 */
				continue;
                }

			GENERIC_LIST *bds;
			for( bds = iu->first_board; bds != NULL; bds = list_next(bds) )
				{
				BDB_REF  board = ((IU_DATA_BOARD *) list_data(bds))->board;
				NAME_FILTER_ENTRY  *name_filter;

				/* Set a pointer to the database entry indexed by the handle */
				SLOT_DATA *board_record = get_slot((board >> BDB_REF_CRATE_SHIFT) & CRATE_NUM_MASK, board & SLOT_NUM_MASK);
				if( board_record )
					{
					name_filter = board_record->name_filter;
					}
				else
					{
					name_filter = (NAME_FILTER_ENTRY  *)NULL;
					}

				int	crateNum = (board >> BDB_REF_CRATE_SHIFT) & CRATE_NUM_MASK;

				bool	hasAlias = false;
				//	TEXT	*iuName 	= iudata_get_name( iu );
				for ( int alias = 0; alias < numAliases; alias++ )
				{
					if ( aliasedIUs[ alias ].compare( iu->iu_name ) == 0 ) 
					{
						hasAlias = true;
						break;
					}
				}
				if ( hasAlias )
				{
					continue;
				}

				char	nameBuff[ 64 ];
				strcpy( nameBuff, iu->iu_name );

				TEXT *iuAlias	= strstr( nameBuff, "__" );
				if ( (iuAlias != NULL) && (iuAlias > nameBuff) )
				{
					char	tempBuff[ 64 ];
					*iuAlias = '\0';
					sprintf( tempBuff, "%s(%s)", nameBuff, iuAlias + 2 );
					strcpy( nameBuff, tempBuff );
				}

				char buffer[ 64 ];
				switch( crateNum )
					{
					case 68 : 
					{
						//
						//	include minimal filtering for crate/slot data
						//
						if ( strcmp( "digital", iu->iu_name ) != 0)
						{
							break;
						}
					}
					case 100 :		//	X series crates	- one based except for digital which is zero based
					case 101 :
					{
						BOOL	zero_based = FALSE;

						if ( firstBoard )
						{
							fprintf( output, "\n   Crate       Slot              Board               IU              Channels\n" );   
							fprintf( output,   "============  =====   ======================== ================ ================\n" );  
							firstBoard = false;
						}
						//
						//	include minimal filtering for crate/slot data
						//
						if ( strncmp( "digital", name_filter->filter, 7 ) == 0 )
						{
							if ( (strcmp( "digital", iu->iu_name ) != 0) && (strcmp( "ddp", iu->iu_name ) != 0) )
							{
								break;
							}
							else
							{
								zero_based = TRUE;
							}
						}
						if ( (strncmp( "rf", iu->iu_name, 2 ) == 0)
								&& (strcmp( "rf16", iu->iu_name ) != 0) )
						{
							break;
						}
						if (strcmp( "awgv1", iu->iu_name ) == 0)
						{
							break;
						}
						cs_buffer( buffer, ((IU_DATA_BOARD *) list_data(bds))->channels, zero_based );
						fprintf( output, " %-11s",	crate_num_to_name(crateNum));
						fprintf( output, " %6d",	board_record->slot );
						fprintf( output, "   %-24s",	name_filter ? name_filter->name : "" );
						fprintf( output, " %-16s",	nameBuff );
						//	if( cs_last( c ) > 1 )
						{
							fprintf( output, " %16s",	buffer );
						}
						putc('\n', output);

						break;
					}
					case 104 :		//	Diamond series crates - zero based
					case 105 :
                    case 132 :
						{
						if ( crateNum == 104 && board_record->slot > 0 
							 || crateNum == GENERIC_TESTHEAD_CRATE_NUM && board_record->slot >= 0  && board_record->slot != GENERIC_TESTHEAD_BP_SLOT_NUM)
						{
							if ( firstBoard )
							{

                                fprintf( output, "\n   Crate       Slot              Board               IU              Channels\n" );   
                                fprintf( output,   "============  =====   ======================== ================ ================\n" );  
								firstBoard = false;
							}

							BOOL	zero_based = FALSE;
							if ( strncmp( "digital", name_filter->filter, 7 ) == 0 )
							{
								zero_based = TRUE;
							}

							cs_buffer( buffer, ((IU_DATA_BOARD *) list_data(bds))->channels, zero_based );
							fprintf( output, " %-11s", crate_num_to_name(crateNum));

							fprintf( output, " %6d",	board_record->slot);
							fprintf( output, "   %-24s",	name_filter ? name_filter->name : "" );
							fprintf( output, " %-16s",	nameBuff );
							//	if( cs_last( c ) > 1 )
							{
								fprintf( output, " %16s",	buffer );
							}
							putc('\n', output);
						}

						break;
					}
					case 60 : 
					case 64 : 
					default:
						break;
					}
				}
            }
#endif
	}
	putc('\n', output);

	std::string PartName	("");
	std::string PartNum		("");
	std::string Variation	("");
	std::string Revision	("");
	std::string SerialNumber("");
	int		partPrefix;
	int		partNumber;

	LTXC::Core::TesterBusIf testerBusIf;
	testerBusIf.busDetect();
	LTXC::Core::TesterBus::InstrumentTable 					&instTable  	( LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable() );
	LTXC::Core::TesterBus::UserSystemTranslator const 		&rackTranslator	( testerBusIf.getUserSystemTranslator("RACK") );
	Core::TesterBus::InstrumentTable::InstrBaseList const 	&instruments	( instTable.getInstruments() );

	fprintf( output, "  Crate    Slot   Board Name                    FRU           Serial Number\n" );
	fprintf( output, "===========================================================================\n" );

	LTXC::Cosmos::BitMask const &rackSlots(instTable.getLabeledSlots("RACK")); // available only after testerBusIf.initBus()
	int const rackArraySize( rackSlots.numBits() );
	//	fprintf( output, "    Num slots : %d\n", rackArraySize );
    for (Core::TesterBus::InstrumentTable::InstrBaseList::const_iterator rackItr(instruments.begin()), iEnd(instruments.end()); rackItr != iEnd; ++rackItr) 
	{
        Core::InstrumentBase const *const instBase(*rackItr);
        int 	slotTB(instBase->getSlotId());
		short 	slotUTL(rackTranslator.system2userSlot(slotTB));

		if ( rackSlots[ slotTB ] )
		{
			LTXC::Core::InstrumentId const &instID( (instTable.getInstrument( slotTB ))->getId() );
			PartName 	 = instID.partName();
			PartNum 	 = instID.partNum();
			partPrefix   = 0;
			partNumber   = 0;
                        // SPR188783 and SPR188785
                        try {
                            std::string::size_type sz;
                            partPrefix = std::stoi (PartNum,&sz);
                            partNumber = std::stoi(PartNum.substr(sz+1,std::string::npos));
                        }
                        catch (...) {}
			Variation 	 = instID.variationId().compare( "" ) ? instID.variationId() : " -" ;
			Revision 	 = instID.revisionId ().compare( "" ) ? instID.revisionId()  : " -" ;
			SerialNumber = instID.serialNum  ().compare( "" ) ? instID.serialNum()   : "   --   " ;

			fprintf( output, " %-8s  %4d  %-26s  %03d-%04d %2s %2s     %8s\n", "Rack", slotUTL, PartName.c_str(), partPrefix, partNumber, Variation.c_str(), Revision.c_str(), SerialNumber.c_str() );
		}
	}

	std::string const 									&systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
	LTXC::Core::TesterBus::UserSystemTranslator const	&thTranslator 	( testerBusIf.getUserSystemTranslator( systemType ) );
	LTXC::Cosmos::BitMask const 						&thSlots(instTable.getLabeledSlots( systemType ));
	int const 											thArraySize( thSlots.numBits() );
    for (Core::TesterBus::InstrumentTable::InstrBaseList::const_iterator thItr(instruments.begin()), iEnd(instruments.end()); thItr != iEnd; ++thItr) 
	{
        Core::InstrumentBase const *const instBase(*thItr);
        int 	slotTB(instBase->getSlotId());
		short 	slotUTL(thTranslator.system2userSlot(slotTB));

		if (  (slotUTL >= 0) && (slotTB < 255) )
		{
			LTXC::Core::Instrument const   *inst( instTable.getInstrument( slotTB ) );
			LTXC::Core::InstrumentId const &instID( (instTable.getInstrument( slotTB ))->getId() );
			PartName   = inst->getMarketingName();  // SPR 161779
			PartNum    = instID.partNum();
			partPrefix   = 0;
			partNumber   = 0;
			if ( (PartNum.length() > 4) && ('-' == PartNum.at(3)) )
			{
				partPrefix = atoi(PartNum.substr( 0, 3 ).c_str() );
				partNumber = atoi(PartNum.substr( 4, 4 ).c_str() );
			}
			Variation 	 = instID.variationId().compare( "" ) ? instID.variationId() : " -" ;;
			Revision 	 = instID.revisionId ().compare( "" ) ? instID.revisionId()  : " -" ;
			SerialNumber = instID.serialNum  ().compare( "" ) ? instID.serialNum()   : "   --   " ;

			fprintf( output, " %-8s  %4d  %-26s  %03d-%04d %2s %2s     %8s\n", "Testhead", slotUTL, PartName.c_str(), partPrefix, partNumber, Variation.c_str(), Revision.c_str(), SerialNumber.c_str() );
		}
	}
	fprintf( output, "\n" );
	}
