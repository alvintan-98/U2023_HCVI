/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */
/* inv_fusion_classes.hxx  -  classes used in the
 *                            RPC communication with enVision processes
 *
 *           Copyright 1998, LTX Corporation
 *
 * IMPORTANT NOTICE: this file as well as inv_fusion_classes.cxx
 *                   requires IU_BD_INFO_SERVER_SIDE to be defined
 *                   when compiled only on the server side (TCIF)
 *                   Client processes e.g. ev_exec should compile
 *                   inv_fusion_classes.cxx without IU_BD_INFO_SERVER_SIDE
 *                   being defined.
 *                  
 *                   
 *
 *  Revision History:
 *
 *  00-12-14  vs        Added 'filter' name to class IUBdInfo and EEPROM data to class IUBdInfoBoardEntry
 *  98-05-12  ll        Created
 */

#ifndef INV_FUSION_CLASSES_HXX
#define INV_FUSION_CLASSES_HXX

#include <stdio.h>
#include <stdlib.h>
#include "include/tc_bif_structs.h"
#include "include/sts.hxx"
#include "include/tester_board_database.hxx"

#define MAX_IU_NAME 32
#define MAX_FILTER_NAME 32

/* ===============   class IUBdInfoBoardEntry ===============
 *
 *  This class represents a single board which contributes to given IU
 *  on given head and has been filtered out using filter word.
 *
 * ==========================================================
 */
class IUBdInfoBoardEntry
    {
protected:
    TC_STACK_SET        bd_chans;                   /* channel set the board contributes to */
    TEXT                bd_name[MAX_BD_NAME_LEN+1]; /* board name */
    BDHANDLE            bd_handle;                  /* board handle */
    COUNT               crate;                      /* crate number */
    COUNT               slot;                       /* slot number */
    WORD                mc_mask;                    /* multicast mask */
    LWORD               base_addr;                  /* base address */
    WORD                eeprom_id;                  /* board part number */
    BYTE                eeprom_var;                 /* board variation */
    WORD                eeprom_rev;                 /* board revision (2 ASCII chars) */
    LWORD               eeprom_snum;                /* board serial number */
    
public:
            IUBdInfoBoardEntry()
                            {
                            *bd_name = '\0';
                            bd_chans.set_size = bd_handle = crate = slot = mc_mask = 0;
                            bd_chans.set_data = NULL;
                            base_addr = 0;
			    eeprom_id = 0;
			    eeprom_var = 0;
			    eeprom_rev = 0;
			    eeprom_snum = 0;
                            }
    
        
    
             ~IUBdInfoBoardEntry()
                            {
                            if( bd_chans.set_data )
								{
                                free( bd_chans.set_data);
                                bd_chans.set_data = NULL;
								}
                            }

    TC_STACK_SET        *get_set()      { return &bd_chans; };
    TEXT                *get_name()     { return bd_name; };
    WORD                get_handle()    { return bd_handle; };
    COUNT               get_crate()     { return crate; };
    COUNT               get_slot()      { return slot; };
    WORD                get_mc_mask()   { return mc_mask; };
    LWORD               get_base_addr() { return base_addr; };
    WORD                get_eeprom_id() { return eeprom_id; };
    BYTE                get_eeprom_var() { return eeprom_var; };
    WORD                get_eeprom_rev() { return eeprom_rev; };
    LWORD               get_eeprom_snum() { return eeprom_snum; };
    BOOL                set_board_data( TEXT* iu_name, BDHANDLE hdl, STS &sts );
    };


/* ================== class IUBdInfoHeadEntry =================
 *
 * This class represents the IU on the specified head.
 * bds is the  array of boards that contributes to the IU on that head
 * the size of the array is determined by bd_cnt
 *
 * ============================================================
 */
class IUBdInfoHeadEntry
    {
protected:
    TC_STACK_SET        hd_chans;       /* IU channel set on this head */
    WORD                bd_cnt;         /* number of board entries */
    IUBdInfoBoardEntry  *bds;           /* an array of board entries */
    
public:
            IUBdInfoHeadEntry()
                             {
                             hd_chans.set_size = 0;
                             hd_chans.set_data = NULL;
                             bd_cnt = 0;
                             bds = NULL;
                             }

             ~IUBdInfoHeadEntry()
                            {
                            if( bds )
							{
                                delete [] bds;
								bds = NULL;
							}
                            if( hd_chans.set_data )
								{
                                free ( hd_chans.set_data );
                                hd_chans.set_data  = NULL;
								}
                            }

    TC_STACK_SET        *get_set()          { return &hd_chans; }
    WORD                get_bd_cnt()        { return bd_cnt; }
    IUBdInfoBoardEntry  *get_bds()          { return bds; }
    BOOL                set_head_data ( TEXT *iu_name, TEXT *filter, STS &sts, TC_STACK_SET *set = NULL );    
    };


/* ==================== class IUBdInfo =========================
 *
 * this class represents information regarding the specified
 * IU along with the board information selected by filter word.
 * The default filter word is 'control' which selects control
 * boards in most IUs (in some IUs control board have different filters !!!!)
 * The Iu information is organised on per head basis.
 * the head is the array of head entries( head[0] => head 1, head[1] => head 2).
 *
 * ==============================================================
 */
class IUBdInfo
    {
protected:
    TEXT                iu_name[MAX_IU_NAME+1];
    TEXT                filter[MAX_FILTER_NAME+1];
    IUBdInfoHeadEntry   *head;
    
    
public:
            IUBdInfo()
                            {
                            *iu_name = '\0';
                            *filter = '\0';
                            head=NULL;
                            };
    

             ~IUBdInfo()
                            {
                            if( head )
								{
								delete head;
								head = NULL;
								}
                            }

    IUBdInfoHeadEntry   *get_head_entry ( )
                             {
                             return head;
                             }
    BOOL                set_head_entry ( IUBdInfoHeadEntry *ent )
                             {
                             head = ent;
                             return TRUE;
                             }
    TEXT                *get_iu_name()                  { return iu_name; };
    TEXT                *get_filter()                   { return filter; };
    IUBdInfoBoardEntry  *get_boards ( WORD &bd_cnt )
                              {
                              if( head)
                                  {
                                  bd_cnt = head->get_bd_cnt();
                                  return head->get_bds();
                                  }
                              else
                                  {
                                  bd_cnt = 0;
                                  return NULL;
                                  }
                              }
    BOOL                set_iu_data ( TEXT *iu_name, TEXT *filter, STS &sts );
    };

#endif /* INV_FUSION_CLASSES_HXX */
