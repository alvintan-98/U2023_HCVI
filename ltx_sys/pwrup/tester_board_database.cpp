//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// tester_board_database.cxx  --  
//
// This file defines the "tester_board_database", it contains information
// about all boards(include pseudo ones) in the tester. It uses the crate/
// slot mechanism(i.e. every board is in a particular crate and assigned a given
// slot number in that crate). It is a 2D matrix with each entry a detailed
// description of the board.
//
// This file encapsulate this data structure to make it's detail hidden to
// general developers. It provide a list of APIs to read/write information
// from/to the database. Each API function will have it's detailed comment
// and follow a general pattern.
//////////////////////////////////////////////////////////////////////
#include <stdlib.h>
#include <ctype.h>
#include <fcntl.h>
#include <errno.h>

#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#include <time.h>

#include "include/tester_board_database.hxx"

#include "include/pr_libs.hxx"
#include "include/tc_crate_data.h"
#include "include/sts.hxx"

#include <sys/types.h>
#include <sys/stat.h>


//we don't use a "class" to do all these because essentially we only have one
//instance of this database.

//this is the table indexed by crate number
static CRATE_DATA  *crate_data[CRATE_DATA_TBL_SIZE] = {0};

//this array tells if a crate is powered down, if so, the entire crate will not get into
//inventory database
static BOOL crates_powered_down[CRATE_DATA_TBL_SIZE] = {FALSE};

//this is a static config data for the pseudo boards (mostly in pseudo crates), when
//a board does not have config data but has actual hardware data, we want it's status
//to be "installed", then we need to set it's config to "pseudo_cfg"
static SLOT_CONFIG pseudo_cfg = NULL_INIT_SLOT_CONFIG;  //we don't really care about the config

//the flat tester board database board handle array. Ideally, we should use LWORD to represent
//board handle(because we use WORD to represent CRATE and SLOT), this is what's actually used
//internally; but in our current software(the old process model), a WORD was used (bad choice),
//and it's used in cadence BIFs. To maintain maximum backward compatibility, we have to support
//using WORD to represent board handle externally. When used externally, a board handle is the index
//to this array, from which we can get the actual board handle(a LWORD)
static LWORD *board_bdb_refs = NULL;
static WORD board_handle_ct = 0; //number of handles, we allow upto WORD
//this record where the first board in a given crate starts
static WORD crate_bd_handles[CRATE_DATA_TBL_SIZE] = {ILLEGAL_BD_HANDLE}; 

//	this is the handle to the Inventory shared memory
//	should only be not equal to -1 in the evtc which created the shared memory
//
static	int	SharedInventoryShmId = -1;	

//defines#
#define BD_ALLOC_INC   10       //memory allocation increase count for boards inside a crate
#define BD_HDL_ALLOC_INC 100    //memory allocation increase for all board handles creation
///////////////////////////////////////////////////////////////////////////////////////
//
//             A P I s
//
//////////////////////////////////////////////////////////////////////////////////////

//conventions:
// Variables:
//     - WORD cn : the crate number of a crate, will be the same as crate index in crate_data table
//     - WORD sn : slot number of a board inside a crate
//     - WORD si : slot index, the index of the board in the slot array of a crate, not the same as "sn" 

/***************************************************************************/
/* This function returns the pointer to CRATE_DATA given a crate index into
 * the table
 *
 * Note: function like this that is very simple and straight forward should really
 * be inline, but since we hide the data by making it static and saved it here, it's
 * impossible to make it inline
 ***************************************************************************/  
CRATE_DATA * get_crate(WORD cn)
    {
    return (cn < CRATE_DATA_TBL_SIZE) ? crate_data[cn] : NULL;
    }

/***************************************************************************/
/* This function sets the pointer to CRATE_DATA given a crate index into
 * the table and the actual crate data
 ***************************************************************************/
VOID set_crate(WORD cn, CRATE_DATA* data)
    {
    if (cn < CRATE_DATA_TBL_SIZE)
        {
        if (crate_data[cn])
            free_crate(cn); //free old memory
        crate_data[cn] = data;
        }
    }



/***************************************************************************/
/* This function frees the memory used by crate "cr" and mark it as NULL
 ***************************************************************************/
VOID free_crate (COUNT cn)
    {
    SLOT_DATA *board = 0;
    COUNT      n = 0;
    BASELINE_LIST *save_ptr = 0; 

    CRATE_DATA *crate = get_crate(cn);
    if (!crate)
        return;

    /* Free the board data. */                                      
    if ( crate->board_data ) //it has board data
        {
        for ( n = 0; n < crate->board_ct; n++)
            {
            board = crate->board_data + n;
            if (board)
                {
#if 0
                if (board->data)  
                    free (board->data);
#else
				memset( &(board->data), 0, sizeof( board->data ) ); 
#endif
                if (board->config && (board->config != &pseudo_cfg))
                    {
                    while (board->config->bl_list)
                        {
                        /* free the linked list of baselines */
                        save_ptr = board->config->bl_list->next;
                        if (board->config->bl_list->iu_name)
                            free (board->config->bl_list->iu_name);
                        free (board->config->bl_list);
                        board->config->bl_list = save_ptr;
                        }
                    free (board->config);
                    }
                // board->info and board->tm_config point to global static memory location - don't delete
#if 0
                // Delete bd_name and/or extm_drv_name
                if (board->brd_name)
                    delete [] board->brd_name;
                if (board->extm_drvr_name)
                    delete [] board->extm_drvr_name;                
#else
				memset( &(board->brd_name), 0, sizeof( board->brd_name ) ); 
				memset( &(board->extm_drvr_name), 0, sizeof( board->extm_drvr_name ) ); 
#endif
                // Don't free the board pointer here, since all boards are allocated once
                }
            }
        free(crate->board_data); //allocated once, so free once
        }
          
    /* Free the crate entry.*/
    free ( crate ) ;
    crate_data[cn] = NULL ; //null it
    }

/*-h- VOID send_crate_data ( void )
 *
 *  scan all entries in the crate_data table collecting the sets of crates
 *  with the same configuration.  Ignore all crates which do not have valid eeprom
 *  checksums.  Send the crate configuration data for each set found to the TC.
 *  
 *  Only those crates with valid eeproms are sent so that the 'crate_list' BIF
 *  will function correctly.  This BIF returns a list of crates which exists in the
 *  tester as determined by which crates have data associated with them according
 *  to that which is sent by this routine.
 *  
 *  It should be noted that since each slot of the configuration tables in
 *  tcif_pwrup_tabs.c is individually copied into the respective slot entries
 *  in the crate_data table rather than the crate merely having a pointer to its
 *  slot_info table.  For this reason the bp_data->info pointer is used as the
 *  pointer to the slot_info table.  If for some reason this becomes no longer
 *  true, then some new logic will be needed to deterimine which crates have the
 *  same configuration.
 *  
 */
VOID send_crate_data ( void )

    {
    CRATE_TYPE_INFO_TYPE    crate_type_info_table[CRATE_DATA_TBL_SIZE];
    COUNT                   type_info_table_size = 0;
    SLOT_INFO              *slot_info_ptr ;
    CRATE_TYPE_INFO_TYPE   *crate_type_info_ptr ;
    COUNT                   i ;
    COUNT                   j ;
    LWORD                   status = STS_OK;
    BOOL                    loop = TRUE;


    type_info_table_size = 0 ;
    
        /* initialize the crate_type_inco_table */
    
    for (i = 0 ; i < CRATE_DATA_TBL_SIZE ; i++)
        {
        crate_type_info_table[i].slot_info_ptr   = NULL;                  
        crate_type_info_table[i].slot_table_size = 0 ;                
        crate_type_info_table[i].crate_list_size = 0 ;                

        for (j = 0 ; j < CRATE_DATA_TBL_SIZE ; j++)
            {
            crate_type_info_table[i].crate_list[j] = -1 ;
            }
        }
        /* collect all sets of unique crate configurations in crate_data table */
    if(PPU_A_CRATE)
    {
        i = ppu_hdwr.crate_num;
        loop = FALSE;
    }
    else 
        i = 0;
    do{
        //change to include digital/extm crates
        if (crate_data[i] != NULL && Not_Fusion_Pseudo_Crate(i))//Is_Legal_Crate(i))
            {
#if 0
            if (crate_data[i]->bp_data != NULL)
                {
                if (crate_data[i]->bp_data->data != NULL) /* EEPROM data exists */
#else
                {
				SLOT_DATA* bp_slot = bp_brd_slot(crate_data[i]);
				if (bp_slot && bp_slot->data.id) /* EEPROM data exists */
#endif
                    {
                    slot_info_ptr = bp_slot->info ;
                    if (slot_info_ptr != NULL)
                        {
                        j = 0 ;
                        while ( (j < type_info_table_size) 
                                && (slot_info_ptr != crate_type_info_table[j].slot_info_ptr) 
                              )
                            {
                            j++ ;
                            }
                        if (slot_info_ptr != crate_type_info_table[j].slot_info_ptr)
                            {
                            crate_type_info_ptr 
                                        = &(crate_type_info_table[type_info_table_size]) ;
                            crate_type_info_ptr->slot_info_ptr   = slot_info_ptr ;
                            crate_type_info_ptr->slot_table_size = crate_data[i]->board_ct + 1 ;
                            /* one extra is added above to include the backplane */
                            crate_type_info_ptr->crate_list[0]   = crate_data[i]->num ;
                            crate_type_info_ptr->crate_list_size = 1 ;
                            type_info_table_size++ ;
                            }
                        else    /* There is a match so add another crate to this set */
                            {
                            crate_type_info_ptr = &(crate_type_info_table[j]) ;
                            //should we add the slots in this crate to the matching crate - NO because same info
                            crate_type_info_ptr->crate_list
                                                [crate_type_info_ptr->crate_list_size]
                                                                    = crate_data[i]->num ;
                            crate_type_info_ptr->crate_list_size++ ;
                            }
                        } /* end if slot_info_ptr is not NULL */
                    } /* end if eeprom data exists */
                } /* end if bp_data is not NULL */
            } /* end if crate_data is not NULL */
        }while(loop && ++i < CRATE_DATA_TBL_SIZE);  /* end for all possible crates in crate table */

            /* send all sets to the TC */
                     
    for (i = 0 ; i < type_info_table_size ; i++)
        {
        crate_type_info_ptr = &(crate_type_info_table[i]) ;

        status = configure_crates (crate_type_info_ptr);
        if (status != STS_OK)
            {
            pr (P_BTUP, "Error: can't send crate info to TC! (status: %d)\n", status);
            break;
            }
        }
    }

////////////////////////////////////////////////////////////////////////////////

utl_SharedCrateData::utl_SharedCrateData( void *memBase, int maxCrates, bool  LoadMem )
		:	TotalCrates( maxCrates ), MemBase( memBase ), TopOfHeap( memBase )
{

	AdjustHeapTop( sizeof( unsigned int ) );		//	save a place to store TopOfHeap offset

	//	allocate a crate ptr array
	SharedCrates = AllocateArray<CRATE_DATA *>( TotalCrates );

	if ( LoadMem )			//	only done from the power up side
	{
		//	pointers need extra work
		//	check a pointer and if NULL then you are done
		//	if pointer is not NULL:
		//		1) create new structure in shared mem
		//		2) adjust the heap top
		//		3) load contents of structure
		//		4) adjust the pointer value to membase neutral when done with ptr locally

		for ( int ncrate = 0; ncrate < CRATE_DATA_TBL_SIZE; ++ncrate )
		{
			CRATE_DATA *pCrateData = get_crate( ncrate );
			SharedCrates[ ncrate ] = pCrateData;

			if ( SharedCrates[ ncrate ] != NULL )
			{
				//	allocate a crate
				SharedCrates[ ncrate ]    = AllocateObject<CRATE_DATA>();
				*(SharedCrates[ ncrate ]) = *pCrateData;

				if ( pCrateData->board_data != NULL )
				{
					//	allocate a board array
					SharedCrates[ ncrate ]->board_data = AllocateArray<SLOT_DATA>( pCrateData->board_ct );
					for ( int nboard = 0; nboard < pCrateData->board_ct; ++nboard )
					{
						CopyCrateDataToSharedMem( pCrateData->board_data[ nboard ], SharedCrates[ ncrate ]->board_data[ nboard ] );
					}
					AdjustPointer( &(SharedCrates[ ncrate ]->board_data) );
				}
				AdjustPointer( &(SharedCrates[ ncrate ]) );
			}
		}
		SetTopOfHeapOffset();
	}
	else
	{
		SetTopOfHeapFromOffset();	//	adjust from the session side

#if 0
		//	free_all_crates();

#if 1
		pr( P_STD, "\n\n    Copy Shared Mem to Crate Data........\n\n" );


	pr( P_STD, 	"\n   ##############################################################\n" ); 
	pr( P_STD, 	"   ======>>>>  utl_SharedCrateData :\n" );
	pr( P_STD, 	"   ======>>>>  MemBase %p  : TopOfHeap %p  : NumCrates %d\n", GetBase(), GetTop(), GetMaxCrates() );
	pr( P_STD, 	"   ======>>>>  Total   Memory Used    = %zd\n", GetTopOfHeapOffset() );
	pr( P_STD, 	"   ======>>>>  Maximum Memory Allowed = %ld\n", MaxMemForCrateData );
	pr( P_STD, 	"   ======>>>>  SharedCrates @ %p\n\n", SharedCrates );

	pr( P_STD, "   ########## MAX CRATES : %d\n\n", GetMaxCrates() );

#endif

		for ( int ncrate = 0; ncrate < CRATE_DATA_TBL_SIZE; ++ncrate )
		{
			CRATE_DATA *pCrateData	= GetCrate( ncrate );

			if ( NULL == pCrateData )
			{
				continue;

			}

			pCrateData->board_data 	= GetBoard( ncrate, 0 );	//	pointer to first slot same as to the slot array

#if 1
			pr( P_STD, "\n\n     Crate %d : Number of slots = %d : type %d\n", 
					ncrate, pCrateData->board_ct, pCrateData->crate_type );
			pr( P_STD, "     bp_data %p : board_data %p : bd_alloc_ct %d\n", 
					&(pCrateData->bp_data), &(pCrateData->board_data), pCrateData->bd_alloc_ct );
#endif

			//	following allocates the crate and its bp_data structure
			//
			CRATE_DATA	*pNewCrate = InitNewCrate();

			*(pNewCrate) = *(pCrateData);

			//	allocate memory for boards if the exist
			//	tried to reuse pwrup toutines but they are more trouble than they are worth :-(
			//
			if ( pCrateData->board_ct > 0 )
			{
				//	pr( P_STD, "       Allocate and init space for %d boards\n", pCrateData->board_ct );

				pNewCrate->board_data    = ( SLOT_DATA *)calloc (pNewCrate->board_ct, sizeof(SLOT_DATA)) ;
				pNewCrate->bd_alloc_ct   = pNewCrate->board_ct; //exact match
				memset ( pNewCrate->board_data, 0, pNewCrate->board_ct * sizeof( SLOT_DATA ) );
			}

			AdjustPointer( &(pCrateData->board_data) );

			//	pr( P_STD, "       Back plane information copied\n" );
		}
#endif
	}

}


////////////////////////////////////////////////////////////////////////////////

void	utl_SharedCrateData::CopyCrateDataToSharedMem( SLOT_DATA fromSlotData,	SLOT_DATA &toSharedMem )
{
	toSharedMem = fromSlotData; 

	int len;

//#define SHOW_ME

	if ( fromSlotData.info != NULL )
	{
		//	allocate slot info
		toSharedMem.info = AllocateObject<SLOT_INFO>();
		*(toSharedMem.info) = *(fromSlotData.info);
		AdjustPointer( &(toSharedMem.info) );
#ifdef SHOW_ME
		pr( P_STD, "  Legal Slot Entries for slot %d = %d : %p\n", 
					fromSlotData.slot, fromSlotData.info->ct, fromSlotData.info->legal_type );
#endif
	}
	if ( fromSlotData.config != NULL )
	{
		//	allocate slot config
		toSharedMem.config = AllocateObject<SLOT_CONFIG>();
		*(toSharedMem.config) = *(fromSlotData.config);
		//	pr( P_STD, "   Next baseline 1 %p\n", fromSlotData.config->bl_list );
		if ( fromSlotData.config->bl_list != NULL )
		{
#ifdef SHOW_ME
			pr( P_STD, "   Next baseline 2 %p\n", 
						fromSlotData.config->bl_list->next );
#endif
			if ( fromSlotData.config->bl_list->next != NULL )
			{
#ifdef SHOW_ME
				pr( P_STD, "   Next baseline 3 %p\n", 
							fromSlotData.config->bl_list->next->next );
#endif
				if ( fromSlotData.config->bl_list->next->next != NULL )
				{
#ifdef SHOW_ME
					pr( P_STD, "   Next baseline 4 %p\n", 
								fromSlotData.config->bl_list->next->next->next );
#endif
				}
			}
		}
#ifdef SHOW_ME
		pr( P_STD, "\n" );
#endif
		AdjustPointer( &(toSharedMem.config) );
	}
	if ( fromSlotData.tm_config != NULL )
	{
		//	allocate tm_config
		toSharedMem.tm_config = AllocateObject<TMID_CONFIG>();
		*(toSharedMem.tm_config) = *(fromSlotData.tm_config);
		AdjustPointer( &(toSharedMem.tm_config) );
	}
	if ( fromSlotData.name_filter != NULL )
	{
		//	allocate name filter entry
		toSharedMem.name_filter = AllocateObject<NAME_FILTER_ENTRY>();
		*(toSharedMem.name_filter) = *(fromSlotData.name_filter);
		if ( (fromSlotData.name_filter->name != NULL) && ( (len = strlen( fromSlotData.name_filter->name)) > 0 ) )
		{
			//	allocate filter name
			toSharedMem.name_filter->name = AllocateArray<char>( len + 1 );
			strcpy( toSharedMem.name_filter->name, fromSlotData.name_filter->name );
			AdjustPointer( &(toSharedMem.name_filter->name) );
		}
		if ( (fromSlotData.name_filter->filter != NULL) && ( (len = strlen( fromSlotData.name_filter->filter)) > 0 ) )
		{
			//	allocate filter filter
			toSharedMem.name_filter->filter = AllocateArray<char>( len + 1 );
			strcpy( toSharedMem.name_filter->filter, fromSlotData.name_filter->filter );
			AdjustPointer( &(toSharedMem.name_filter->filter) );
		}
		NAME_FILTER_ENTRY *pPrevNFE = toSharedMem.name_filter;
		NAME_FILTER_ENTRY *pNFE 	= fromSlotData.name_filter->next;
							for ( int idx = 1;  pNFE != NULL; ++idx )
							{
								//	allocate another name filter entry
								NAME_FILTER_ENTRY *pNewNFE = AllocateObject<NAME_FILTER_ENTRY>();
								*(pNewNFE) = *pNFE;
								pPrevNFE->next = pNewNFE;
								if ( (pNFE->name != NULL) && ( (len = strlen( pNFE->name)) > 0 ) )
								{
									//	allocate filter name
									pNewNFE->name = AllocateArray<char>( len + 1 );
									strcpy( pNewNFE->name, pNFE->name );
									AdjustPointer( &(pNewNFE->name) );
								}
								if ( (pNFE->filter != NULL) && ( (len = strlen( pNFE->filter)) > 0 ) )
								{
									//	allocate filter filter
									pNewNFE->filter = AllocateArray<char>( len + 1 );
									strcpy( pNewNFE->filter, pNFE->filter );
									AdjustPointer( &(pNewNFE->filter) );
								}
								pPrevNFE->next = pNewNFE;
								AdjustPointer( &(pNewNFE) );
								AdjustPointer( &(pPrevNFE->next) );

								pNFE = pNFE->next;
								if ( idx > 30 ) break;		//	escape clause
							}
		AdjustPointer( &(toSharedMem.name_filter) );
	}

}


////////////////////////////////////////////////////////////////////////////////


BD_STS utl_SharedCrateData::GetBoardStatus( WORD cn, SLOT_DATA *board )
{
    {

#if 0
	if ( board->data.id != 0 )
	{
		printf( "      cn %3d, slot %4d data %11p  id %4d pn_pfx %4d config %11p\n", 
			cn, board->slot, &(board->data), board->data.id, board->data.pn_pfx, board->config );
	}
#endif

	//
	//	Note: Do not try to dereference board->config at this time : NULL or non-NULL good enough
	//
    if (board->data.id)
        {
        //if ( (board->config) || Is_Fusion_Pseudo_Crate(cn) || Is_Extm_Crate (cn) )
            return BD_INSTALLED;
        //else
        //    return BD_AVAILABLE;
        }
    else
        {
        if ( board->config )
            return BD_MISSING;
        else
            return BD_LAST_STS;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////

void utl_SharedCrateData::DebugDump( void )
{

	pr( P_STD, 	"\n   ##############################################################\n" ); 
	pr( P_STD, 	"   ======>>>>  utl_SharedCrateData :\n" );
	pr( P_STD, 	"   ======>>>>  MemBase %p  : TopOfHeap %p  : NumCrates %d\n", GetBase(), GetTop(), GetMaxCrates() );
	pr( P_STD, 	"   ======>>>>  Total   Memory Used    = %zd\n", GetTopOfHeapOffset() );
	pr( P_STD, 	"   ======>>>>  Maximum Memory Allowed = %ld\n", MaxMemForCrateData );
	pr( P_STD, 	"   ======>>>>  SharedCrates @ %p\n\n", SharedCrates );

	pr( P_STD, "   ########## MAX CRATES : %d\n\n", GetMaxCrates() );

	for ( int ncrate = 0; ncrate < GetMaxCrates(); ++ncrate )
	{
		CRATE_DATA *pCrateData = GetCrate( ncrate );

		if ( pCrateData != NULL )
		{
			pr( P_STD, " --- crate %3d  : %8p  : num boards %d\n\n", pCrateData->num, pCrateData, pCrateData->board_ct );
			SLOT_DATA *pSlotData = bp_brd_slot(pCrateData);
			if ( pSlotData && (*(pSlotData->brd_name) || *(pSlotData->extm_drvr_name) ) )
			{
				pr( P_STD, "   >>> BACK PLANE :    %9p : slot num %4d : dev_type %5d : ", 
						pSlotData, pSlotData->slot, pSlotData->dev_type );
				if ( ! (*pSlotData->brd_name) )
				{
					pr( P_STD, "%12sname %-24s : ", " ", pSlotData->brd_name );
				}
				if ( ! *(pSlotData->extm_drvr_name) )
				{
					pr( P_STD, "extm drv = %-10s", pSlotData->extm_drvr_name );
				}
				pr( P_STD, "\n" );
				if ( pSlotData->name_filter != NULL )
				{
					NAME_FILTER_ENTRY	*pNFE = ModPtr( pSlotData->name_filter );

					for ( int idx = 1;  pNFE != NULL;  ++idx )
					{
						pr( P_STD, "         name_filter %2d : id %4d : var  min %4d : var max %3d : pn_pfx %5d : name %-24s : filter %-15s : next %p\n", 
							idx, pNFE->id, pNFE->var_min, pNFE->var_max, pNFE->pn_pfx, ( pNFE->name != NULL ) 	 ? ModPtr( pNFE->name )   : "n/a",
							( pNFE->filter != NULL ) ? ModPtr( pNFE->filter ) : "n/a", pNFE->next );
						pNFE = ModPtr( pNFE->next );
						if ( idx > 30 ) break;		//	escape clause
					}
				}
				if ( pSlotData->config != NULL )
				{
					pr( P_STD, "            config      : dev_type %3d : hssbox %4d\n", 
							ModPtr( pSlotData->config )->dev_type, 			ModPtr( pSlotData->config )->hssbox );
					pr( P_STD, "                        : id %4d : var %9d : rev %7d : pn_pfx %5d : sn %8ld : hssp %p\n", 
							ModPtr( pSlotData->config )->board_spec.id, 		ModPtr( pSlotData->config )->board_spec.variation,
							ModPtr( pSlotData->config )->board_spec.rev_level, 	ModPtr( pSlotData->config )->board_spec.pn_pfx,
							ModPtr( pSlotData->config )->board_spec.snum, 		ModPtr( pSlotData->config )->board_spec.hss_ptr );
				}
				pr( P_STD, "            data        : id %4d : var %9d : rev %7d : pn_pfx %5d : sn %8ld : hssp %p\n", 
						pSlotData->data.id, 			pSlotData->data.variation, 		pSlotData->data.rev_level, 	
						pSlotData->data.pn_pfx, 		pSlotData->data.snum, 			pSlotData->data.hss_ptr );
				if ( pSlotData->info != NULL )
				{
					pr( P_STD, "            slot info   : slot %2d : reg %9d : leg ct %2d : tmid %7d : fchan %d : lchan %d\n", 
							ModPtr( pSlotData->info )->slot, 		ModPtr( pSlotData->info )->addr.reg,
							ModPtr( pSlotData->info )->ct, 		 	ModPtr( pSlotData->info )->assoc.tmid,
							ModPtr( pSlotData->info )->assoc_first, ModPtr( pSlotData->info )->assoc_last );
				}
				if ( pSlotData->tm_config != NULL )
				{
					pr( P_STD, "            slot info   : tmid %3d : fchan %4d : lchan %3d : chstp %4d : tc based %d : use_socket %d\n", 
							ModPtr( pSlotData->tm_config )->tmid, 			ModPtr( pSlotData->tm_config )->first_channel,
							ModPtr( pSlotData->tm_config )->last_channel, 	ModPtr( pSlotData->tm_config )->channel_step,
							ModPtr( pSlotData->tm_config )->tc_based, 		ModPtr( pSlotData->tm_config )->use_socket );
				}
				pr( P_STD, "\n" );
			}

			for ( int nboard = 0; nboard < pCrateData->board_ct; ++nboard )
			{
				SLOT_DATA *pSlotData = GetBoard( ncrate, nboard );

				if ( ! ( *(pSlotData->brd_name) ) && ! ( *(pSlotData->extm_drvr_name) )  )
				{
					continue;
				}

				pr( P_STD, "        board %3d :    %9p : slot num %4d : dev_type %5d : ", 
						nboard, pSlotData, pSlotData->slot, pSlotData->dev_type );
				pr( P_STD, "%12sname %-24s : ", " ",	pSlotData->brd_name );
				pr( P_STD, "extm drv = %-10s",			pSlotData->extm_drvr_name );
				pr( P_STD, "\n" );

				if ( pSlotData->name_filter != NULL )
				{
					NAME_FILTER_ENTRY	*pNFE = ModPtr( pSlotData->name_filter );

					for ( int idx = 1;  pNFE != NULL;  ++idx )
					{
						pr( P_STD, "         name_filter %2d : id %4d : var  min %4d : var max %3d : pn_pfx %5d : name %-24s : filter %-15s : next %p\n", 
							idx, pNFE->id, pNFE->var_min, pNFE->var_max, pNFE->pn_pfx, ( pNFE->name != NULL ) 	 ? ModPtr( pNFE->name )   : "n/a",
							( pNFE->filter != NULL ) ? ModPtr( pNFE->filter ) : "n/a", pNFE->next );
						pNFE = ModPtr( pNFE->next );
						if ( idx > 30 ) break;		//	escape clause
					}
				}
				if ( pSlotData->config != NULL )
				{
					pr( P_STD, "            config      : dev_type %3d : hssbox %4d\n", 
							ModPtr( pSlotData->config )->dev_type, 			ModPtr( pSlotData->config )->hssbox );
					pr( P_STD, "                        : id %4d : var %9d : rev %7d : pn_pfx %5d : sn %8ld : hssp %p\n", 
							ModPtr( pSlotData->config )->board_spec.id, 		ModPtr( pSlotData->config )->board_spec.variation,
							ModPtr( pSlotData->config )->board_spec.rev_level, 	ModPtr( pSlotData->config )->board_spec.pn_pfx,
							ModPtr( pSlotData->config )->board_spec.snum, 		ModPtr( pSlotData->config )->board_spec.hss_ptr );
				}
				pr( P_STD, "            data        : id %4d : var %9d : rev %7d : pn_pfx %5d : sn %8ld : hssp %p\n", 
						pSlotData->data.id, 			pSlotData->data.variation, 		pSlotData->data.rev_level, 	
						pSlotData->data.pn_pfx, 		pSlotData->data.snum, 			pSlotData->data.hss_ptr );
				if ( pSlotData->info != NULL )
				{
					pr( P_STD, "            slot info   : slot %2d : reg %9d : leg ct %2d : tmid %7d : fchan %d : lchan %d\n", 
							ModPtr( pSlotData->info )->slot, 		ModPtr( pSlotData->info )->addr.reg,
							ModPtr( pSlotData->info )->ct, 		 	ModPtr( pSlotData->info )->assoc.tmid,
							ModPtr( pSlotData->info )->assoc_first, ModPtr( pSlotData->info )->assoc_last );
				}
				if ( pSlotData->tm_config != NULL )
				{
					pr( P_STD, "            slot info   : tmid %3d : fchan %4d : lchan %3d : chstp %4d : tc based %d : use_socket %d\n", 
							ModPtr( pSlotData->tm_config )->tmid, 			ModPtr( pSlotData->tm_config )->first_channel,
							ModPtr( pSlotData->tm_config )->last_channel, 	ModPtr( pSlotData->tm_config )->channel_step,
							ModPtr( pSlotData->tm_config )->tc_based, 		ModPtr( pSlotData->tm_config )->use_socket );
				}
				pr( P_STD, "\n" );
			}
		}
	}

	pr( P_STD, "    <<<<=======\n\n\n" );

}



/***************************************************************************************************************/
/*-h- void LoadInventoryToSharedMem ( void )
 *
 *	Creates class utl_SharedCrateData at location MemBase + OffsetForCrateData in Shared Memory
 *	Creates class utl_SharedResources at location MemBase + OffsetForResources in Shared Memory
 *	Copies in inventory data from power up
 *		
 *
***************************************************************************************************************/

static const char *shmFileRoot = "/tmp/LTXInventoryShm";

extern TEXT sim_tester_name[];

void LoadInventoryToSharedMem ( void )
{
	//	make System V share memory behave a little like POSIX shared memory
	//	at least as far as key generation is concerned

	//	NOTE : 	Still needs more consideration to handle the case where the key is already used

	//	NOTE :	There is the issue that DriverManager/Driver unit test may connect to this memory 
	//			yet it has no knowledge of the power up process that created this segment

	char   shmFileName[ 128 ];
	strcpy( shmFileName, shmFileRoot );
	if (strlen(sim_tester_name) > 0)	//	allows sharing of CPU among sims
	{
		strcat( shmFileName, "_" );
		strcat( shmFileName, sim_tester_name );
	}

	int  oldMask = umask ( 0 );									//	SPR 137315 - in case user mask too restrictive
	if ( access( shmFileName, F_OK ) != 0 )
	{
		int fd = open( shmFileName, O_CREAT | O_TRUNC, 0666 );	//	SPR 137315 - change permissions from 0444
		if ( fd == -1 ) 
		{
            char szError[1024];
			pr( P_STD, "     Failed to create file '%s' : %s\n", shmFileName, strerror_r(errno, szError, 1024) );
		}
		else
		{
			close( fd );	//	only wanted to create the file, now we are done
		}
	}
	umask ( oldMask );											//	SPR 137315 - restores user's mask

	key_t	shmCrateDataKey = ftok(  shmFileName, 16 );
	if ( shmCrateDataKey == -1 )
	{
        char szError[1024];
		pr( P_STD, "     Failed to find file '%s' : %s\n", shmFileName, strerror_r(errno, szError, 1024) );
		return;
	}

	int 	inventoryShm 	= shmget( shmCrateDataKey, MaxMemForSharedInv, 0666 | IPC_CREAT );
	void 	*memBase 		= shmat( inventoryShm, NULL, 0 );
	void	*topOfShm 		= memBase; 

	SharedInventoryShmId = inventoryShm;

	//	pr( P_STD, "\n\n   ======>>>>  key %8X : inventoryShm %8x : MemBase %8p  : TopOfHeap %8p  : NumCrates %d\n", 
	//			shmCrateDataKey, inventoryShm, memBase, topOfShm, CRATE_DATA_TBL_SIZE );

	//	class members reside outside of shared memory for utl_SharedCrateData and utl_SharedResources
	//	this allows each process to reference pointers from its own reference point
	//

	utl_SharedCrateData	*pSCD = (utl_SharedCrateData *) new utl_SharedCrateData
			( (void *)(reinterpret_cast<uintptr_t>(memBase) + OffsetForCrateData), CRATE_DATA_TBL_SIZE, true );
	//	pSCD->DebugDump();

	//
	//	no longer need pointer once shared memory is loaded so remove it
	//
	if ( pSCD != NULL )
	{
		delete pSCD;
	}

#if 0
	utl_SharedResources *pSRes = (utl_SharedResources *) new utl_SharedResources
			( (void *)((unsigned int)memBase + OffsetForResources), TM_TABLE_SIZE, true );
	//	pSRes->DebugDump();

	//
	//	no longer need pointer once shared memory is loaded so remove it
	//
	if ( pSRes != NULL )
	{
		delete pSRes;
	}
#endif

	// shmctl( inventoryShm, IPC_RMID, NULL );

}


/***************************************************************************************************************/
/*-h- void GetInventoryFromSharedMem ( utl_SharedCrateData **shrCrateDataPtr, utl_SharedResources **shrResourcePtr  )
 *
 *	Retrieves class utl_SharedCrateData from location MemBase + OffsetForCrateData in Shared Memory
 *	Retrieves class utl_SharedResources from location MemBase + OffsetForResources in Shared Memory
 *	Gets in inventory data from power up
 *		
 *
***************************************************************************************************************/

void GetInventoryFromSharedMem ( utl_SharedCrateData **shrCrateDataPtr
								 )
{
	//	make System V share memory behave a little like POSIX shared memory
	//	at least as far as key generation is concerned

	//	NOTE : 	Still needs more consideration to handle the case where the key is already used

	//	NOTE :	There is the issue that DriverManager/Driver unit test may connect to this memory 
	//			yet it has no knowledge of the power up process that created this segment

	char   shmFileName[ 128 ];
	strcpy( shmFileName, shmFileRoot );
	if (strlen(sim_tester_name) > 0)	//	allows sharing of CPU among sims
	{
		strcat( shmFileName, "_" );
		strcat( shmFileName, sim_tester_name );
	}

	key_t	shmCrateDataKey = -1;
	if ( access( shmFileName, F_OK ) == 0 )
	{
		shmCrateDataKey = ftok(  shmFileName, 16 );
	}

	if ( shmCrateDataKey == -1 )
	{
        char szError[1024];
		pr( P_STD, "     Failed to find file '%s' : %s\n", shmFileName, strerror_r(errno, szError, 1024) );
		return;
	}

	int	inventoryShm 	= shmget( shmCrateDataKey, MaxMemForSharedInv, 0 );
	if ( inventoryShm < 0 )
	{
		pr( P_STD, "     Failed to get Inventory Shared Memory\n" );
		*shrCrateDataPtr = NULL;
		return;
	}

	void *memBase 		= shmat( inventoryShm, NULL, 0 );
	if ( memBase < reinterpret_cast<void*>(0) )
	{
		pr( P_STD, "     Failed to attach Inventory Shared Memory\n" );
		*shrCrateDataPtr = NULL;
		return;
	}

	void *topOfShm 		= memBase; 


	//	pr( P_STD, "\n\n   ======>>>>  key %8X : inventoryShm %8x : MemBase %8p  : TopOfHeap %8p  : NumCrates %d\n", 
	//			shmCrateDataKey, inventoryShm, memBase, topOfShm, CRATE_DATA_TBL_SIZE );

	//	class members reside outside of shared memory for utl_SharedCrateData and utl_SharedResources
	//	this allows each process to reference pointers from its own reference point
	//

	utl_SharedCrateData *lclShrCrateDataPtr = (utl_SharedCrateData *) new utl_SharedCrateData
			( (void *)(reinterpret_cast<uintptr_t>(memBase) + OffsetForCrateData), CRATE_DATA_TBL_SIZE, false );
	//	lclShrCrateDataPtr->DebugDump();

	if ( lclShrCrateDataPtr != NULL )
	{
		*shrCrateDataPtr = lclShrCrateDataPtr;
	}
	else
	{
		pr( P_STD, "     Failed to map Inventory Shared Memory\n" );
		*shrCrateDataPtr = NULL;
	}


#if 0
	utl_SharedResources *lclShrResourcePtr = (utl_SharedResources *) new utl_SharedResources
			( (void *)((unsigned int)memBase + OffsetForResources), TM_TABLE_SIZE, false );
	lclShrResourcePtr->DebugDump();

	if ( lclShrResourcePtr != NULL )
	{
		*shrResourcePtr = lclShrResourcePtr;
	}
	else
	{
		*shrResourcePtr = NULL;
	}
#endif

	// shmctl( inventoryShm, IPC_RMID, NULL );

}


/***************************************************************************************************************/
/*-h- void ReleaseInventorySharedMemory ( void )
 *
 *	If this is the evtc process (i.e. SharedInventoryShmId != -1 ), release the shared memory
 *		
 *
***************************************************************************************************************/

void  ReleaseInventorySharedMemory ( void )
{
	if ( SharedInventoryShmId >= 0 ) 
	{
		shmctl( SharedInventoryShmId, IPC_RMID, NULL );
		SharedInventoryShmId = -1;

		char   shmFileName[ 128 ];
		strcpy( shmFileName, shmFileRoot );
		if (strlen(sim_tester_name) > 0)	//	allows sharing of CPU among sims
		{
			strcat( shmFileName, "_" );
			strcat( shmFileName, sim_tester_name );
		    unlink( shmFileName );
		}
	}
}

/***************************************************************************/
/* This function finds a SLOT data in the table given the crate data and slot
 * num. It returns the SLOT_DATA at the location and if a third parameter is
 * passed, it returns the index of that slot in the crate.
 *
 * If it's the backplane found, 0xFFFF is returned as the index
 ***************************************************************************/
SLOT_DATA *find_slot (CRATE_DATA *crate, COUNT slot, WORD *si)
    {
    if (!crate)
        return NULL;

    if (crate->board_ct == 0) //no board
        return NULL;
    
    SLOT_DATA  *board = 0;
    int       high = crate->board_ct - 1; //use int instead of WORD to prevent underflow/overflow
    int       low = 0;
    int       mid = (low + high) >> 1;
              
    //TRACE trace("find_slot");
    //use binary search instead of linear search, for quick result, try to use the
    //slot number as index first, which usually works for the first several entries
	if (slot < crate->board_ct && crate->board_data[slot].slot == slot)
		{
		if (si)
		{
			*si = slot == BP_SLOT_NUM(crate->num) ? BP_SLOT_ID : slot;
		}
		return (crate->board_data + slot);
		}
    else //try binary search
        {
        while (low <= high)
            {
            if (crate->board_data[mid].slot == slot)
                {
                if (si)
					*si = slot == BP_SLOT_NUM(crate->num) ? BP_SLOT_ID : mid;
                return (crate->board_data + mid);
                }
            else if (crate->board_data[mid].slot > slot)
                {
                high = mid - 1;
                }
            else
                {
                low = mid + 1;
                }
            mid = (low + high) >> 1;
            }
        }

    if (si)
        *si = low; //this is where it should be(for add etc)
    
    return ( NULL ) ;
    }


/***************************************************************************/
/* This function finds a SLOT data in the table given the crate num and slot
 * num. It returns the SLOT_DATA at the location and if a third parameter is
 * passed, it returns the index of that slot in the crate.
 ***************************************************************************/
SLOT_DATA * find_slot(WORD cn, WORD sn, WORD *si)
    {
    return find_slot(get_crate(cn), sn, si);
    }

/***************************************************************************/
/* This function just return the SLOT_DATA at index "si" for the given crate
***************************************************************************/
SLOT_DATA * get_slot(WORD cn, WORD si)
    {
    if (cn < CRATE_DATA_TBL_SIZE && crate_data[cn])
        {
        if (si == BP_SLOT_ID)
            return bp_brd_slot(crate_data[cn]);
        if (si < crate_data[cn]->board_ct)
            return (crate_data[cn]->board_data + si);
        }

    return NULL;
    }

/***************************************************************************/
/* This function gets the board handle for the given slot in a crate
***************************************************************************/
BDB_REF get_board_bdb_ref(WORD cn, WORD sn)
    {
    WORD si = 0;
    if (find_slot(cn, sn, &si))
        return ((cn << BDB_REF_CRATE_SHIFT) | si);
    return ILLEGAL_BDB_REF;
    }

/***************************************************************************/
/* This function updates backplane of an extm crate
 * the slot number of "slot" is 0
 ***************************************************************************/

BOOL add_extm_bp_slot(WORD cn, SLOT_DATA *slot)
    {
    //first tell if the crate exists
    if (cn >= CRATE_DATA_TBL_SIZE)
        return FALSE; //exceed limit

    if (crate_data[cn] && slot->slot == BP_SLOT_NUM(crate_data[cn]->num))
        {
#if 0
        if (!crate_data[cn]->bp_data)
            crate_data[cn]->bp_data = (SLOT_DATA *)calloc(1, sizeof(SLOT_DATA));
#endif
		SLOT_DATA *bp_slot = bp_brd_slot(crate_data[cn]);
		if(!bp_slot) 
			return FALSE;

		bp_slot->slot = BP_SLOT_NUM(cn);
		bp_slot->data = slot->data;
		bp_slot->name_filter = slot->name_filter;
		if(cn != CX_TESTHEAD_CRATE_NUM) {
			if (bp_slot->config)
				free (bp_slot->config); //free mem first
			bp_slot->config = slot->config;
		}
        return TRUE;
        }
    return FALSE;
    }

/***************************************************************************/
/* This function adds a slot to a given crate, mostly used for creating the
 * complete tester crate database and used in inventory
 *
 * It returns TRUE is added, otherwise FALSE. The "slot" has it's slot number
 * information and it's added ordered by slot number
 *
 * If the slot number of "slot" is 0, that means it belongs to the backplane
 * slot.
 ***************************************************************************/
BOOL add_slot_sorted(WORD cn, SLOT_DATA *slot)
    {
    //first tell if the crate exists
    if (cn >= CRATE_DATA_TBL_SIZE)
        return FALSE; //exceed limit

    if (crate_data[cn])
        {
        //search for the slot, if it's already there, don't add
            
        WORD pos = 0;
        if (find_slot(cn, slot->slot, &pos))
            return FALSE;
        else
            {//add one slot
            if (crate_data[cn]->bd_alloc_ct <= crate_data[cn]->board_ct)
                {
                //resize
                crate_data[cn]->bd_alloc_ct += BD_ALLOC_INC;
                crate_data[cn]->board_data = (SLOT_DATA *)realloc(crate_data[cn]->board_data,
                                                                  sizeof(SLOT_DATA) * crate_data[cn]->bd_alloc_ct);
                }
            for (int i = crate_data[cn]->board_ct; i > pos; i--)
                crate_data[cn]->board_data[i] = crate_data[cn]->board_data[i-1]; //shift
            crate_data[cn]->board_data[pos] = *slot;
			if ( !slot->slot && cn == GENERIC_TESTHEAD_CRATE_NUM) //backplane
				crate_data[cn]->board_data[pos].slot = GENERIC_TESTHEAD_BP_SLOT_NUM; 
            crate_data[cn]->board_ct++; //increase
            return TRUE;
            }
        }
    else //currently only this one will be used.
        {
        //crate does not exist yet, this slot will be the first one
        crate_data[cn] = ( CRATE_DATA *)calloc(1, sizeof(CRATE_DATA));
        //because it's calloc-ed, all member value of "0" will be OK
        crate_data[cn]->head = 1; //hard set
        //set crate num
        crate_data[cn]->num = cn;
            {
            crate_data[cn]->board_ct = 1;
            crate_data[cn]->bd_alloc_ct = BD_ALLOC_INC;
            crate_data[cn]->board_data = (SLOT_DATA *)calloc(crate_data[cn]->bd_alloc_ct, sizeof(SLOT_DATA));
            //assgin the value, because when we free the crate_data database we free
            //all dynamic memory, here we will assume "slot" is from a dynamically
            //allocated memory location
            crate_data[cn]->board_data[0] = *slot; //copy all members, include pointers
			if ( !slot->slot && cn == GENERIC_TESTHEAD_CRATE_NUM) //backplane
				crate_data[cn]->board_data[0].slot = GENERIC_TESTHEAD_BP_SLOT_NUM; 
            }
        return TRUE; //added
        }
    }

BOOL add_slot_sorted(WORD cn, WORD sn, WORD id, WORD var, WORD rev, WORD pfx, LWORD snum)
    {
#if 0
    SLOT_DATA slot = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA slot;

	memset( &slot, 0, sizeof( slot ) );
#endif
    slot.slot = sn;
#if 0
    slot.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
    slot.data.id = id;
    slot.data.variation = var;
    slot.data.rev_level = rev;
    slot.data.pn_pfx = pfx;
    slot.data.snum = snum;

    return add_slot_sorted(cn, &slot);
    }

BOOL add_slot_sorted(WORD cn, WORD sn, BOARD_DATA data)
    {
#if 0
    SLOT_DATA slot = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA slot;

	memset( &slot, 0, sizeof( slot ) );
#endif
    slot.slot = sn;
#if 0
    slot.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
    *(slot.data) = data;
#else
    slot.data = data;
#endif

    return add_slot_sorted(cn, &slot);
    }


/***************************************************************************/
/* This function appends a slot to the end of a crate board array. It is assumed
 * that the newly added slot has a slot number bigger than any of the existing
 * slots(boards) in the crate to be added into.

 * It is the user's responsibility to make sure the assumption is correct. If so,
 * it will make adding a slot to a crate much faster.
 ***************************************************************************/
VOID append_slot(WORD cn, SLOT_DATA *slot)
    {
    if (cn < CRATE_DATA_TBL_SIZE)
        {
        if (crate_data[cn])
            {
            if (crate_data[cn]->bd_alloc_ct <= crate_data[cn]->board_ct)
                {
                //resize
                crate_data[cn]->bd_alloc_ct += BD_ALLOC_INC;
                crate_data[cn]->board_data = (SLOT_DATA *)realloc(crate_data[cn]->board_data,
                                                                  sizeof(SLOT_DATA) * crate_data[cn]->bd_alloc_ct);
                }
            crate_data[cn]->board_data[crate_data[cn]->board_ct] = *slot;
			if ( !slot->slot && cn == GENERIC_TESTHEAD_CRATE_NUM) //backplane
				crate_data[cn]->board_data[crate_data[cn]->board_ct].slot = GENERIC_TESTHEAD_BP_SLOT_NUM; 

            crate_data[cn]->board_ct++;
            }
        else //crate not init yet
            (VOID)add_slot_sorted(cn, slot);
        }
    }

/***************************************************************************/
/* This function add a slot to a given crate, it does not care if the slots are
 * ordered. Basically it is the same as append_slot.
 *
 * This is very useful where a lot of slots to be added into a crate, instead
 * of calling add_slot_sorted, which does a sort every time and it's expensive,
 * this function just append the slot to the end of the slot array. After the
 * crate is fully filled with all slots, user should call sort_crate to sort
 * the slots in the crate according to the slot numbers in increasing orde
 ***************************************************************************/
VOID add_slot(WORD cn, SLOT_DATA *slot)
    {
    append_slot(cn, slot);
    }




///////////////////////////////////////////////////////////////////////////
//
// Database Board Level Access Routines
//
///////////////////////////////////////////////////////////////////////////


/***************************************************************************/
/* This function set the user configured board data given crate and slot
 * number.
 ***************************************************************************/
VOID set_board_config(SLOT_DATA *board, SLOT_CONFIG *cfg)
    {
    if (board)
        {
        if ( board->config && (board->config != &pseudo_cfg))
            {
            BASELINE_LIST *save_ptr = 0; 
            while ( NULL != board->config->bl_list )
                {
                /* free the linked list of baselines */
                save_ptr = board->config->bl_list->next;
                free ( board->config->bl_list->iu_name );
                free ( board->config->bl_list );
                board->config->bl_list = save_ptr;
                }
            free ( board->config ) ;
            }
        board->config = cfg;
		board->dev_type = DEV_UNCONFIGURED;
        }
    }


/***************************************************************************/
/* This function set the user configured board data to the address of the static
 * pseudo config data, this is used where the real config data does not exist(i.e.
 * it's not configured in user_config file), but we need it's "config" member
 * to exist to make it's status as "installed". The memory pointed by "config"
 * will not be freed in this case
 ***************************************************************************/
VOID set_board_pseudo_config(SLOT_DATA *board)
    {
    set_board_config(board, &pseudo_cfg);
    }






VOID set_board_hw_data(SLOT_DATA *slot_data, BOARD_DATA *data)
    {
#if 0
    if (!slot_data->data)
        slot_data->data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
    *(slot_data->data) = *data; //replace with new value
#else
    slot_data->data = *data; //replace with new value
#endif
    }

VOID set_board_hw_data(SLOT_DATA *slot, BOARD_DATA data)
    {
    set_board_hw_data(slot, &data);
    }

VOID set_board_hw_data(SLOT_DATA *slot, WORD id, WORD var, WORD rev, WORD pfx, LWORD snum)
    {
    BOARD_DATA data = {id, var, rev, pfx, snum,0,NULL};
    set_board_hw_data(slot, data);
    }



extern "C"
{
    static int slot_compare(const void *s1, const void *s2)
        {
        return (((SLOT_DATA *)s1)->slot - ((SLOT_DATA *)s2)->slot);
        }
}

/***************************************************************************/
/* This function sorts the slots in a crate using increasing slot number.
 * Normally the slots in a crate should be natually sorted, in case add_slot
 * is used and the slots are not ordered, call this function to order it
 ***************************************************************************/
VOID sort_crate_slots(WORD cn)
    {
    if (cn < CRATE_DATA_TBL_SIZE && crate_data[cn])
        qsort(crate_data[cn]->board_data, crate_data[cn]->board_ct, sizeof(SLOT_DATA), slot_compare);
    }

/***************************************************************************/
/* This function returns the text for a board status
 ***************************************************************************/
static const TEXT * BD_STS_TEXT[BD_LAST_STS] = {
    "Missing",
    "Installed",
    "Available"
};

const TEXT * get_board_status_txt(BD_STS sts)
    {
    return BD_STS_TEXT[sts];
    }

BD_STS get_board_status(WORD cn, SLOT_DATA *board)
    {

    if (board->data.id)
        {
        //if ( board->config || Is_Fusion_Pseudo_Crate(cn) || Is_Extm_Crate (cn) )
            return BD_INSTALLED;
        //else
        //    return BD_AVAILABLE;
        }
    else
        {
        if (board->config)
            return BD_MISSING;
        else
            return BD_LAST_STS;
        }
    }

#define CHARS_IN_REV            2
#define SERIAL_MASK             0x00FFFFFFL
#define SERIAL_SHIFT            24

/***************************************************************************/
/* This function dumps the entire content of a crate
***************************************************************************/
VOID dump_crate(CRATE_DATA *crate, FILE *output)
    {
    if (crate)
        {
		const char* crate_name = crate_num_to_name(crate->num);
		if(!*crate_name) 
			return;
        fprintf(output, "\n\n=========================================================================================================\n");
        fprintf(output, "       Board Dump for Crate: %s\n", crate_name);
        fprintf(output, "=========================================================================================================\n");
        fprintf ( output, 
                  " %5s %8s %6s %5s %4s %8s   %-9s  %-19s  %-27s\n",
                  "Slot", "P/N Pfx", "Part", "Var", "Rev", "Serial", "Status", "Filter", "Name" );

        fprintf (output,"---------------------------------------------------------------------------------------------------------\n");
        SLOT_DATA *board = NULL;
        TEXT rev[ CHARS_IN_REV + 1 ];
        TEXT snum_char;
        LWORD snum_num;
        BD_STS bd_sts = BD_LAST_STS;
		for (int i =0; i < crate->board_ct;i++)
			{
			board = crate->board_data + i;
            if (board)
                {
                bd_sts = get_board_status(crate->num, board);
                if (bd_sts == BD_LAST_STS)
                    continue;
                fprintf ( output,  " %5d", board->slot );
                if(bd_sts == BD_MISSING)
                    {
                    //print config data
                    fprintf ( output,  " %8d", board->config->board_spec.pn_pfx );
                    fprintf ( output,  " %6d", board->config->board_spec.id );
                    fprintf ( output,  " %5d", board->config->board_spec.variation  );

                    strncpy ( rev, (TEXT *) &(board->config->board_spec.rev_level), CHARS_IN_REV );
                    rev [ CHARS_IN_REV ] = '\0';
                    fprintf ( output,  " %2s%-2s", "", rev );

                    snum_num  = (signed int) ( board->config->board_spec.snum &  SERIAL_MASK  );
                    if ( SERIAL_MASK == snum_num )  snum_num = 0L;

                    snum_char = (char) ( board->config->board_spec.snum >> SERIAL_SHIFT );
                    if ( ! isalpha ( snum_char ) )    snum_char = ' ';

                    fprintf ( output, " %1c%-8.8ld", snum_char, snum_num );
                    }
                else
                    {
                    fprintf ( output,  " %8d", board->data.pn_pfx );
                    fprintf ( output,  " %6d", board->data.id );
                    fprintf ( output,  " %5d", board->data.variation  );

                    strncpy ( rev, (TEXT *) &(board->data.rev_level), CHARS_IN_REV );
                    rev [ CHARS_IN_REV ] = '\0';
                    fprintf ( output,  " %2s%-2s", "", rev );

                    snum_num  = (signed int) ( board->data.snum &  SERIAL_MASK  );
                    if ( SERIAL_MASK == snum_num )  snum_num = 0L;

                    snum_char = (char) ( board->data.snum >> SERIAL_SHIFT );
                    if ( ! isalpha ( snum_char ) )    snum_char = ' ';

                    fprintf ( output, " %1c%-8.8ld", snum_char, snum_num );
                    }

                fprintf ( output, " %-10s", get_board_status_txt(bd_sts));

                if ( board->name_filter )
                    {
					fprintf ( output,  " %-20s", board->name_filter->filter );
					fprintf ( output,  " %-28s", board->name_filter->name );
                    }
                fprintf(output, "\n");
                }
            }
        }
    }

/*-h- VOID board_database_display_header ( FILE *output )
 * 
 *       output         - The file handle to write to
 *
 * This function displays the header for the output list of 
 * the function board_database_display_handle.
 */
VOID board_database_display_header ( FILE *output )
    {
        fprintf ( output,
                "\n  %-11s %5s %8s %6s %5s %4s %8s   %-9s  %-19s  %-27s",
                "Crate", "Slot", "P/N Pfx", "Part", "Var", "Rev", "Serial", "Status", "Filter", "Name" );
    }


/*-h- VOID board_database_display_bdb_ref( FILE *output, 
 *                                        BDB_REF board )
 * 
 *       output         - The file handle to write to
 *       board          - The handle to display
 *
 * This function displays in a semi-formatted printf(), all the information
 * pertaining to 'board'.  If 'display_header' is true, then a header
 * naming the columns is also displayed.
 */
VOID board_database_display_bdb_ref( FILE *output, BDB_REF board, BOOL zero_based )
    {
		const char* crate_name = crate_num_to_name((board >> BDB_REF_CRATE_SHIFT) & CRATE_NUM_MASK);
		if(!*crate_name) 
			return;

	SLOT_DATA *board_record = NULL;
    NAME_FILTER_ENTRY  *name_filter;
    TEXT rev[ CHARS_IN_REV + 1 ];
    TEXT snum_char;
    LWORD snum_num;

    /* Set a pointer to the database entry indexed by the handle */
    board_record = get_slot((board >> BDB_REF_CRATE_SHIFT) & CRATE_NUM_MASK, board & SLOT_NUM_MASK);
    if( board_record )
        {
        name_filter = board_record->name_filter;
        }
    else
        {
        name_filter = (NAME_FILTER_ENTRY  *)NULL;
        }

    fprintf ( output,  "\n" );

    fprintf ( output,  " %-12s", crate_name);

	if ( zero_based == FALSE )
	{
		fprintf ( output,  " %5d", board_record->slot );
	}
	else
	{
		fprintf ( output,  " %5d",	( board_record->slot > 0 ) ? ( board_record->slot - 1 ) : 0 );
	}
    fprintf ( output,  " %8d", board_record->data.pn_pfx );
    fprintf ( output,  " %6d", board_record->data.id );
    fprintf ( output,  " %5d", board_record->data.variation  );

    strncpy ( rev, (TEXT *) &(board_record->data.rev_level), CHARS_IN_REV );
    rev [ CHARS_IN_REV ] = '\0';
    fprintf ( output,  " %2s%-2s", "", rev );

    snum_num  = (signed int) ( board_record->data.snum &  SERIAL_MASK  );
    if ( SERIAL_MASK == snum_num )  snum_num = 0L;

    snum_char = (char) ( board_record->data.snum >> SERIAL_SHIFT );
    if ( ! isalpha ( snum_char ) )    snum_char = ' ';

    fprintf ( output, " %1c%-8.8ld", snum_char, snum_num );

    fprintf ( output, " %-10s", get_board_status_txt(get_board_status((board >> BDB_REF_CRATE_SHIFT) & CRATE_NUM_MASK, board_record)));

    if ( name_filter )
        {
        fprintf ( output,  " %-20s", name_filter->filter );
        fprintf ( output,  " %-28s", name_filter->name );
        }

    }

/***************************************************************************/
/* This function dumps the entire content of the board database
***************************************************************************/
VOID dump_board_database(FILE *output)
    {
    fprintf(output, "\n*****************************************************\n");
    fprintf(output, "*    Tester board database dump for all crates      *\n");
    fprintf(output, "*****************************************************\n");
    for (int i = 0; i < CRATE_DATA_TBL_SIZE; i++)
        {
        if (i != COOLER_CRATE_NUM) //don't dump out the FUSIION_L2L_COOLER crate, we don't inventory it yet
            dump_crate (crate_data[i], output);
        }
    }

/////////////////////////////////////////////////////////////////////////////
//
//Tester Crates Power Status APIs
//
/////////////////////////////////////////////////////////////////////////////
BOOL crate_powered_down(WORD cn)
    {
    return ((cn < CRATE_DATA_TBL_SIZE) ? crates_powered_down[cn] : FALSE);
    }

/////////////////////////////////////////////////////////////////////////////
//
//Tester Board Database Board Handle APIs - serves the "restricted_xxx" functions
//
/////////////////////////////////////////////////////////////////////////////
/*
 * Note the convention here: any function that takes a WORD "handle", which is actually the index
 * to the board handle in the "board_bdb_refs" array
 *
 * Why we need the BDHANDLE: BDHANDLE was defined as a WORD and all "restricted_xxx"
 * BIFs use a WORD as board handle; even worse, cadence only support word list (no lword
 * list), so we have no choice but to maintain backward compatibility.
 */
/***************************************************************************/
/* This function creates the board handle array, it should be called immediately
 * after the entire board database is created and before any board handle related
 * functions are used.
 *
 * Note: it only creates handle for those boards that exist
***************************************************************************/
VOID create_tester_board_bdb_refs()
    {
    if (board_bdb_refs)
        {
        free(board_bdb_refs); //free old memory
        board_bdb_refs = NULL;
        board_handle_ct = 0;
        }
    
    CRATE_DATA *crate = NULL;
    BOOL overflow = FALSE; //check if we have too many board(exceed the maximum of a WORD)
    WORD bd_ct = 0;
    
    for (int i = 0; i < CRATE_DATA_TBL_SIZE; i++)
        {

		SLOT_DATA* bp_data = bp_brd_slot(crate_data[i]);
		if ((crate = crate_data[i]) && !crate_powered_down(i) && crate->board_ct && bp_data && bp_data->dev_type) //we require the crate to have backplane data
			{
            bd_ct = crate->board_ct; 
            if ((ILLEGAL_BD_HANDLE - board_handle_ct) < bd_ct)
                {
                overflow = TRUE;
                bd_ct = ILLEGAL_BD_HANDLE - board_handle_ct;
                pr (P_BTUP,
                    "\n\nWarning: the current software assumes there will be maximum %d boards\n"
                    "presented in a tester, this tester has more than that when processing crate\n"
                    "%d, the extra boards in this crate along with the remaining crates that are\n"
                    "not processed yet will not be counted into the board handle array, and the\n"
                    "restricted_board_xxx related BIFs will not work on those boards that are not\n"
                    "added here. Other than that, everything else should work fine!!!\n\n",
                    ILLEGAL_BD_HANDLE, crate->num);
                }
            board_bdb_refs = (LWORD *)realloc(board_bdb_refs, (board_handle_ct + bd_ct) * sizeof(LWORD));
            crate_bd_handles[i] = board_handle_ct; //start location - note: i == crate->num
            for (int j = 0; j < bd_ct; j++) //this should be bounded to 0xFFFF
            {
                if (crate->board_data[j].data.id)
				{
					board_bdb_refs[board_handle_ct++] = (crate->num << BDB_REF_CRATE_SHIFT) | (j==BP_SLOT_NUM(crate->num) ? BP_SLOT_ID : (j & SLOT_NUM_MASK));
				}
            }

            if (overflow)
                break; //get out
            }
        }
    board_bdb_refs = (LWORD *)realloc(board_bdb_refs, board_handle_ct * sizeof(LWORD)); //adjust memory usage (not really necessary)
    }

//this function returns the board_bdb_refs and the count information
BDB_REF* get_board_bdb_refs(WORD *ct)
    {
    if (ct)
        *ct = board_handle_ct;
    return board_bdb_refs;
    }

//this function returns the number of board handles
WORD get_board_handle_count()
    {
    return board_handle_ct;
    }

/*-h- BOOL is_a_legal_bd_handle ( WORD handle )
 *
 * This function returns TRUE if the handle input is in the range of 
 * board database entries.
 *
 * currently a board handle is defined within 0-0xFFFF and 0xFFFF is defined
 * as the illegal handle
 */
BOOL is_a_legal_bd_handle ( WORD handle )
    {
    return ( (handle < board_handle_ct) );
    }

/***************************************************************************/
/* This function returns the "board handle" given the board BDB_REF
 * Note: this function assumes the board given by 'ref' actually exists.  
***************************************************************************/
BDHANDLE bdb_ref_to_board_handle(BDB_REF ref)
    {
    WORD cn = ref >> BDB_REF_CRATE_SHIFT;
    WORD si = 0; //slot index
    if (Is_Valid_Crate(cn))
        {
        if ((si = (ref & SLOT_NUM_MASK)) == BP_SLOT_ID)
            {    
            if ((board_bdb_refs[crate_bd_handles[cn]] & SLOT_NUM_MASK) != BP_SLOT_ID)
                {
                //double check if the backplane really exists
                return ILLEGAL_BD_HANDLE;
                }
            else
                {
                return crate_bd_handles[cn];
                }
            }
        else
            {
            //not a backplane, search until the next crate starts (we can use binary search, but since
            //the linear search only compares simple WORD, it should be fast enough)
            int sc = cn + 1; //end the next crate (search scope)
            while (sc < CRATE_DATA_TBL_SIZE && crate_bd_handles[sc] == 0)
			{
                sc++;
			}
            int up = (sc < CRATE_DATA_TBL_SIZE) ? crate_bd_handles[sc] : board_handle_ct; //upper limit
            for (int i = crate_bd_handles[cn]; i < up; i++)
                {
                if (board_bdb_refs[i] == ref)
					{
                    return i;
					}
                }
            }
        }
    return ILLEGAL_BD_HANDLE;
    }

/***************************************************************************/
/* This function returns the "board bdb_ref" given the board handle
***************************************************************************/
BDB_REF board_handle_to_bdb_ref(BDHANDLE handle)
    {
    return ((handle < board_handle_ct) ? board_bdb_refs[handle] : ILLEGAL_BDB_REF);
    }


//board reference to slot num
WORD bdb_ref_to_slot_num (BDB_REF ref)
    {
    WORD cn = bdb_ref_to_crate_num(ref);
    WORD si = bdb_ref_to_slot_index(ref);

    if (si == BP_SLOT_ID) //backplane as slot 0
        return 0;

    CRATE_DATA *crate = get_crate(cn);
    if (crate && si < crate->board_ct)
        return crate->board_data[si].slot;
    else
        return ILLEGAL_SLOT_NUM;
    }

/***************************************************************************/
/* This function returns the board given it's board reference
***************************************************************************/
SLOT_DATA *get_board_from_bdb_ref(BDB_REF bd_ref)
    {
    SLOT_DATA  *board_record = NULL;
    WORD cn = bd_ref >> BDB_REF_CRATE_SHIFT;
    WORD si = bd_ref & SLOT_NUM_MASK;
    CRATE_DATA *crate = get_crate(cn);

    if (!crate || //crate does not exist
        // (si == BP_SLOT_ID && (!crate->bp_data)) || //want backplane and it does not exist
        (si != BP_SLOT_ID && si >= crate->board_ct)) //want board_data and exceed
        return NULL;
    
    /* Set a pointer to the database entry indexed by the handle */
    if (si == BP_SLOT_ID)
		board_record = bp_brd_slot(crate);
    else
        board_record = crate->board_data + si;

    return board_record;
    }


/***************************************************************************/
/* This function returns a backplane SLOT data of the given crate
 ***************************************************************************/
SLOT_DATA* bp_brd_slot (CRATE_DATA *cr)
{
	if (!cr)
		return NULL;

	return find_slot(cr, BP_SLOT_NUM(cr->num));
}

/***************************************************************************/
/* This function returns a backplane board name of the given crate
 ***************************************************************************/
const char* get_crate_name(CRATE_DATA *cr)
{
	SLOT_DATA* bp_slot = bp_brd_slot(cr);
	return bp_slot ? bp_slot->brd_name : "unknown crate name";
}

const char* crate_num_to_name ( int crate_num )
{
	switch (crate_num) {
	case 68:
		return "Pseudocrate";
	case 100:
	case 104:
		return "Rack";
	case 101:
	case 105:
		return "Testhead";
	case 132:
		return "HSS";
	}
	return "";
}

// Local Variables:
// c-file-style: "envision"
// End:
//

