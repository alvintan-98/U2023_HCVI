#if !defined(SYNCHRO_CONFIG_H)
#define SYNCHRO_CONFIG_H

/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: synchro_config.h

    Created:  Jeff Danda,  Date: 05-01-98

    Purpose: Tester configuration structures for Synchro devices

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-7-90  .MED. 	Removed TC dynamic config structure and moved it to
      01-18-01  .vas. 	Revised to add 'filter' parameter to find_IU_in_synchro_IU_Array()
                        Deleted obsolete #defines and structure definitions (SPR LTXun15189)


   ***************************************************************************** */
#include "FX1/FX1_register_names.h"
#include "rtus_bit_codes.h"

#if !defined(TR_TYPEDEFS)
#include <tr_typedefs.h>
#endif

#include <tester_config.h>

#if !defined (TPA)
//#include <include/inv_rpc_fusion.h>
#include <include/inv_fusion_classes.hxx>
#include "include/head_util.h"
#include "include/tm_arch.h"
#include "include/ltx_std.h"
#include "include/dsp_msg.h"
#include "include/pwrup_slots.h"
#include "include/pwrup_structs.h"
#include "evxa/EVXA.hxx"
#include "include/dlog_filter.h"
#include "include/ltx_std.hxx"
#include "include/ipc_msg.hxx"
#include "include/strm.hxx"
#include "include/tc_resources.ph"
#include "include/tm_setup.ph"
#endif // !defined (TPA

#if !defined (TPA)

#include "inventory/inv_chan_set.h"
#include "include/ltx_std.h"

/* ***************************************************************************** */
/* * GLOBAL configuration definitions                                          * */
/* ***************************************************************************** */

#define MAX_DELTA_BOARDS_TO_EXPORT  MAX_BOARDS_PER_SYS

/* Was only interested in the Synchro DPS IUs */
/*  interested in the xTMU IU and others may surely follow */
#define  MAX_SYN_IU_TO_IMPORT         200    /* was MAX_DPS_CONTROLLERS */

struct evC_synchro_IU_data_array {
       int32                numberOfIUs;
       IUBdInfo             IU_data[ MAX_SYN_IU_TO_IMPORT ];
};

/* The data structure containing the delta board config data for exporting */
struct  delta_board_packet {
      evC_board_types_t       boardType;
      reg_names               boardID;
      evC_board_cat_t         category;
      evC_board_status_t      status;
      evC_board_part_numbers  partNumbers;
      int32                   crate;
      int32                   revision;
      int32                   variation;
      int32                   head;
      int32                   serialNumber;
      int32                   instance;
      int32                   format;
};



/*
  evC_delta_config_data

  When the TCIF requests the Delta configuration the evC_delta_config_data
  structure will be filled with the current Delta hardware configuration.  This
  data structure will then be sent to the TCIF.
*/
#if NEVER
struct  evC_delta_config_data {
      int32  numberOfBoards;
      DELTA_BD_INFO  boardInfo[ MAX_DELTA_BOARDS_TO_EXPORT ];
};
#endif

/* The IU name and filter that enVision will request from Synchro */
struct evC_syn_IU_import_query_data {
      char  name[ MAX_IU_NAME+1 ];
      char  filter[ MAX_FILTER_NAME+1 ];
};

struct evC_global {
    //static evC_delta_config_data  deltaExportData;

      /* Imported Synchro IU data is stored in this array */
      static evC_synchro_IU_data_array synchro_IU_Array;

      /* IU data used for IU communication is stored in this array */
      static evC_synchro_IU_data_array IU_Controller_Array;

      /* Identifies the IU names and filters for the IU data that enVision
         requests from the Synchro inventory configuration
         */
      static evC_syn_IU_import_query_data  kSynchroIUsToImport[];

      /* Identifies the IU names and filters for the IU data that enVision
         requires to communicate with the synchro TMs
         */
      static evC_syn_IU_import_query_data  kIUControllersToImport[];

      static unsigned32  kNumberOfIUsToImport;

      static unsigned32  kNumberOfIUControllersToImport;
};
extern int
find_IU_in_synchro_IU_Array( const char *IU_Name, const char *Filter, const int startPosition );


const boolean
StrCmp( const char *first, const char* second );

const IUBdInfoHeadEntry *
get_IU_head_entry( const char *iuName, const int headNumber );


CHAN_SET *get_IU_chan_set (const char *iu_name);

void
get_HFi_Adapter_information(struct system_config_struct * cf ,const char *iuName, const char *filter);

#endif // #if !defined(TPA)

enum evC_syn_IU_types {
    EVi_DPS,
    EVi_CPS,
    EVi_PPS,
    EVi_ECPS,
    EVi_CTMUX,
    EVi_AP,
    EVi_LAST_IU = EVb_LAST_BOARD
};

struct ev_TM_Id {
    unsigned int tmType;      //  from tm_types.h
    unsigned int CrateAddr;
    unsigned int BaseAddr;
    unsigned short EnableBit;
    char Crate;
    char Slot;

    ev_TM_Id ( unsigned int tm = EVi_LAST_IU, unsigned int CrAddr = 0, 
				unsigned int BaAddr = 0, unsigned short EnBit = 0, char Cr = 0, char Sl = 0)
		: tmType( tm ), CrateAddr (CrAddr), BaseAddr (BaAddr), EnableBit (EnBit), Crate (Cr), Slot (Sl) {};

    int Valid () { return (BaseAddr == 0 ? 0 : 1); }
    void Print () { fprintf (stderr, "tmType = %u BaseAddr = 0x%08X EnableBit = 0x%04X CrateAddr = 0x%08X Crate = %d Slot = %d\n",
                tmType, BaseAddr, EnableBit, CrateAddr, Crate, Slot); }		// 32_to_64_porting
};

#define EV_TM_ID_NUM_INTS (sizeof(ev_TM_Id)/sizeof( signed int ))




#endif /* if !SYNCHRO_CONFIG_H */
