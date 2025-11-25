#if !defined(TESTER_STRUCT_H)
#define TESTER_STRUCT_H

/******************************************************************************************************


	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	tester_struct.h - The run-time shared memory data structure on the
		TC which contains descriptions of and information about
		the tester hardware. This is intended to contain tester
		specific information.

	Created: Don Organ, July 26, 1993

	History: Minor modification to build under C++ 09/16/93 -Neela
	    10/05/93  vas  Added TesterHWConfig for actual tester hardware config data
	    11/12/93  vas  Added UserConfigBds[] for run-time config board data
	    05-19-94 -JNN- Added tester_struct function GetUserBdStatus.

 ******************************************************************************************************/

#if !defined(STATEMENT_ID)
#endif
#include <limits.h>
#if !defined(TR_TYPEDEFS)
#endif
//#if !defined(BOOT_IO_H)
//#include <boot_io.h>
//#endif
#ifndef WIN32 //added for porting to ASLX
#if !defined(SHMEM_STRUCT_H)
#endif
#endif // WIN32 //added for porting to ASLX
#if !defined(USER_CONFIG_H)
#include <user_config.h>
#include "include/EVResource.hxx"
#endif
#if !defined(DYNAMIC_CONFIG_H)
#include <dynamic_config.h>
#endif
//#if !defined(TPA_CHANGEFLAG_HXX)
//#include <TPA_ChangeFlag.hxx>
//#endif
#if !defined(TESTER_CONFIG_H)
#endif

#include	<string>
#include	<vector>


/******************************************************************************************************
			Tester Struct
 ******************************************************************************************************/

class tester_struct
{
  public:
    int struct_size;		       /* Size of this struct - intended primarily to detect
				          revision problems. */
    char sccs_string[80];	       /* Holds the SCCS revision string - used to detect revision
				          problems. */

    int32 dc_conf_key;                          /* has dynamic config been initialized */

    boolean tester_fault;

    struct evD_config_struct DynamicConfig;
    tester_config_struct UserConfig;           /* run-time hardware configuration */
    struct evC_board_id_struct_t UserConfigBds[MAX_BOARDS_PER_SYS];  /* run-time hardware config board data array */
    system_config_struct TesterHWConfig;       /* tester hardware configuration   */
    farm_to_hsdc_t farm_hsdc[MAX_TEST_HEAD][MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];  /* maps HSDC board instance to connect   ed FARM board instance */
    hvdp_map_t farm_to_hvdp_map; /* FARM to HVDP instance map for TPA HVDP register mapping */
    gto_pin_map_t pec_to_gto_pin_map; /* PECVX/JPEC to GTO instance map for tester channel mapping */

#if !defined(PHASE_TPA)
    void		DebugDump(FILE *fout=stderr,unsigned int indent=0, const char* section=NULL) const;
    void		Init();
    /*To remove ev_cm
    void		InitCMFields(struct EV_CM_RESPONSE*); */
    evC_board_status_t  GetUserBdStatus(reg_names reg, int32 head, int32 instance);  /* find a board by register name + instance in the system and return its status */
    evC_board_status_t  GetBdStatus(evC_board_types_t bd_type, int32 head, int32 instance);  /* find a board by board type + instance in the system and return its status */
    int32               GetBdSerialNum(reg_names reg, int32 head, int32 instance);
    int32               GetBdSerialNo(evC_board_types_t bd_type, int32 head, int32 instance);
    int32               GetBdBasePartNum(evC_board_types_t bd_type, int32 head, int32 instance);

#endif

};


/******************************************************************************************************
			Extern definitions.
 ******************************************************************************************************/

extern tester_struct *ev_ts;	       /* The run-time pointer. */

#endif				       /* TESTER_STRUCT_H */
