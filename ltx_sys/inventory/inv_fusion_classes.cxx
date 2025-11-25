/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/* inv_fusion_classes.cxx  -  implementation of client side classes used in the
 *                            RPC communication with ev_exec   
 *
 *           Copyright 1998, LTX Corporation
 *
 *
 *
 *  Revision History:
 *
 *  00-12-14  vs        Added 'filter' and 'ee_array' to class IUBdInfo
 *  98-05-12  ll        Created
 */

#include "include/inv_bif_funct.h"

#define SERIAL_MASK 0x00FFFFFF

/* these macros are needed for TC_STACK_SET */
#define SIZE_MASK               0x7FFF
#define BITS_WORD               ( sizeof(WORD)*8 )
/* number of words for given set size */
#define TC_Set_Num_Words(x)     ( ( ( (WORD)(x) & (WORD)SIZE_MASK ) + BITS_WORD - 1)/ BITS_WORD )


/* ================================ class IUBdInfoBoardEntry ================================== */





/*-h- BOOL IUBdInfoBoardEntry:: set_board_data ( TEXT* iu_name, BDHANDLE hdl, STS &sts )
 * hdl      - board handle
 * iu_name  - the name of the IU
 *
 * This function retrieves the information from Inventory databases
 * and stores it in the private fields.
 */
BOOL IUBdInfoBoardEntry:: set_board_data ( TEXT* iu_name, BDHANDLE hdl , STS &sts )
    {
    SLOT_DATA *board = get_board_from_bdb_ref(board_handle_to_bdb_ref(hdl));
    LWORD status = 0;

    /* get board database record */
    if( ! board )
        {
        sts.error( STS_MSG,
                   (TEXT*)"IUBdInfoBoardEntry::set_board_data() - Can't get board database record for handle: %d \n",
                   hdl);
        return FALSE;
        }
    /* get channel information for this board */
    inv_restricted_board_chans ( iu_name, hdl, &bd_chans, &status );
    if( STS_OK != status )
        {
        bd_chans.set_size = 0;
        if( bd_chans.set_data )
            {
            free( bd_chans.set_data );
            bd_chans.set_data = NULL;
            sts.error( STS_WARN,
                       (TEXT*)"IUBdInfoBoardEntry::set_board_data() - Can't get board channel set info\n");
            }        
        }

    /* now we may set internal fields to  interesting us information */
    strncpy( bd_name, board->name_filter->name, MAX_BD_NAME_LEN );
    bd_name[MAX_BD_NAME_LEN] = '\0';
    bd_handle = hdl;
    crate = bdb_ref_to_crate_num(board_handle_to_bdb_ref(hdl));
    slot = board->slot;
    if (Is_Legal_Crate(crate)) //if it's synchro style eeprom based crates (0-64 & testhead)
        {
        //note: boards in pseudo crates do not have mc_mask and base_addr info
        mc_mask = (board->info) ? ((board->info->addr.tm_en > NO_EN) ?
                                   (0x01 << board->info->addr.tm_en) : 0) : 0;  //;
        base_addr = 0;
        }
    else //pseudo crates, digital crates, extm crates, hss crates etc.
        {
        mc_mask   = 0;
        base_addr = 0;
        }
    eeprom_id = board->data.id;       /* board part number */
    eeprom_var = board->data.variation;     /* board variation */
    eeprom_rev = board->data.rev_level;     /* board revision (2 ASCII chars) */
    eeprom_snum = board->data.snum & SERIAL_MASK;   /* board serial number */
    if (eeprom_snum == SERIAL_MASK)  eeprom_snum = 0;

    return TRUE;
    }

/* =============================== class IUBdInfoHeadEntry ==================================== */


BOOL IUBdInfoHeadEntry:: set_head_data ( TEXT *iu_name, TEXT *filter, STS &sts, TC_STACK_SET *set )
    {
    TC_STACK_LIST list = { 0, NULL };
    LWORD status = 0;

    /* zero/null all fields */
    hd_chans.set_size = bd_cnt = 0;
    hd_chans.set_data = NULL;
    //	bds = NULL;


    if( set == NULL )       /* no channel set passed to constructor */
        {
        /* get IU channels completed on this head */
    
        inv_all_chans( iu_name, &hd_chans, &status );
        if( STS_OK != status )
            {
            hd_chans.set_size = 0;
            if( hd_chans.set_data )
                {
                free( hd_chans.set_data );
                hd_chans.set_data = NULL;
                sts.error( STS_WARN,
                           (TEXT*) "IUBdInfoHeadEntry::set_head_data() - Can't get IU channel info\n");
                }
            return FALSE;
            }
        }
    else                    /* channel set given in the constructor parameters */
        {
        hd_chans.set_size = set->set_size;
        hd_chans.set_data = set->set_data;
        }
    
    /* now get board handles */
    inv_get_iu_board_handles ( iu_name, &hd_chans, filter, &list, &status );
    if( STS_OK != status )
        {
        if( list.list_data )
		{
            free( list.list_data );
            list.list_data = NULL;
		}
        sts.error ( STS_WARN, (TEXT*) "IUBdInfoHeadEntry::set_head_data() - Can't get IU board handles\n");
        return FALSE;
        }

    bd_cnt = list.list_size;

    /* create array of board objects */
    if (bds)
	{
        delete [] bds;
		bds = NULL;
	}
    if (list.list_size > 0)
        {
        bds = new IUBdInfoBoardEntry[list.list_size];
        if( ! bds )
            {
            if (list.list_data)
			{
                free (list.list_data);
                list.list_data = NULL;
			}
            sts.error ( STS_WARN, (TEXT*) "IUBdInfoHeadEntry::set_head_data() - Can't allocate memory for board objects\n");
            return FALSE;
            }
        }
    else
        {
        bds = NULL;
        if (list.list_data)
		{
            free (list.list_data);
            list.list_data = NULL;
		}
        return TRUE;
        }

    /* fill new objects with board data */
    for( int i = 0; i < list.list_size; i++ )
        {
        ((IUBdInfoBoardEntry *)&bds[i])->set_board_data ( iu_name, list.list_data[i], sts );
        }

    if (list.list_data)
	{
		/* free the list of the handles */
		free( list.list_data );
		list.list_data = NULL;
	}
    
    return TRUE;
    }

/* ========================= IUBdInfo ======================= */


/*-h- BOOL IUBdInfoHeadEntry:: read ( STRM &strm, STS &sts )
 *  strm    - the stream we are reading from
 *  sts     - the status object
 *
 * This method reads the object from the stream.
 * It returns TRUE  and sts==STS_OK if everything OK.
 * It returns False if EOF was encountered
 * Other errors are reported in sts
 */
//add member function to directly get data from inventory
BOOL IUBdInfo::set_iu_data(TEXT *iu_nm, TEXT *filtr, STS &sts)
    {
    TC_STACK_SET set = { 0, NULL };
    LWORD status = 0;
    int i = 0;
    BOOL err = FALSE;

    /* copy the name of the IU */
    strncpy( this->iu_name, iu_nm, MAX_IU_NAME );
    this->iu_name[MAX_IU_NAME] = '\0';

    /* copy the name of the filter */
    strncpy( this->filter, filtr, MAX_FILTER_NAME );
    this->filter[MAX_IU_NAME] = '\0';

        {
        inv_all_chans( iu_name, &set, &status );
        if( status != STS_OK )
            {
            sts.error(STS_WARN,
                      "IUBdInfo::set_iu_data() - Can't get channel info for IU: %s\n",
                      iu_name);
            
            set.set_size = 0;
            if( set.set_data )
                {
                free(set.set_data);
                set.set_data = NULL;
                }
            return FALSE;
            }
        
        if( set.set_size > 0 )            /* IU channels are present on this head */
            {
            /* call constructor, the channel array allocated in the inv_all_chans() */
            if (head)
                delete head; //free old memory if any
            head = new IUBdInfoHeadEntry();

            if( !(  head &&
                    ((IUBdInfoHeadEntry *)head)->set_head_data( iu_name, filter, sts, &set) &&
                    sts.ok() ) )
                {
                sts.error( STS_MSG,
                           "IUBdInfo::set_iu_data() - Can't set data for the head object\n");

                if (head)
				{
                    delete head;
					head = NULL;
				}
                
                return FALSE;
                }
            }
        else                                    /* set_size == 0 */
            {
	    if (head)
        {
			delete head; //free old memory if any
			head = NULL;
	    }
            /* just make sure there is no memory left allocated */
            if( set.set_data )
			{
                free( set.set_data );
                set.set_data = NULL;
			}

            }
        }
    
    return TRUE;

    }
