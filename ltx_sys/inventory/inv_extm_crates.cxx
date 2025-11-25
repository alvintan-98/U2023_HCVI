//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// inv_extm_crates.cxx  --  
//
// Separated out from inv_hw_prober.c to deal with EXTMs
//////////////////////////////////////////////////////////////////////
#include  <stdlib.h>
#include  <string.h>
#include  <strings.h>
#include  <unistd.h>
#include  <vector>

#include "include/values.h"
#include "include/global_opcodes.h"
#include "include/tc_apk.ph"
#include "include/tester_board_database.hxx"

#include "include/extm_opcodes.h"
#include "include/ltx_names.h"
#include "include/debug.hxx"

#include "include/tm_setup_cmds.ph" //for proc_send_apk
#include "include/pr_libs.hxx"
#include "include/proc_args.hxx"
#include "include/inv_name_filter.hxx"

#include "include/inv_top_manager.h"
#include "include/inv_extm_crates.hxx"
#include "mtplib/mtp_client.hxx"
#include "mtplib/tc_wrappers.hxx"
#include "testerbus/manager/InstanceTable.h"

using namespace LTXC;
using namespace std;

extern INT  CX_TH_TYPE;
BOOL ex_hf_adapter_flag = FALSE;

/* Note that any new extm crate must have an entry in the extm_crate_table below
 */
static INV_PSEUDO_CRATE extm_crate_table[] = {
/*    Part #                        Var                  Rev    Head Num     Crate Number               */
/*    ------                        ---                  ---    --------     ------------               */
    { TYPE_EXTM_CRATE,              0,                   REV_AA, 1          , EXTM_CRATE_NUM },          	/* EXTM_CRATE */
    { TYPE_CX_CRATE,                0,                   REV_A,  1          , CX_CRATE_NUM },            	/* CX_CRATE */
    { TYPE_CX_TESTHEAD,             0,                   REV_A,  1          , CX_TESTHEAD_CRATE_NUM },   	/* CX_TESTHEAD */
    { TYPE_EXTM_CRATE,              0,                   REV_A,  1          , TMU_CRATE_NUM },           	/* TMU_CRATE */
    { TYPE_GENERIC_CRATE,           0,                   REV_A,  1          , GENERIC_CRATE_NUM },          /* GENERIC_CRATE */
    { TYPE_GENERIC_TESTHEAD,        0,                   REV_A,  1          , GENERIC_TESTHEAD_CRATE_NUM }  /* GENERIC_TESTHEAD */
};

static INV_PSEUDO_CRATE cx_th_crate_table[] = {
/*    Part #                        Var                  Rev    Head Num     Crate Number               */
/*    ------                        ---                  ---    --------     ------------               */
    { TYPE_CX_TESTHEAD,             0,                   REV_A,  1          , CX_TESTHEAD_CRATE_NUM },   /* 0 */
    { TYPE_AMX_TESTHEAD,            0,                   REV_A,  1          , CX_TESTHEAD_CRATE_NUM },   /* 1 */
    { TYPE_EX_TESTHEAD,             1,                   REV_A,  1          , CX_TESTHEAD_CRATE_NUM },   /* 2 */
    { TYPE_DMX_TESTHEAD,            0,                   REV_A,  1          , CX_TESTHEAD_CRATE_NUM },   /* 3 */
    { TYPE_MX_TESTHEAD,             0,                   REV_A,  1          , CX_TESTHEAD_CRATE_NUM },   /* 4 */
    { TYPE_MX20C_TESTHEAD,         20,                   REV_A,  1          , CX_TESTHEAD_CRATE_NUM },   /* 5 */
    { TYPE_MX_TESTHEAD,             0,                   REV_A,  1          , CX_TESTHEAD_CRATE_NUM }    /* 6 */
};

static WORD NUM_CX_CRATES = 
         ( sizeof (cx_th_crate_table) / sizeof (INV_PSEUDO_CRATE) );

static WORD NUM_EXTM_CRATES = 
         ( sizeof (extm_crate_table) / sizeof (INV_PSEUDO_CRATE) );

//local functions
/* Inventory EXTM crate functions */

static VOID add_extm_inventory ( WORD extm_id, VOID **err_queue);
static BOOL extm_call_inventory ( WORD extm_id, EXTM_BOARD_ENTRY *extm_board_info, LWORD *num_boards_ptr );
static VOID check_extm_config (WORD cn, SLOT_DATA *entry, BOARD_DATA *data, WORD extm_id, VOID **err_queue);
static VOID check_extm_uninstalled ( VOID **err_queue);

static const char* crate_to_inventory(int iCrateNum);

/*-h- VOID inv_extm_crates ( COUNT  crate_num )
 * err_queue    - the standard error queue
 *
 * This routine is the entry point for EXTM crates inventory
 * 
 */
VOID inv_extm_crates(VOID **err_queue)
    {
    COUNT index = 0;
    INV_PSEUDO_CRATE *extm_crate = NULL;

    read_extm_inventory_files ( err_queue );
       if(PPU_A_CRATE)
    {
        for ( index = 0; index < NUM_EXTM_CRATES; index++)
        {
        extm_crate = &(extm_crate_table[index]);
        if(extm_crate->crate_number == ppu_hdwr.crate_num)
            {
            init_an_extm_crate (extm_crate, err_queue);
            break;
            }
        }
    }
    else
        init_extm_crates(err_queue);   
    
    extm_send_user_config(err_queue);

    if ( ! using_sim )
    {  
        std::vector< NEW_BOARD_ENTRY > refNewBoards;
        //	pr( P_BTUP, "    ====>>>> Calling GetUTLBoardInventory()\n" );
        if ( GetUTLBoardInventory( refNewBoards ) )
        {
            std::vector< NEW_BOARD_ENTRY >::iterator NBIter;
            //	pr( P_BTUP, "    ====>>>> Loading inventory\n" );
            for ( NBIter = refNewBoards.begin(); NBIter != refNewBoards.end(); NBIter++ )
            {
                CRATE_DATA *crate;
                SLOT_DATA* slot;
                BOOL noReconfigure = FALSE;
                //	pr( P_BTUP, "    ====>>>> Loading crate %d\n", NBIter->crate );
                
                // Note that add_slot_sorted() function is expensive performance-wise,
                // so a significant potential for the optimization exists.
                
                BOARD_DATA board_data = NULL_INIT_BOARD_DATA;
                board_data.id 		= NBIter->id;
                board_data.variation	= NBIter->var;
                board_data.rev_level	= NBIter->rev;
                board_data.pn_pfx   	= NBIter->pfx;
                board_data.snum	   	= NBIter->snum;
                
#if 0
                pr( P_BTUP, "    ====>>>> Loading rev_level %4c%c  %4c%c\n", 
                    ((char *)&(board_data.rev_level))[ 0 ], 
                    ((char *)&(board_data.rev_level))[ 1 ], 
                    ((char *)&(NBIter->rev))[ 0 ],
                    ((char *)&(NBIter->rev))[ 1 ] );
#endif
                
                if ( NBIter->slot > EXTM_MAX_BOARD_COUNT )
                    continue; // invalid slot;
                
                crate = get_crate( NBIter->crate );
                if (!crate)
                {
                    add_slot_sorted(NBIter->crate, NBIter->slot, board_data);
                    //pr(P_BTUP, "    =====>>>>Adding crate and  slot %d. Board \"%s\" id:%d-%d \n", NBIter->slot, NBIter->brd_name, NBIter->pfx, NBIter->id); 							
                    crate = get_crate( NBIter->crate );
                    slot = find_slot( NBIter->crate, NBIter->slot); 
                }
                else
                {
                    slot = find_slot( NBIter->crate, NBIter->slot); 
                    if (!slot)
                    {
                        add_slot_sorted(NBIter->crate, NBIter->slot, board_data);
                        //pr(P_BTUP, "    =====>>>>Adding slot %d. Board \"%s\" id:%d-%d \n", NBIter->slot, NBIter->brd_name, NBIter->pfx, NBIter->id); 
                        slot = find_slot( NBIter->crate, NBIter->slot); 
                    }
                    else 
                    {
			
                        if (slot->data.pn_pfx)
                        {
                            //pr( P_BTUP, "    ====>>>> Crate %d Board %d is already present in the database\n", NBIter->crate, NBIter->slot );
                            //pr(P_BTUP, "    =====>>>>Old data: Board \"%s\" id:%d-%d snum: %d\n", slot->brd_name, slot->data.pn_pfx, slot->data.id, slot->data.snum); 									
                            if (slot->data.pn_pfx == NBIter->pfx &&
                                slot->data.id == NBIter->id &&
                                slot->data.snum == NBIter->snum)
                                noReconfigure = TRUE;
                        }
                        if (!noReconfigure)
                        {
                            set_board_hw_data(slot, board_data);
                            //pr(P_BTUP, "    =====>>>>Loading slot %d of %d. Board \"%s\" id:%d-%d snum: %d\n", NBIter->slot, crate->board_ct, NBIter->brd_name, NBIter->pfx, NBIter->id, NBIter->snum); 
                        }
                    }
                }
		
                if(slot)
                {
                    //pr(P_BTUP, "    =====>>>>Slot %3d  Hardware board name is  \"%s\"\n", NBIter->slot, NBIter->brd_name); 
                    //pr(P_BTUP, "                         Config board name is  \"%s\"\n", slot->brd_name); 
                    slot->name_filter    	= NULL; 
                    slot->dev_type	=  DEV_UNCONFIGURED;
                    //							if (strlen((const char *)(NBIter->brd_name)) > 0)
                    //								strncpy( slot->brd_name,	(const char *)(NBIter->brd_name), MAX_BRD_NAME_LEN -1 );
                }
            }
        }
    }
    
    inventory_extm_hw (err_queue);
    }

/*-h- BOOL init_extm_crates ( VOID ** err_queue)
 * err_queue    - the standard error queue
 *
 * This routine adds baclplane inventory of all extm crates 
 * that are in user_config (initialized)
 * 
 */
VOID init_extm_crates ( VOID  **err_queue)
    {
    //WORD  head_input = 0;
    COUNT index = 0;
    INV_PSEUDO_CRATE *extm_crate = NULL;

    for ( index = 0; index < NUM_EXTM_CRATES; index++)
        {
        extm_crate = &(extm_crate_table[index]);
        init_an_extm_crate (extm_crate, err_queue);
        }

    BOOL processed = 0;    /* Add any other EXTM_CRATES that are in user_config */
    extm_crate = &(extm_crate_table[0]);  /*  Default EXTM_CRATE info     */
    WORD orig_cnum = extm_crate->crate_number; //save original crate number
    for ( WORD extm_crate_num = EXTM_FIRST_CRATE; extm_crate_num <= EXTM_MAX_CRATE; extm_crate_num++) 
        {
	//head_input = extm_crate->head_number;
        
	processed = 0;
	//make sure this crate is not already processed
	for ( index = 0; index < NUM_EXTM_CRATES; index++)
	    {
	    if (extm_crate_table[index].crate_number == extm_crate_num)
	        {
		processed = 1;
		break;
	        }
	    }

        if ( get_crate(extm_crate_num) && !processed )
            {
	    //temporarily set new crate number to call init_an_extm_crate, restore crate number after call - hack! yufeng 04/05/2004
	    extm_crate->crate_number = extm_crate_num;
	    init_an_extm_crate (extm_crate, err_queue);
	    extm_crate->crate_number = orig_cnum;
	    }
	}
    
    return;
    
    }


VOID init_an_extm_crate (INV_PSEUDO_CRATE *extm_crate, VOID  **/*err_queue*/ )
{
#if 0
    SLOT_DATA entry = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA entry;

	memset( &entry, 0, sizeof( entry ) );
#endif
    COUNT index = 0;
   /* Add extm backplanes to board table if user_config line is present.
    * All the backplanes are always 'present', even if they are completely empty. 
    */

    //if the crate is configured
    if ( get_crate(extm_crate->crate_number) )
        {
        if (extm_crate->crate_number == CX_TESTHEAD_CRATE_NUM ) 
            { 
            /* the CX_TH_TYPE is imported from proc_pwrup_config to index CX testhead type table */  
            if (debug_extm_inventory) pr (P_BTUP, "We are a CX testhead, check Imported CX_TH_TYPE = %d\n",CX_TH_TYPE);
            extm_crate = &(cx_th_crate_table[CX_TH_TYPE]);
            }
        entry.slot = BP_SLOT_NUM(extm_crate->crate_number); //backplane

#if 0
        entry.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
        entry.data.id = extm_crate->bp_part;
        entry.data.variation = extm_crate->bp_var;
        entry.data.rev_level = extm_crate->bp_rev;
        entry.data.pn_pfx    = 956;
        entry.name_filter     = NULL;

        set_board_pseudo_config(&entry); //set the pseudo config
        add_extm_bp_slot(extm_crate->crate_number, &entry);
    }
    
    return;
    
}



/*-h- VOID inventory_extm_hw (  VOID **err_queue )
 * err_queue    - the standard error queue
 *
 * This routine performs inventory of all the extm hardware 
 */
VOID inventory_extm_hw ( VOID **err_queue )
    {
    WORD extm_id = 0;
    CRATE_DATA *crate = 0;
    SLOT_DATA  *board = 0;
    COUNT       n = 0;
    WORD extm_crate ;

    //in the latest ENVISION version of this file, it has special processing for simulator,
    //should we do the same thing?  -- Yes.
    if (using_sim)    /*Just use user_config info, don't ask driver */
        { 
        for (extm_crate = EXTM_FIRST_CRATE; extm_crate<= EXTM_LAST_CRATE; extm_crate++ )
            {
            if ( (crate = get_crate(extm_crate)) )
                {
				board = bp_brd_slot(crate); //backplane
                if (board->data.id)
                    {
                    board->config->board_spec.id = board->data.id;
                    board->config->board_spec.variation = board->data.variation;
                    board->config->board_spec.rev_level = board->data.rev_level;
                    board->config->board_spec.pn_pfx = board->data.pn_pfx;
                    board->name_filter     = NULL;
                    }
                /* check all slots */
                for ( n = crate->board_ct, board = crate->board_data; n ; n--, board++ )
                    {
                    if( !board->config)
                        continue;

                    if ( *(board->extm_drvr_name) )
                        {
#if 0
                        board->data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
                        board->data.id = board->config->board_spec.id;
                        board->data.variation = board->config->board_spec.variation;
                        board->data.rev_level = board->config->board_spec.rev_level;
                        board->data.pn_pfx    = board->config->board_spec.pn_pfx;
                        board->name_filter     = NULL;            

                        /* If TH_TMBDFX then add companion NON-EE TH_FACFX  for SIM */  
                        if ((board->config->board_spec.pn_pfx == 974 ) && 
                            (   (board->config->board_spec.id == TYPE_TH_TMBDFX)     
							 || (board->config->board_spec.id == TYPE_TH_TMBDFX_REFCLK)     
							 || (board->config->board_spec.id == TYPE_TH_TMBDFX_TMU_REFCLK)     
							 || (board->config->board_spec.id == TYPE_TH_TMBDFX_TMU) 
							 || (board->config->board_spec.id == TYPE_TH_TMBDFX_DIR) 
							 || (board->config->board_spec.id == TYPE_TH_TMBDFX_DIR_REFCLK) 
							 || (board->config->board_spec.id == TYPE_TH_TMBDFX_DIR_TMP_REFCLK) 
							 || (board->config->board_spec.id == TYPE_TH_TMBDFX_DIR_TMP) ) && (board->slot == 17) )     
                            {              
                            add_slot_sorted( 68, board->slot, 1009,0,0x4141,974,0 );

							WORD pos = 0;
							SLOT_DATA *slot = find_slot( 68, 17, &pos ); 
							slot->dev_type	=  DEV_UNCONFIGURED;
							strcpy( slot->brd_name,	"TH_FACFX" );
							//	strcpy( slot->extm_drvr_name, "ovi" );
                            }
                        }

						if ( using_sim && cx_tester_flag ) /* Check for EX_to_HF adapter board  in the simulator */
						{
							switch( board->data.id )
							{
								case TYPE_TH_MSRF_EX_HF_ADAPTER: 
								case TYPE_TH_RASP_EX_HF_ADAPTER: 
								case TYPE_TH_BAPS_EX_HF_ADAPTER:          
								case TYPE_TH_USR1_EX_HF_ADAPTER:  
								case TYPE_TH_USR2_EX_HF_ADAPTER:
								case TYPE_TH_USR3_EX_HF_ADAPTER:
								case TYPE_TH_USR4_EX_HF_ADAPTER: 
								case TYPE_TH_USR5_EX_HF_ADAPTER:  
								case TYPE_TH_USR6_EX_HF_ADAPTER: 
								case TYPE_TH_USR7_EX_HF_ADAPTER: 
								case TYPE_TH_USR8_EX_HF_ADAPTER: 
									add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, board->data); 
									ex_hf_adapter_flag = TRUE; /* To signal dut bifs of presence */
								break ;
							}
						}
                    }
                }
            }

	if (driver_is_present[TM_EXTM_18]) /* if dpro driver found and installed */
            {
            add_extm_inventory ( TM_EXTM_18, err_queue);
            }       
     
          return;
        } 
    for (extm_id = EXTM_FIRST_TM; extm_id<=EXTM_LAST_TM; extm_id++) 
    {
        /* We don't want to skip the digital driver in the new process model */
        // ( TM_VX_DRIVER == extm_id )	// skip digital driver 
        //{
        //    continue;
        //}
        if  (driver_is_present[extm_id]) 
        if ((extm_id == TM_EXTM_01) || (extm_id > TM_EXTM_05)) /*Skip non ovi steptech drivers */
        {
            if(PPU_A_CRATE && !cx_tester_flag)
            {
                if( (crate = get_crate(ppu_hdwr.crate_num)) )
                {
                   for ( n = crate->board_ct, board = crate->board_data ; n ; n--, board++ )
                   {
                       if (board->tm_config)
                       {
                           if ( board->tm_config->tmid == extm_id )
                           {
                              add_extm_inventory ( extm_id,err_queue);
                           }
                       }
                   } 

                }
            }
            else
                add_extm_inventory ( extm_id,err_queue);
        }  
    }
    /* After all extms are inventoried, go back and check for any crates that may 
     * have configured boards in user_config that were not found installed (SPR 77695) */
    check_extm_uninstalled ( err_queue );

    if(cx_tester_flag) /* Check for EX_to_HF adapter board */
        {
        BOARD_DATA data = NULL_INIT_BOARD_DATA;
        WORD ap[3] ={3, 0, TM_EOAP};
        LWORD ser_num, size;
        LWORD status;
        WORD  eeprom[EE_WORDS] = {0};
        SLOT_DATA *sdata = NULL;
	 
        ap[1] = EXTM_READ_DUT_EEPROM_2 ; /* Opcode to get DUT_2 data */

        proc_tm_apk ( TM_EXTM_05, ap, &status );
        tc_get_data ( TM_EXTM_05, 10, &size, eeprom );

        ser_num = (unsigned int)(eeprom[EE_SERIAL_IND]<<16);     /* 2 */
        ser_num |= (unsigned int)(eeprom[EE_SERIAL_IND + 1]&0x0000ffff); /* 3 */

        data.id      = eeprom[EE_PART_IND];
        data.snum    = ser_num;
        data.pn_pfx  = 974;
        data.variation  = eeprom[EE_VAR_IND];
        data.rev_level  = eeprom[EE_REV_IND];  

        switch (data.id)
            {
            case TYPE_TH_MSRF_EX_HF_ADAPTER: 
                add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, data); 
                ex_hf_adapter_flag = TRUE; /* To signal dut bifs of presence */
                break;                    
            case TYPE_TH_RASP_EX_HF_ADAPTER: 
                add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, data); 
                ex_hf_adapter_flag = TRUE; /* To signal dut bifs of presence */
                break;                    
            case TYPE_TH_BAPS_EX_HF_ADAPTER:          
                add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, data); 
                ex_hf_adapter_flag = TRUE; /* To signal dut bifs of presence */                         
            break;                    
            case TYPE_TH_USR1_EX_HF_ADAPTER:  
                 add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, data); 
                 ex_hf_adapter_flag = TRUE; /* To signal dut bifs of presence */                       
                 break;                    
            case TYPE_TH_USR2_EX_HF_ADAPTER:
                add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, data); 
                ex_hf_adapter_flag = TRUE; /* To signal dut bifs of presence */       
                break;                    
            case TYPE_TH_USR3_EX_HF_ADAPTER:
                add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, data); 
                ex_hf_adapter_flag = TRUE; /* To signal dut bifs of presence */           
                break;                    
            case TYPE_TH_USR4_EX_HF_ADAPTER: 
                add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, data); 
                ex_hf_adapter_flag = TRUE; /* To signal dut bifs of presence */                     
                break;                    
            case TYPE_TH_USR5_EX_HF_ADAPTER:  
                add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, data); 
                ex_hf_adapter_flag = TRUE; /* To signal dut bifs of presence */     
                break;                    
            case TYPE_TH_USR6_EX_HF_ADAPTER: 
                add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, data); 
                ex_hf_adapter_flag = TRUE; /* To signal dut bifs of presence */       
                break;                    
            case TYPE_TH_USR7_EX_HF_ADAPTER: 
                add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, data); 
                ex_hf_adapter_flag = TRUE; /* To signal dut bifs of presence */       
                break;   
            case TYPE_TH_USR8_EX_HF_ADAPTER: 
                add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, data); 
                ex_hf_adapter_flag = TRUE; /* To signal dut bifs of presence */       
                break;  
            default:    
                ex_hf_adapter_flag = FALSE; 
                break ;
            }


        if (debug_extm_inventory){
            if (data.id != 0  && data.id != 0xffff){
                add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SA, data); 
                }
            }
         if (debug_extm_inventory) {   /* add any socket adapter found to inventory */

             ap[1] = EXTM_READ_DUT_EEPROM_1  ; /* Opcode to get DUT_1 data */      

             proc_tm_apk ( TM_EXTM_05, ap, &status );
             tc_get_data ( TM_EXTM_05, 20, &size, eeprom );
    
             ser_num = (unsigned int)(eeprom[EE_SERIAL_IND]<<16);     /* 2 */
             ser_num |= (unsigned int)(eeprom[EE_SERIAL_IND + 1]&0x0000ffff); /* 3 */
    
             data.id      = eeprom[EE_PART_IND];
             data.snum    = ser_num;
             data.pn_pfx  = 865;
             data.variation  = eeprom[EE_VAR_IND];
             data.rev_level  = eeprom[EE_REV_IND];        

             if (data.id != 0 && data.id != 0xffff){
                add_slot_sorted(CX_TESTHEAD_CRATE_NUM, SLOT_SB, data); 
                }


         }



        }    

    }

#define EXTM_MAX_RECV_WORDS   ( EXTM_MAX_BOARD_COUNT * sizeof(EXTM_BOARD_ENTRY) + sizeof(LWORD) )   

/*-h- VOID add_extm_inventory( WORD extm_id, VOID **err_queue ) 
 *
 *       extm_id     - The id of the EXTM to query  
 *
 */
static VOID add_extm_inventory ( WORD extm_id,VOID **err_queue )
    {
    SLOT_DATA *sdata = NULL;
    BOARD_DATA data = NULL_INIT_BOARD_DATA;
    EXTM_BOARD_ENTRY *extm_board_info = 0;        
    LWORD  i = 0;
    LWORD num_boards = 0;

    TRACE trace("add_extm_inventory");
   
    /* Send the action packets and get results */
    extm_board_info = ( EXTM_BOARD_ENTRY *) calloc (EXTM_MAX_BOARD_COUNT, sizeof(EXTM_BOARD_ENTRY)); 
        
    if ( NULL == extm_board_info )
     {
     printf("Memory not allocated error\n");
     }

    if ( extm_call_inventory ( extm_id, extm_board_info, &num_boards) )
        {
        if (debug_extm_inventory) pr (P_BTUP, "    Verifying Inventory from Driver %s against %s file:\n",tmid_to_tmname (extm_id),pwrup_config_file());
        /* Format into an eeprom read, and submit to inventory */
        for ( i = 0; i < num_boards; i++ )
            {
            /* HSS crate should be configured in user_config file so is already in inventory */
            /* but HSS crate stuff should not be in the all_configurator_rules, they should be
             * in each extm's own extm_configurator_rules file
             *
             * Let's process it in case the HSS_BUS crate is not configured but extm is installed anyway
             */
            //if (HSS_BUS_CRATE == extm_board_info[i].crate)  continue;

            data.id      = extm_board_info[i].id;
            data.snum    = extm_board_info[i].snum;
            data.pn_pfx  = extm_board_info[i].pfx;
            data.variation  = extm_board_info[i].var;
            data.rev_level  = extm_board_info[i].rev;
           
            if (get_crate(extm_board_info[i].crate))
                {
		if (68 == extm_board_info[i].crate)
		{			
			add_slot_sorted( extm_board_info[i].crate, extm_board_info[i].slot ,data);		
		}
		else
                if (((  extm_board_info[i].crate >= EXTM_FIRST_CRATE ) && (extm_board_info[i].crate  <= EXTM_LAST_CRATE )) ||
                    (HSS_BUS_CRATE == extm_board_info[i].crate))
                    {
                    //see if the slot is legal
                    sdata = find_slot(extm_board_info[i].crate, extm_board_info[i].slot);
			    
                    if (!sdata)
                        continue; //illegal slot, shouldn't happen
                    
                    //if already found the board(has hardware data)
                    if ( sdata->data.pn_pfx )
                        {
                        //if HSS_BUS crate and already inventoried, just continue
                        if (HSS_BUS_CRATE == extm_board_info[i].crate)
                            continue;
                        else if(extm_board_info[i].crate == CX_TESTHEAD_CRATE_NUM && extm_board_info[i].slot == 0)
                            {
                            if (debug_extm_inventory)
                            {
                                if ( !strcmp(pwrup_config_file(), "unison_config") )
                                {
                                    pr (P_BTUP, "    WARNING: inventory [%s], slot %d: A board entry already exists\n ...Updating board database with new info \n",	
                                        crate_to_inventory(extm_board_info[i].crate), extm_board_info[i].slot );
                                }
                                else
                                    pr (P_BTUP, "    WARNING: crate %d, slot %d: A board entry already exists\n ...Updating board database with new info \n",	
                                        extm_board_info[i].crate, extm_board_info[i].slot );
                            }
                            //the slot exists, update the hardware board data
                            set_board_hw_data(sdata, data);
                            }
                        else
                            {                           
			     if (debug_extm_inventory)
			     	{
                        if (!strcmp(pwrup_config_file(), "unison_config"))
                            pr (P_BTUP, "       ...WARNING: inventory [%s], slot %d: A board entry already exists \n", 
                                crate_to_inventory(extm_board_info[i].crate), extm_board_info[i].slot );
                        else
                            pr (P_BTUP, "       ...WARNING: crate %d, slot %d: A board entry already exists \n", 
                                extm_board_info[i].crate, extm_board_info[i].slot );
                    pr (P_BTUP, "       ...Not adding conflicting board entry from Driver %s\n",tmid_to_tmname (extm_id));
				}
                            }
                        }
                    else
                        {                 
                        check_extm_config (extm_board_info[i].crate, sdata, &data, extm_id, err_queue);             

                        /* If first TH_TMBDFX then add companion NON-EE TH_FACFX */  
                        //if ( ( data.pn_pfx == 974) && ( (data.id == TYPE_TH_TMBDFX) || (data.id == TYPE_TH_TMBDFX_REFCLK) ) && (sdata->slot == 17) )       
                        //    {              
                        //    add_slot_sorted( 68, sdata->slot ,1009,0,0x4141,974,0 );
                        //    }

                        //the slot exists, set the hardware board data
                        set_board_hw_data(sdata, data);
                        }
                    }
                else
                {
                    if (!strcmp(pwrup_config_file(), "unison_config"))
                        pr (P_BTUP, "    WARNING: Driver %s, can't add to inventory [%s], it is not a valid EXTM crate #\n",tmid_to_tmname (extm_id),crate_to_inventory(extm_board_info[i].crate) );
                    else
                        pr (P_BTUP, "    WARNING: Driver %s, can't add to crate %d, it is not a valid EXTM crate #\n",tmid_to_tmname (extm_id),extm_board_info[i].crate );
                }
                }
            else    
                {
                if (!strcmp(pwrup_config_file(), "unison_config"))
                    pr(P_BTUP, "       ...Note: Section [%s] not in %s: Found: %d-%04d-%02d in Slot %d -- add to inventory ...\n",
                       crate_to_inventory(extm_board_info[i].crate),
                       pwrup_config_file(),data.pn_pfx,
                       data.id, data.variation,extm_board_info[i].slot);
                else
                    pr(P_BTUP, "       ...Note: Crate %d not in user_config: Found: %d-%04d-%02d in Slot %d -- add to inventory ...\n",extm_board_info[i].crate,data.pn_pfx,data.id, data.variation,extm_board_info[i].slot);
                //although the crate is not configured in user_config, we found it, we should add it to inventory information - yux
                add_slot_sorted(extm_board_info[i].crate, extm_board_info[i].slot, data);
                }
            }
        }

    free (extm_board_info);
    }

/*-h- BOOL extm_call_inventory ( WORD extm_id, EXTM_BOARD_ENTRY *extm_board_info )
 *
 *   This function will add the all EXTM's boards to inventory by sending and receiving the following action packets:
 *
 * FUNCTION PKT FORMAT:
 *   OP  [ EXTM_GET_INVENTORY ]
 *
 * ANSWER PKT FORMAT
 *   [ LWORD ] size_in_bytes
 *   [ WORD ]  number of boards
 *   for i = 0 to number of boards
 *       [ COUNT ]  crate number
 *       [ COUNT ]  slot number
 *       [ COUNT ]  prefix
 *       [ WORD ]  part number ID
 *       [ BYTE ]  variation
 *       [ WORD ]  revision
 *       [ LWORD ] serial number of board
 *   end_for
 *
 *  This function returns the status of the query
 */
static BOOL extm_call_inventory ( WORD extm_id, EXTM_BOARD_ENTRY *extm_board_info, LWORD *num_boards_ptr  )
    {
    WORD          opcode = EXTM_GET_INVENTORY; 
    WORD          response [ EXTM_MAX_RECV_WORDS ] = {0};
    LWORD         max_size_response =  EXTM_MAX_RECV_WORDS * sizeof (WORD);
    WORD          i;
    WORD          ct;
    WORD          boards=0;

    LWORD         status = STS_OK;
    WORD          apk[ 10 ]; /* This should be more than enough */
    WORD          pkt;
    BOOL          all_ok = TRUE;
    uintptr_t         scratch = 0;

    /* Set up the outgoing action packet */
    pkt = 1;
    apk[pkt++]   = opcode;
    apk[pkt++]   = TM_EOAP;
    apk[0]       = pkt;

    /* Send it */
    all_ok = proc_tm_apk ( extm_id, apk, &status );
    

    if ( ! all_ok || status != STS_OK)           
        return FALSE;

    /* Get the answer out of the reply */
    LWORD size = 0;
    status = tc_get_data ( extm_id, max_size_response, &size, response );
    if (status == STS_OK)
        {
        ct = 0;
        *num_boards_ptr =response[ct++];
        *num_boards_ptr |=response[ct++]<< BITS(WORD); /*Need LWORD to keep data 32 bit (LWORD) aligned */

        if ( *num_boards_ptr > EXTM_MAX_BOARD_COUNT )  
            {
            if (debug_extm_inventory) pr (P_BTUP,"    WARNING: Number of boards returned %d exceeds EXTM limit %d\n",*num_boards_ptr,EXTM_MAX_BOARD_COUNT );
            return FALSE;
            }
        
        if (debug_extm_inventory) pr (P_BTUP,"    NOTE: Number of boards returned from Driver %s is %d\n",tmid_to_tmname (extm_id),*num_boards_ptr);
        for ( i = 0; i < *num_boards_ptr; i++ )
            {
            extm_board_info[i].crate = response[ct++];
            extm_board_info[i].slot = response[ct++];
            extm_board_info[i].pfx = response[ct++];
            extm_board_info[i].id = response[ct++];
            extm_board_info[i].var = response[ct++];
            extm_board_info[i].rev = response[ct++];

	    extm_board_info[i].bank  = response[ct++];
            extm_board_info[i].spare = response[ct++];

            extm_board_info[i].snum  = response[ct++] ;
            extm_board_info[i].snum |= response[ct++]<< BITS(WORD);

            scratch                        = response[ct++];
            scratch                       |= response[ct++] << BITS(WORD);             
            extm_board_info[i].hssptr      = (hss *)scratch;
            extm_board_info[i].hss_offset  = response[ct++];
            extm_board_info[i].hss_offset |= response[ct++]<< BITS(WORD);              
            extm_board_info[i].pad[0]      = response[ct++];
            extm_board_info[i].pad[0]     |= response[ct++]<< BITS(WORD);              
            extm_board_info[i].pad[1]      = response[ct++];
            extm_board_info[i].pad[1]     |= response[ct++]<< BITS(WORD);              
            extm_board_info[i].pad[2]      = response[ct++];
            extm_board_info[i].pad[2]     |= response[ct++]<< BITS(WORD);              
            extm_board_info[i].pad[3]      = response[ct++];
            extm_board_info[i].pad[3]     |= response[ct++]<< BITS(WORD);
            }
        }
    else    return FALSE;
    
    return TRUE;
    }

/*-h- VOID check_extm_config (WORD cn,  SLOT_DATA *cdata, BOARD_DATA *data, WORD extm_id, VOID **err_queue ) 
 *
 *       cn          - the crate number
 *       crate       - The crate we are adding to
 *       *slot_array - The array of slot numbers to check for/add
 *       array_sz    - The number of slots
 *
 *   return TRUE if the slot already exists in the crate.
 */
static VOID check_extm_config ( WORD cn, SLOT_DATA *cdata, BOARD_DATA *data, WORD extm_id, VOID **err_queue )
    {
    TRACE trace("check_extm_config");

	if (debug_extm_inventory)
	{
		if (!strcmp(pwrup_config_file(), "unison_config"))
			pr(P_BTUP, "    Checking inventory [%s]  slot %d\n", crate_to_inventory(cn), cdata->slot);
		else
			pr(P_BTUP, "    Checking crate %d  slot %d\n", cn, cdata->slot);
	}
    if ( cdata )
        {
        if ( cdata->config != NULL )
            {
            if( ! extm_name_in_table (cdata->brd_name) )
                {
                if (debug_extm_inventory) 
                {
                    if (!strcmp(pwrup_config_file(), "unison_config"))
                        pr(P_BTUP, "       ...WARNING: Section [%s] Slot %d: No board name filter for %s in %s:\n",
                           crate_to_inventory(cn), cdata->slot,cdata->brd_name,
                           pwrup_config_file());
                    else
                        pr(P_BTUP, "       ...WARNING: Crate %d Slot %d: No board name filter for %s in user_config:\n",cn, cdata->slot,cdata->brd_name);
                }
                }

            if ( (data->id != cdata->config->board_spec.id) )
                {
                if (!strcmp(pwrup_config_file(), "unison_config"))
                {
                    pr ( P_BTUP,  "       ...ERROR:  Incorrect board configured: (Inventory [%s] Slot %d): Found (%d-%04d-%02d) Expected (%d-%04d-%02d)\n",crate_to_inventory(cn), cdata->slot,data->pn_pfx, data->id, data->variation,cdata->config->board_spec.pn_pfx,cdata->config->board_spec.id,cdata->config->board_spec.variation );
                    pr_queue_add(err_queue, P_BTUP, "Incorrect board configured: (Inventory [%s] Slot %d): Found (%d-%04d-%02d) Expected (%d-%04d-%02d)\n",crate_to_inventory(cn), cdata->slot,data->pn_pfx, data->id, data->variation,cdata->config->board_spec.pn_pfx,cdata->config->board_spec.id,cdata->config->board_spec.variation );
                }
                else
                {
                    pr ( P_BTUP,  "       ...ERROR:  Incorrect board configured: (CRATE %d Slot %d): Found (%d-%04d-%02d) Expected (%d-%04d-%02d)\n",cn, cdata->slot,data->pn_pfx, data->id, data->variation,cdata->config->board_spec.pn_pfx,cdata->config->board_spec.id,cdata->config->board_spec.variation );
                    pr_queue_add(err_queue, P_BTUP, "Incorrect board configured: (CRATE %d Slot %d): Found (%d-%04d-%02d) Expected (%d-%04d-%02d)\n",cn, cdata->slot,data->pn_pfx, data->id, data->variation,cdata->config->board_spec.pn_pfx,cdata->config->board_spec.id,cdata->config->board_spec.variation );
                }
                }

            else if ( (data->id != cdata->config->board_spec.id) ||
                 (data->variation != cdata->config->board_spec.variation) ||
                 //(data->rev_level != cdata->config->board_spec.rev_level) ||
                 (data->pn_pfx != cdata->config->board_spec.pn_pfx )        )

                {
                if (!strcmp(pwrup_config_file(), "unison_config"))
                    pr(P_BTUP, "       ...WARNING: Inventory [%s] Slot %d: Board ID Mismatch:",crate_to_inventory(cn), cdata->slot);
                else
                    pr(P_BTUP, "       ...WARNING: Crate %d Slot %d: Board ID Mismatch:",cn, cdata->slot);
                pr(P_BTUP, " Expected: %d-%04d-%02d",cdata->config->board_spec.pn_pfx,cdata->config->board_spec.id,cdata->config->board_spec.variation);
                pr(P_BTUP, " Found: %d-%04d-%02d\n",data->pn_pfx, data->id, data->variation);
                } 
            else
                {  
                if (( cdata->config->board_spec.snum != WILDCARD ) && ( (cdata->config->board_spec.snum & SNUM_MASK) != (data->snum & SNUM_MASK) ))
                    {
                    if (!strcmp(pwrup_config_file(), "unison_config"))
                        pr ( P_BTUP, "       ...WARNING: Inventory [%s] Slot %d: Expected serial number %d found %d.\n",
                            crate_to_inventory(cn),cdata->slot,cdata->config->board_spec.snum & SNUM_MASK,data->snum & SNUM_MASK ) ;
                    else
                        pr ( P_BTUP, "       ...WARNING: Crate %d Slot %d: Expected serial number %d found %d.\n",
                            cn,cdata->slot,cdata->config->board_spec.snum & SNUM_MASK,data->snum & SNUM_MASK ) ;
                    }

                    if (debug_extm_inventory)
                    {
                        if (!strcmp(pwrup_config_file(), "unison_config"))
                            pr(P_BTUP, "       ...Inventory [%s] Slot %d: Board ID OK for \n",crate_to_inventory(cn), cdata->slot);
                        else
                            pr(P_BTUP, "       ...Crate %d Slot %d: Board ID OK for \n",cn, cdata->slot);
                    }
                if (debug_extm_inventory) pr(P_BTUP, "       ...Info from Driver %s: ( pn_pfx: %d, id: %d, var: %d)\n",tmid_to_tmname (extm_id),data->pn_pfx,data->id, data->variation);
                if (debug_extm_inventory) 
                    pr(P_BTUP, "       ...Matches %s entry: ( pn_pfx: %d, id: %d, var: %d)\n",
                       pwrup_config_file(),
                       cdata->config->board_spec.pn_pfx,cdata->config->board_spec.id,cdata->config->board_spec.variation);
                }
            }
        else 
            {
            if (!strcmp(pwrup_config_file(), "unison_config"))
                pr(P_BTUP, "       ...WARNING: Section [%s] Slot %d: No %s entry exists, Found: ",
                   crate_to_inventory(cn),cdata->slot,pwrup_config_file());
            else
                pr(P_BTUP, "       ...WARNING: Crate %d Slot %d: No user_config entry exists, Found: ",cn,cdata->slot);
            pr(P_BTUP, "%d-%04d-%02d\n",data->pn_pfx,data->id, data->variation);
            }
        }
    else
        {
        if (!strcmp(pwrup_config_file(), "unison_config"))
            pr(P_BTUP, "       ...WARNING: Section [%s] not in %s: Slot %d Found: ",
               crate_to_inventory(cn),pwrup_config_file(),cdata->slot);
        else
            pr(P_BTUP, "       ...WARNING: Crate %d not in user_config: Slot %d Found: ",cn,cdata->slot);
        pr(P_BTUP, "%d-%04d-%02d\n",data->pn_pfx,data->id, data->variation);
        }
    }
 
/*-h- VOID extm_send_user_config (  VOID **err_queue )
 * err_queue    - the standard error queue
 *
 * This routine performs sends user_config info to appropriate extm driver 
 */
VOID extm_send_user_config( VOID **/*err_queue*/ )
    {
    COUNT num,n;
    LWORD num_boards[NUM_EXTM_DRIVERS];
    WORD extm_crate,extm_id;
    CRATE_DATA *crate = 0;
    SLOT_DATA *board = 0;
    EXTM_BOARD_ENTRY extm_user_board[NUM_EXTM_DRIVERS][EXTM_MAX_BOARD_COUNT];

    WORD          opcode = EXTM_SEND_USER_CONFIG; 
    WORD          i;
    WORD          boards=0;

    WORD          apk[ 2000 ]; /* This should be more than enough */ /* orginally 200, NOT ENOUGH, for spr 85476 */
    WORD          pkt = 0;
    BOOL          all_ok = TRUE;
    LWORD         status = STS_OK;
    BOOL          loop = TRUE;

    // zero out whole extm_user_board struct - otherwise crap is left in it that is passed to extm's
    memset(extm_user_board, 0, sizeof(extm_user_board));
        
    for (extm_id = EXTM_FIRST_TM; extm_id<=EXTM_LAST_TM; extm_id++) /* Get user_config info for each driver */
    { 
      num_boards[extm_id-EXTM_FIRST_TM]=0; /* reset board count */
      
      if ( driver_is_present[extm_id] )
        {
          if(PPU_A_CRATE)
            {
              extm_crate = ppu_hdwr.crate_num;
              loop = FALSE;
            }
          else 
            extm_crate = CRATE_TC;
          do
            {                    
              //We do it this way so we can include other crates in the future - added HSS crate
              if ((crate = get_crate(extm_crate)) && ((HSS_BUS_CRATE == extm_crate) ||
                                                      ((EXTM_FIRST_CRATE <= extm_crate) && (EXTM_LAST_CRATE >= extm_crate))))
                { 
                  if((extm_crate==CX_TESTHEAD_CRATE_NUM) && (extm_id==TM_EXTM_01))
                    {
                      //Need to "stick in" test head part number so CX knows what to simulate RJN
                      
                      if(CX_TH_TYPE==2) //CXE
                        {
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = TYPE_EX_TESTHEAD;
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var =1;
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev =0x4141;
                        }
                      else if(CX_TH_TYPE==0) // CX
                        {
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = TYPE_CX_TESTHEAD;
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var =0;
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev =0x4141;
                        }
                      else if(CX_TH_TYPE==1) // AMX
                        {
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = TYPE_AMX_TESTHEAD;
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var =0;
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev =0x4141;
                        }
                      else if(CX_TH_TYPE==3) // DMX
                        {
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = TYPE_DMX_TESTHEAD;
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var =0;
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev =0x4141;
                        }
                      else if(CX_TH_TYPE==4 || CX_TH_TYPE==6) // MX or LX
                        {
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = TYPE_MX_TESTHEAD;
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var =0;
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev =0x4141;
                        }
                      else if(CX_TH_TYPE==5) // MX20C
                        {
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = TYPE_MX20C_TESTHEAD;
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var =20;
                          extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev =0x4141;
                        }


                      extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].crate =extm_crate;
                      extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].pfx =956;
                      extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].slot =0;
                      extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].snum =0xffffffff;
                      extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].bank =0;
                      extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].hssptr=NULL;
                      extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].hss_offset=0;
                      
                      //board_ct is always set to EXTM_MAX_BOARD_COUNT(128) and hopefully there are 
                      //never that many boards (CXE=21*4). So I need to decrement the board_ct for this cage
                      //so following for loop does not go beyond end of extm_user_board RJN
                      
#if 0
                      crate->board_ct--;
#endif
                      num_boards[extm_id-EXTM_FIRST_TM]++;
                    }
                  

				     if((extm_crate==CX_TESTHEAD_CRATE_NUM) && (extm_id==TM_EXTM_01))
                        {
                        //Need to "stick in" test head part number so CX knows what to simulate RJN
                         
                        if(CX_TH_TYPE==2) //CXE
                            {
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = TYPE_EX_TESTHEAD;
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var =1;
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev =0x4141;
                            }
						else if(CX_TH_TYPE==0) // CX
                            {
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = TYPE_CX_TESTHEAD;
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var =0;
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev =0x4141;
                            }
						else if(CX_TH_TYPE==1) // AMX
                            {
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = TYPE_AMX_TESTHEAD;
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var =0;
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev =0x4141;
                            }
						else if(CX_TH_TYPE==3) // DMX
                            {
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = TYPE_DMX_TESTHEAD;
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var =0;
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev =0x4141;
                            }
                        else if(CX_TH_TYPE==4 || CX_TH_TYPE==6) // MX or LX
                            {
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = TYPE_MX_TESTHEAD;
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var =0;
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev =0x4141;
                            }

                        else if(CX_TH_TYPE==5) // MX20C
                            {
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = TYPE_MX20C_TESTHEAD;
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var =20;
                            extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev =0x4141;
                            }


                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].crate =extm_crate;
                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].pfx =956;
                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].slot =0;
                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].snum =0xffffffff;
                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].bank =0;
                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].hssptr=NULL;
                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].hss_offset=0;
                        
                        //board_ct is always set to EXTM_MAX_BOARD_COUNT(128) and hopefully there are 
                        //never that many boards (CXE=21*4). So I need to decrement the board_ct for this cage
                        //so following for loop does not go beyond end of extm_user_board RJN
#if 0                        
                        crate->board_ct--;
#endif
                        num_boards[extm_id-EXTM_FIRST_TM]++;
                        }
       
						
						/* dlr Don't think we need to send BP data for now */
                        //board = crate->bp_data; //backplane
   
                        /*Add bp data to extm_send */ 
                        //extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].crate = extm_crate;
                        //extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].slot = 0;
                        //extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = board->data->id;
                        //extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].pfx =board->data->pn_pfx ;
                        //extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var = board->data->variation;
                        //extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev = board->data->rev_level;
                        //num_boards[extm_id-EXTM_FIRST_TM]++;
                 
                    /* check all slots */
                    for ( n = crate->board_ct, board = crate->board_data; n ; n--, board++ )
                        {
                            if (board->config)
                            {
                            if ( *(board->extm_drvr_name) ) //has extm driver name
                                {
                                if (! strcmp (board->extm_drvr_name, EXTM_LIBS[extm_id-EXTM_FIRST_TM] )) //match
                                    {
                                    extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].id = board->config->board_spec.id;
                                    if (board->config->board_spec.snum != WILDCARD )
                                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].snum = ( board->config->board_spec.snum) & (SNUM_MASK);
                                    else
                                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].snum = ( board->config->board_spec.snum) ;
                                    extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].crate = extm_crate;
                                    extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].slot = board->slot;
                                    extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].pfx =board->config->board_spec.pn_pfx ;
                                    extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].var = board->config->board_spec.variation;
                                    extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].rev = board->config->board_spec.rev_level;
                                    if ( (HSS_BUS_CRATE == extm_crate) && (board->data.hss_ptr) )
                                      {
                                        /* Get this from real data, unlike most extms */
                                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].hssptr = (hss *)board->data.hss_ptr;
                                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].snum   =        board->data.snum;
                                      }                               
                                    else // Zero these out - the extm's were sometimes being passed in crud hssptrs
                                      {
                                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].hssptr =
                                          (hss *)NULL;
                                        extm_user_board[extm_id-EXTM_FIRST_TM][num_boards[extm_id-EXTM_FIRST_TM]].hss_offset =
                                          0;
                                      }
                                    num_boards[extm_id-EXTM_FIRST_TM]++;
        
                                    //if (debug_extm_inventory) pr (P_LTX_ALL, "...Number boards is %d to send to driver %d, board name is %s\n",num_boards[extm_id-EXTM_FIRST_TM],extm_id,board->bd_name);
                                    }
                                }
                            }
                         //if (debug_extm_inventory) pr (P_LTX_ALL, "extm_id = %d, crate = %d, slot = %d\n",extm_id,extm_crate,board->slot);
                        }
                    }
            }while(loop && (++extm_crate <= LAST_FUSION_CRATE));
        }
    }
    
     
    for (extm_id = EXTM_FIRST_TM; extm_id<=EXTM_LAST_TM; extm_id++)  /*send user_config to installed extm drivers*/
        {
         if ( driver_is_present[extm_id] )
            {
            if (debug_extm_inventory) 
                pr (P_LTX_ALL, "    TMID %d Driver %s is present, lets send it some %s info\n",
                    extm_id,tmid_to_tmname (extm_id),pwrup_config_file());
	        /* Set up the outgoing action packet */
            pkt = 1;
            apk[pkt++]   = opcode;
	    if (num_boards[extm_id-EXTM_FIRST_TM]>0)
            {
            
                /* encode the LWORD as a two WORDS */
                for (  i = 0; i < ( sizeof(LWORD)/sizeof(WORD) ); i++ )
                    {
                    apk[pkt++]   =  ( (WORD *)(&num_boards[extm_id-EXTM_FIRST_TM]) )[i];
                    }
                      
                for (num = (num_boards[extm_id-EXTM_FIRST_TM]-1) ;num>=0;num--) 
                    {
                    apk[pkt++]   = extm_user_board[extm_id-EXTM_FIRST_TM][num].crate;
                    apk[pkt++]   = extm_user_board[extm_id-EXTM_FIRST_TM][num].slot;
                    apk[pkt++]   = extm_user_board[extm_id-EXTM_FIRST_TM][num].pfx;
                    apk[pkt++]   = extm_user_board[extm_id-EXTM_FIRST_TM][num].id;
                    apk[pkt++]   = extm_user_board[extm_id-EXTM_FIRST_TM][num].var;
                    apk[pkt++]   = extm_user_board[extm_id-EXTM_FIRST_TM][num].rev;

                        apk[pkt++]   = extm_user_board[extm_id-EXTM_FIRST_TM][num].bank;
                        apk[pkt++]   = extm_user_board[extm_id-EXTM_FIRST_TM][num].spare;


                    for (  i = 0; i < ( sizeof(LWORD)/sizeof(WORD) ); i++ )
                        {
                        apk[pkt++]   = ( (WORD *)(&extm_user_board[extm_id-EXTM_FIRST_TM][num].snum) )[i];
                        }

                        for (  i = 0; i < ( sizeof(LWORD)/sizeof(WORD) ); i++ )
                            { apk[pkt++]   = ( (WORD *)(&extm_user_board[extm_id-EXTM_FIRST_TM][num].hssptr) )[i]; }

                        for (  i = 0; i < ( sizeof(LWORD)/sizeof(WORD) ); i++ )
                            { apk[pkt++]   = ( (WORD *)(&extm_user_board[extm_id-EXTM_FIRST_TM][num].hss_offset) )[i]; }

                        for (  i = 0; i < ( sizeof(LWORD)/sizeof(WORD) ); i++ )
                            { apk[pkt++]   = ( (WORD *)(&extm_user_board[extm_id-EXTM_FIRST_TM][num].pad[0]) )[i]; }

                        for (  i = 0; i < ( sizeof(LWORD)/sizeof(WORD) ); i++ )
                            { apk[pkt++]   = ( (WORD *)(&extm_user_board[extm_id-EXTM_FIRST_TM][num].pad[1]) )[i]; }

                        for (  i = 0; i < ( sizeof(LWORD)/sizeof(WORD) ); i++ )
                            { apk[pkt++]   = ( (WORD *)(&extm_user_board[extm_id-EXTM_FIRST_TM][num].pad[2]) )[i]; }

                        for (  i = 0; i < ( sizeof(LWORD)/sizeof(WORD) ); i++ )
                            { apk[pkt++]   = ( (WORD *)(&extm_user_board[extm_id-EXTM_FIRST_TM][num].pad[3]) )[i]; }

                    }
                    /* end for */
	    }
	    else
                {
		apk[pkt++] = 0;
		apk[pkt++] =0;
		//apk_size = (pkt + 1) * sizeof(WORD);
                }
	    apk[pkt++]   = TM_EOAP;

	    apk[0] = pkt; //size
    
    	if (debug_extm_inventory) pr (P_LTX_ALL, "    ...Number of boards sent = %d:\n",num_boards[extm_id-EXTM_FIRST_TM]);

	    all_ok = proc_tm_apk ( extm_id, apk, &status );
	    
	    if ( ! all_ok || status != STS_OK)        
	      pr (P_LTX_ALL, "    Calling extm_send_user_config to driver %d(%s): FAILED...\n",extm_id,tmid_to_tmname (extm_id));
            }

        }

    }

/*-h- VOID check_extm_uninstalled ( VOID **err_queue ) 
 *
 *  Checks for boards that are in user_config, but not actually installed in tester
 *
 */
static VOID check_extm_uninstalled ( VOID **err_queue )
    {
    COUNT n;
    WORD extm_crate;
    SLOT_DATA *board;
    COUNT any_crate = 0;
    COUNT no_boards = 0;
    CRATE_DATA *crate = 0;
    SLOT_DATA *sdata = NULL;

	//	pr (P_BTUP, "    =====>>>> Calling check_extm_uninstalled()\n" );

    std::vector< NEW_BOARD_ENTRY > refNewBoards;
    GetUTLBoardInventory( refNewBoards );

     for (extm_crate = EXTM_FIRST_CRATE; extm_crate<= EXTM_LAST_CRATE; extm_crate++ )
      {
        crate = get_crate(extm_crate);

        if (crate)
          {
          if (any_crate == 0)
              { 
              pr (P_BTUP, "    Verifying that configured extm boards are installed\n");
              any_crate = 1;
              }
          /* check all slots */
          for ( n = crate->board_ct, board = crate->board_data; n ; n--, board++ )
              {
              if (board->config && board->config->board_spec.id)
                  {      
                  sdata = find_slot(extm_crate, board->slot);    
                  if (!sdata)
                        continue; //illegal slot, shouldn't happen

				  char slot_info[64]={0};
				  if (strcmp(pwrup_config_file(), "unison_config")==0)
					  sprintf(slot_info, "section [%s] slot S%d", crate_to_inventory(extm_crate), board->slot);
				  else
					  sprintf(slot_info, "CRATE %d Slot %d", extm_crate, board->slot);

				  // suppress config error when running diag/SMC+/Instancing on any tester
				  if (!sdata->data.id && !getenv("START_FROM_START_DIAG") && !(Core::TesterBus::InstanceTable::Reference().isActive()))
					{
						if ( board->config->optional ) {
							pr ( P_BTUP,  "       ...WARNING: Optional board not found:  %s: %s \n", slot_info, board->brd_name);
						} else {
							pr ( P_BTUP,  "       ...ERROR:   Required board not found:  %s: %s \n", slot_info, board->brd_name);
							pr_queue_add(err_queue, P_BTUP,"Required board not found! (%s: %s)\n", slot_info, board->brd_name);
						}
						no_boards = 1;
                     }
				  else if(!(((crate->num==CX_CRATE_NUM || crate->num==GENERIC_CRATE_NUM ) && sdata->slot==0) || 
							(crate->num==GENERIC_TESTHEAD_CRATE_NUM && sdata->slot==GENERIC_TESTHEAD_BP_SLOT_NUM)) )
				  {
#if 0
#define DEBUG_PRINT pr
#else
#define DEBUG_PRINT(...) //
#endif
					  string slotError;
					  DEBUG_PRINT ( P_BTUP,"\nslot:%d\n",sdata->slot);

                      char* brdName = NULL;
					  for ( vector< NEW_BOARD_ENTRY >::iterator NBIter = refNewBoards.begin(); 
							NBIter != refNewBoards.end(); NBIter++ )
					  {
						  if (NBIter->crate == extm_crate && NBIter->slot == board->slot)
						  {
							  brdName = (char*)NBIter->brd_name;
							  break;
						  }
					  }

                      if (brdName && 
                          strcmp(board->brd_name, "LX_BACKPLANE") != 0 && 
                          strcmp(board->brd_name, brdName) != 0)
                      {
						  no_boards = 1;
                          char err_msg[70]={0}; //..........SPR165237
                          sprintf( err_msg,"%-32s  %-32s\n", board->brd_name, brdName);
						  if ( board->config->optional )
                          {
                              pr ( P_BTUP,  "...ERROR: Board name does not match for slot %d: %s\n\n"
                                            "           in config                          in tester \n"
                                            "================================  ================================\n%s\n", sdata->slot, slot_info, err_msg);
                          }
                          else
                          {
                              pr ( P_BTUP,  "...ERROR: Board name does not match for slot %d: %s\n\n"
                                            "           in config                          in tester \n"
                                            "================================  ================================\n%s\n", sdata->slot, slot_info, err_msg);
                              pr_queue_add(err_queue, P_BTUP, "Board name does not match for slot %d: %s\n\n"
                                            "           in config                          in tester \n"
                                            "================================  ================================\n%s\n", sdata->slot, slot_info, err_msg);
                          }
                      }

					  for(int i=0; i < 5; i++) {
						  char attrmsg[64]={0};

						  switch (i) {
						  case 0:
							  DEBUG_PRINT ( P_BTUP,"prefix:       %10d  %10d\n", board->config->board_spec.pn_pfx, sdata->data.pn_pfx);
							  if (board->config->board_spec.pn_pfx != sdata->data.pn_pfx)
								  sprintf( attrmsg,"prefix:       %10d  %10d\n", board->config->board_spec.pn_pfx, sdata->data.pn_pfx);
							  break;
						  case 1:
							  DEBUG_PRINT ( P_BTUP,"id:                 %04d        %04d\n", board->config->board_spec.id, sdata->data.id);
							  if (board->config->board_spec.id != sdata->data.id)
								  sprintf( attrmsg,"id:                 %04d        %04d\n", board->config->board_spec.id, sdata->data.id);
							  break;
						  case 2:
							  DEBUG_PRINT ( P_BTUP,"variation:            %02d          %02d\n", board->config->board_spec.variation, sdata->data.variation);
							  if (board->config->board_spec.variation!=0xFF && board->config->board_spec.variation!=sdata->data.variation)
								  sprintf(attrmsg, "variation:            %02d          %02d\n", board->config->board_spec.variation, sdata->data.variation);
							  break;
						  case 3:
							  {
								  WORD cfgRev = board->config->board_spec.rev_level;
								  WORD hwRev = sdata->data.rev_level;

								  char revisionCfg[REV_STRING_LEN+2]={0};
								  char revisionHw[REV_STRING_LEN+2]={0};
								  revisionCfg[0]='"';
								  revisionHw[0]='"';
								  strncpy ( revisionCfg+1, (char *)&cfgRev, REV_STRING_LEN-1 );
								  strncpy ( revisionHw+1, (char *)&hwRev, REV_STRING_LEN-1 );
								  revisionCfg[strlen(revisionCfg)]='"';
								  revisionHw[strlen(revisionHw)]='"';
								  DEBUG_PRINT ( P_BTUP,"revision:     %10s  %10s\n", revisionCfg, revisionHw);
								  if ( revisionCfg[1]!='?' && cfgRev!=hwRev)
								  {
									  sprintf(attrmsg,"revision:     %10s  %10s\n", revisionCfg, revisionHw);
							  }
							  }
							  break;
						  case 4:
							  DEBUG_PRINT ( P_BTUP,"serial_N:     %10d  %10d\n", board->config->board_spec.snum, sdata->data.snum);
							  if (board->config->board_spec.snum!=LWORD(~0)  &&  board->config->board_spec.snum != sdata->data.snum)
								  sprintf(attrmsg,"serial_N:     %10d  %10d\n", board->config->board_spec.snum, sdata->data.snum);
							  break;
						  }

						  if(attrmsg[0])
							  slotError += attrmsg;
					  }

					  // suppress config error when running diag/SMC+/Instancing on any tester
					  if(!slotError.empty() && !getenv("START_FROM_START_DIAG") && !(Core::TesterBus::InstanceTable::Reference().isActive()))
					  {
						  no_boards = 1;
						  if ( board->config->optional ) {
							  pr ( P_BTUP,  "...WARNING: Optional board attribute does not match:  %s: %s \n"
											" attribute     in config   in tester \n"
											"============  ==========  ==========\n%s\n", slot_info, board->brd_name, slotError.c_str());
						  } else {
							  pr ( P_BTUP,  "...ERROR: Required board attribute does not match:%s %s\n\n"
											" attribute     in config   in tester \n"
											"============  ==========  ==========\n%s\n", slot_info, board->brd_name, slotError.c_str());
							  pr_queue_add(err_queue, P_BTUP, "Required board attribute does not match: %s %s\n\n"
											" attribute     in config   in tester \n"
											"============  ==========  ==========\n%s\n", slot_info, board->brd_name, slotError.c_str());
						  }
					  }
				  }
                  }
              }
          }
      }

	 for ( vector< NEW_BOARD_ENTRY >::iterator NBIter = refNewBoards.begin(); 
		   NBIter != refNewBoards.end(); NBIter++ )
	 {
		 if ( NBIter->slot > EXTM_MAX_BOARD_COUNT )
			 continue; // invalid slot;

		 SLOT_DATA *slot = find_slot( NBIter->crate, NBIter->slot);

		 if(slot && strlen((const char *)(NBIter->brd_name)) > 0)
			 strncpy( slot->brd_name,	(const char *)(NBIter->brd_name), MAX_BRD_NAME_LEN -1 );
      }
    
    if (no_boards == 0) 
        pr ( P_BTUP,  "       ...All configured extm boards were found:\n");

    }

static const char* crate_to_inventory(int iCrateNum)
{
	switch (iCrateNum) 
	{
	case CX_CRATE_NUM:
	case GENERIC_CRATE_NUM:
		return RACK_INVENTORY;
	case CX_TESTHEAD_CRATE_NUM:
	case GENERIC_TESTHEAD_CRATE_NUM:
		return TEST_HEAD_INVENTORY;
	case HSS_BUS_CRATE:
		return HSS_INVENTORY;
	}
	return "";
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

