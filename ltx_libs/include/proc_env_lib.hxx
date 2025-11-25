//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_env_lib.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef PROC_ENV_LIB_HXX
#define PROC_ENV_LIB_HXX

#include <stdio.h>

#include "evxa/EVX_Types.hxx"
#include "mtplib/mtp_boolean.h"
#include "mtplib/evx_typedefs.hxx"

//the registers we care for, use enum. The enum name is the same
//as the board name the register controls plus "ID". Note this
//is different from the RDBU reg_names enum. Note the order must match
//that of VX250_Regs defined in dig_register.cxx
//Note: it's easier to always add new register at the end
enum RegName
{
    CBIFID = 0,//envision register reg_names - CBBDID
    DPROLID,   //FLBID
    DWBFID,    //DWBBID
    FARMID,    //FABID
    FLBOOTID,  //FLBOOT
    FLSPAREID, //FLSPARE
    PECID,     //PEBDID
    PEC_ID,    //PE_BDID
    PE_BDSNID, //PE_BDSN
    TLBDID,    //TLBBID
    TLDMODEID, //TLDMODE - non board related
    TLMODEID,  //TLMODE - non board related
    TPATID,    //TTBID
    TRIGID,    //TRBDID
    TSIID,     //TSBDID
    TTADTID,   //TTADT - non board related
    TTDLYID,   //TTDLY - non board related
    TTDMARID,  //TTDMAR - non board related
    TTGENID,   //TTGEN - non board related
    TTMODEID,  //TTMODE - non board related
    TTRSTID,   //TTRST - non board related
    FLHIPID,   //FLHIP - added three dpro related registers
    FLHPORTID, //FLHPORT    
    FLSTATID,  //FLSTAT
    TSSMODEID, //TSSMODE - non board related?
    LASTREGID
};
extern const char *hf_sim_names[];

/* Fusion HF board type and board id are copied form /vobs/src/include/rtus_bit_codes.h*/
#ifndef RTUS_BIT_CODES_H //avoid multiple definition
typedef enum
{
    /* PEC board IDs are upper 6 bits of board ID register */
    EVf_HSDC       = 0x1A,  /*register name PEBDID */
    EVf_PECHV      = 0x1B, 
    EVf_PECCT      = 0x21,
    EVf_PECHF      = 0x22,

  /* CTMUX board ID also upper 6 bits of board ID register */

    EVf_CTMUX      = 0x0B,  /*register name CXBID  */

    /* other board IDs are upper 5 bits of board ID register */
    EVf_CBIFGL2    = 0x0E,  /*register name CBBDID */
    EVf_CBIFNT     = 0x1C,

    EVf_FARMCT     = 0x0F,  /*register name FABID */
    EVf_FARMNT     = 0x1B,
    EVf_FARM500    = 0x1C,

    EVf_DWBFNTa    = 0x01,  /*register name DWBBID */
    EVf_DWBFCT     = 0x03,
    EVf_DWBFNT     = 0x1D,

    EVf_TSI500     = 0x01,  /*register name TSBDID */
    EVf_TSI3       = 0x02,  

    EVf_TSICT      = 0x02,
    EVf_TSINTa     = 0x03,

    EVf_TSINT      = 0x1E,

    EVf_DPRO       = 0x01,  /*register name FLBID */
    EVf_DPROPL     = 0x02,
    EVf_DPROL      = 0x0F,
    EVf_FLMYHF     = 0x1F,

    EVf_FLMYDB     = 0x02,  /*register name FDBID */

    EVf_TPATHF     = 0x0F,  /*register name TTBID */
    EVf_TPAT2      = 0x17,
    EVf_TPAT2A     = 0x19, 
    EVf_TPATNT     = 0x19, 

    EVf_TLBD       = 0x0F,  /*register name TLBBID */
    EVf_TLBD2      = 0x01,

    EVf_TRIGNT     = 0x01,	/*register name TRBDID */ 

    EVf_LAST_BOARD = 0x3FF
} evC_hf_board_types_t;

typedef enum
{
    EVb_BD_NOT_INSTALLED = 0,
    EVb_DPROPL     = 0x008,
    EVb_CTMUX      = 0x058, 
    EVb_HSDC       = 0x068,
    EVb_PECHV      = 0x069,
    EVb_PECVX      = 0x06A,
    EVb_FACB       = 0x06B,
    EVb_VXBUF      = 0x06C,
    EVb_TLBD3      = 0x06D,
    EVb_TMBD       = 0x06E,
    EVb_FTBP       = 0x06F,
    EVb_CBIFGL2    = 0x070, 
    EVb_DPROL      = 0x078,
    EVb_FARMCT     = 0x079,
    EVb_TPATHF     = 0x07B, 
    EVb_TLBD       = 0x07C, 
    EVb_TLBD2      = 0x07D, 
    EVb_PECCT      = 0x087,
    EVb_PECHF      = 0x088,
    EVb_TPAT2      = 0x0BE,
    EVb_TPAT2A     = 0x0CD, 
    EVb_TPATNT     = 0x0CE, 
    EVb_FLMYDB     = 0x0D5,
    EVb_DPRO       = 0x0D6,
    EVb_FARMNT     = 0x0D9,
    EVb_CBIFNT     = 0x0E3,
    EVb_FARM500    = 0x0E4,
    EVb_DWBFNT     = 0x0E9,
    EVb_DWBFNTa    = 0x0EA,  /* DWBFNT modified by Ando */
    EVb_DWBFCT     = 0x0EB,
    EVb_TSI500     = 0x0F6, 
    EVb_TSINT      = 0x0F7,
    EVb_TSI3       = 0x0FB,	 /* Valid substitute board of TSI500 */
    EVb_FLMYHF     = 0x0F8,
    EVb_TSICT      = 0x0F9,
    EVb_TSINTa     = 0x0FA,  /* TSINT modified by Ando */
    EVb_TRIGNT     = 0x0A0,  /* TRIGNT board in config */ 

    EVb_LAST_DIGITAL_BOARD = 0x3FF,
    EVb_FIRST_SYNCHRO_BOARD = 0x400,

    EVb_SDPS       = 0x401,
    EVb_SCPS       = 0x402,
    EVb_SPPS       = 0x403,
    EVb_TMUPLUS    = 0x404,
    EVb_ABDB       = 0x405,
    EVb_SECPS      = 0x406,
    EVb_SOVI       = 0x407,
    EVb_SVI16      = 0x408,
    EVb_HCOVI      = 0x409,
    EVb_SVI16B     = 0x40A,

    EVb_LAST_SYNCHRO_BOARD,
    EVb_LAST_BOARD 
} evC_board_types_t;

struct board_names_struct {
      evC_hf_board_types_t bd_id;         /* board type field from BID register */
      evC_board_types_t bd_type;          /* board type enumeration             */
};
#endif  //#ifndef RTUS_BIT_CODES_H

struct DigitalCrateTypeName
{
    EVX_DIGITAL_CRATE_TYPE type;
    const char            *name;
};

extern DigitalCrateTypeName DigitalCrateTypeNames[];
extern const char *hf_sim_names[];
//utility functions for digital stuff
extern int get_dig_board_part_num(char *bd_name);
extern const char *get_dig_board_slot(const char *bd_name, int instance, int num_chan);
extern void get_dig_board_var_rev(int var_rev, int &var, int &rev);
extern int get_dig_crate_info(char *crate_name);

//given the board id and reg type, return the values
extern void proc_get_board_data (unsigned32 board_id, RegName reg, evC_board_types_t& bd_type,
                                int32 &serial, int32 &var, int32 &rev);
extern void proc_get_board_data (unsigned32 board_id, const char *bd_name, evC_board_types_t& bd_type,
                                int32 &serial, int32 &var, int32 &rev, BOOL debug_data = NO);
//type to name convert
extern const char *env_board_type_to_name(evC_board_types_t type);

//read/write - board version(board control/id register)
extern int32 proc_read_env_board(const char *bd_name, int instance);

evC_board_types_t dig_board_name_to_type(char *name);

//convert a short version of digital board part number into
//the real number
//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

