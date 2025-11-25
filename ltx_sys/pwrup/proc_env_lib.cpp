//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_env_lib.cxx  --  
//
// This file contains some utility functions that deal with digital
// stuff.
//////////////////////////////////////////////////////////////////////
#include <strings.h>
#ifdef LINUX_TARGET
#include <string.h>
#endif

#include "include/tkn.h"


#include "include/proc_env_lib.hxx"

#define EV_NS(str) (str ? str : "")
//digital boards table - Use TKN_TAB for fast binary search
//note we haven't add VX4 boards yet
//note: these part numbers are also defined in include/pwrup.h
static TKN_TAB dig_bds_part_num[] =
{   /* board name */    /* board id */
    {"\04DPRO"       ,  7461},
    {"\04HSDC"       ,  7439},
    {"\04TLBD"       ,  7419},
    {"\04TSI3"       ,  7495}, 
    {"\05CTMUX"      ,  7449},
    {"\05DPROL"      ,  7438},
    {"\05PECCT"      ,  7435},
    {"\05PECHF"      ,  7393},
    {"\05PECHV"      ,  207},
    {"\05TLBD2"      ,  7477},
    {"\05TPAT2"      ,  7219},
    {"\05TSICT"      ,  7462},
    {"\05TSINT"      ,  7368},
    {"\06CBIFNT"     ,  7305},
    {"\06DPROPL"     ,  2393},
    {"\06DWBFCT"     ,  7463},
    {"\06DWBFNT"     ,  7284},
    {"\06FARMCT"     ,  7441},
    {"\06FARMNT"     ,  7313},
    {"\06FLMYDB"     ,  7448},
    {"\06FLMYHF"     ,  7410},
    {"\06TPAT2A"     ,  7335},
    {"\06TPATHF"     ,  7335},
    {"\06TPATNT"     ,  7310},
    {"\06TRIGNT"     ,  7455},  
    {"\06TSI500"     ,  7445},
    {"\06TSINTa"     ,  7467},
    {"\07CBIFGL2"    ,  7478},
    {"\07DWBFNTa"    ,  7468},
    {"\07FARM500"    ,  7446}
};

#define DIG_BDS_SIZE  (sizeof(dig_bds_part_num) / sizeof(TKN_TAB))

//given the digital board name, return LTX pre-assigned ID.
//Note: it's possible that the user put a regular name for the
//board, but the actual board can be a variation of the board, e.g.
//user says TLBD, but actually it's TLBD2, so we need to read the
//actual hardware to find out it's real name
int get_dig_board_part_num(char *bd_name)
    {
    return tkn_search(dig_bds_part_num, DIG_BDS_SIZE, bd_name);
    }

//get the slot name the board is in
const char *get_dig_board_slot(const char *bd_name, int instance, int num_chan)
    {
    //first figure out it's instance inside the crate(digital or test head)
    static char pec_slot[6] = "J2001";
    int cinst = (num_chan <= 256) ? (instance % (256/num_chan)) : instance;
    if (strncmp(bd_name, "FARM", 4) == 0)
        {
        //deal with various FARM board
        switch (cinst)
            {
            case 0:
                return "J01";
            case 1:
                return "J02";
            case 2:
                return "J03";
            case 3:
                return "J04";
            case 4:
                return "J07";
            case 5:
                return "J08";
            case 6:
                return "J09";
            case 7:
                return "J10";
            case 8:
                return "J15";
            case 9:
                return "J16";
            case 10:
                return "J17";
            case 11:
                return "J18";
            case 12:
                return "J21";
            case 13:
                return "J22";
            case 14:
                return "J23";
            case 15:
                return "J24";
            default:
                return "what FARM?"; //this will never happen
            }
        }
    else if (strncmp(bd_name, "DWBF", 4) == 0)
        {
        //various DWBF board
        switch (cinst)
            {
            case 0:
                return "J06";
            case 1:
                return "J19";
            default:
                return "what DWBF?"; //never happen
            }
        }
    else if (strncmp(bd_name, "DPRO", 4) == 0)
        {
        //possible variaties of DPRO board - DPRO, DPROL, DPROPL
        switch (cinst)
            {
            case 0:
                return "J05";
            case 1:
                return "J20";
            default:
                return "what DPRO?"; //never happen
            }
        }
    else if (strncmp(bd_name, "CBIF", 4) == 0)
        {
        //various types of CBIF board
        if (cinst == 0)
            return "J12";
        else
            return "what CBIF?"; //never happen
        }
    else if (strncmp(bd_name, "TSI", 3) == 0)
        {
        if (cinst == 0)
            return "J13";
        else
            return "what TSI?";
        }
    else if (strncmp(bd_name, "TRIG", 4) == 0)
        {
        if (cinst == 0)
            return "J14";
        else
            return "what TRIG?";
        }
    //finished digital boards inside digital crate
    //now take care of digital boards inside test head(only PEC card)
    else if (strncmp(bd_name, "PEC", 3) == 0) //what is HSDC???
        {
        //pec card slot starts at J2001
        //note we use a static string as return, the caller of this function
        //should make sure to use the result right away(or make a copy of it
        //for later use)
        if (instance < 64)
            {
            sprintf(pec_slot, "J%d", 2001 + instance);
            return pec_slot;
            }
        else
            return "what PEC?";
        }
    //now take care of boards inside of VME crate - TPAT, TLBD, TLBD2
    //note that generally those boards are in P5-P9, but their position is
    //flexible in those slots, what's assigned here is just the most common
    //configuration, it's upto the user to make sure they are correct.
    //Another way is not to specify those in user_config file at all
    else if (strncmp(bd_name, "TPAT", 4) == 0)
        {
        //one system has only one TPAT
        if (instance == 0)
            return "P6";
        else
            return "what TPAT?";
        }
    else if(strcmp(bd_name, "TLBD") == 0)
        {
        //one system has only one TLBD
        if (instance == 0)
            return "P7";
        else
            return "what TLBD?";
        }
    else if (strcmp(bd_name, "TLBD2") == 0) //TLBD2 is a new board that has VME/VSB, TPAT, TLBD functionalities
        {
        if (instance == 0)
            return "P9"; //the old spare slot
        else
            return "what TLBD2?";
        }
    else
        return "what?"; //test
    }

//given the variation/revision combined in an integer, get the variation and revision value
void get_dig_board_var_rev(int var_rev, int &var, int &rev)
    {
    var = ((var_rev >> 5) & 0x07); //the upper 3 bits
    rev = (var_rev & 0x1F); //lower 5 bits
    }

#include "include/pwrup_types.h"

//digital crates table. The value is a combination of digital crate number and type,
//the type +1 because EVX_VX125 is 0
static TKN_TAB dig_crates[] =
{   /*crate name*/    /* crate_num << 8 | digital_type */
    {"\12VX250_DIG0", ((VX250_DIG0_CRATE_NUM << 8) | (EVX_VX250+1))},
    {"\12VX250_DIG1", ((VX250_DIG1_CRATE_NUM << 8) | (EVX_VX250+1))},
    {"\12VX250_DIG2", ((VX250_DIG2_CRATE_NUM << 8) | (EVX_VX250+1))},
    {"\12VX250_DIG3", ((VX250_DIG3_CRATE_NUM << 8) | (EVX_VX250+1))},
    {"\12VX500_DIG0", ((VX250_DIG0_CRATE_NUM << 8) | (EVX_VX500+1))},
    {"\12VX500_DIG1", ((VX250_DIG1_CRATE_NUM << 8) | (EVX_VX500+1))},
    {"\12VX500_DIG2", ((VX250_DIG2_CRATE_NUM << 8) | (EVX_VX500+1))},
    {"\12VX500_DIG3", ((VX250_DIG3_CRATE_NUM << 8) | (EVX_VX500+1))},
    {"\21FUSION_L2L_COOLER", (COOLER_CRATE_NUM << 8)}
};

#define DIG_CRATES_SIZE (sizeof(dig_crates) / sizeof(TKN_TAB))

int get_dig_crate_info(char *crate_name)
    {
    return tkn_search(dig_crates, DIG_CRATES_SIZE, crate_name);
    }

//the following two arrays need to be in the same order as the EVX_DIGITAL_CRATE_TYPE
//defined in mtplib/evx_types.hxx
DigitalCrateTypeName DigitalCrateTypeNames[] =
{
    {EVX_VX250,      "DNT"},  //DNT is another name for VX250 digital?
    {EVX_VX500,      "VX500"},
    {EVX_VX4,        "VX4"},
    {EVX_VX5,        "VX5"},
    {EVX_VX5_EPC,    "VX5_EPC"},
    {EVX_VX6,        "VX6"},
    {EVX_CX,         "CX"},
    {EVX_FX1,	     "FX1"},
    {EVX_FX2,	     "FX2"},
    {EVX_DX,         "DX"},
    {EVX_MX,         "MX"},
    {EVX_EX,         "EX"},
    {EVX_MX20C,      "MX20C"} 
};

//default hf simulator directory name
const char *hf_sim_names[] = { "HF_sim",        //EVX_VX125
                         "HF_sim",        //EVX_VX250
                         "HF_VX3_sim",    //EVX_VX500
                         "HFi_VX4_sim",   //EVX_VX4
                         "HFi_VX5_sim",   //EVX_VX5
                         "HFi_VX5_EPC_sim", //EVX_VX5_EPC
                         "hf_vx6_sim",    //EVX_VX6
                         "CX_sim",        //EVX_CX
                         "EX_FX1_sim",    //EVX_FX1
                         "fx2_sim",       //EVX_FX2
                         "DX_sim",        // EVX_DX
                         "MX_sim",        // EVX_MX 
                         "EX_sim"         // EVX_EX
};
/********** Copied from evConfArray.cxx **************/

/* *****************************************************************************
    Fusion HF board type arrays. Relates upper board ID bit field from the
    board ID register data to the board type name enumeration.
    The array is selected by the board ID register name.
   ***************************************************************************** */


static struct board_names_struct evC_pe_types[] = {  /* BID register name: PEBDID */
   { EVf_PECHF,      EVb_PECHF      },
   { EVf_PECHV,      EVb_PECHV      },
   { EVf_HSDC,       EVb_HSDC       },
   { EVf_PECCT,      EVb_PECCT      },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

static struct board_names_struct evC_cbif_types[] = {  /* BID register name: CBBDID */
   { EVf_CBIFNT,     EVb_CBIFNT     },
   { EVf_CBIFGL2,     EVb_CBIFGL2     },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

static struct board_names_struct evC_farm_types[] = {  /* BID register name: FABID */
   { EVf_FARMNT,     EVb_FARMNT     },
   { EVf_FARM500,    EVb_FARM500    },
   { EVf_FARMCT,     EVb_FARMCT     },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

static struct board_names_struct evC_dwbf_types[] = {  /* BID register name: DWBBID */
   { EVf_DWBFNT,     EVb_DWBFNT     },
   { EVf_DWBFNTa,    EVb_DWBFNTa    },
   { EVf_DWBFCT,     EVb_DWBFCT     },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

static struct board_names_struct evC_tsint_types[] = {  /* BID register name: TSBDID */
   { EVf_TSINT,      EVb_TSINT      },
   { EVf_TSI500,     EVb_TSI500     },
   { EVf_TSI3,	     EVb_TSI3       },          /* Valid substitute board of TSI500 */   
   { EVf_TSINTa,     EVb_TSINTa     },
   { EVf_TSICT,      EVb_TSICT      },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

static struct board_names_struct evC_tpat_types[] = {  /* BID register name: TTBID */
   { EVf_TPAT2A,     EVb_TPAT2A     },
   { EVf_TPATHF,     EVb_TPATHF     },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

static struct board_names_struct evC_tlbd_types[] = {  /* BID register name: TLBBID */
   { EVf_TLBD,       EVb_TLBD       },
   { EVf_TLBD2,      EVb_TLBD2      },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

static struct board_names_struct evC_flbd_types[] = {  /* BID register name: FLBID */
   { EVf_DPRO,       EVb_DPRO       },
   { EVf_DPROPL,     EVb_DPROPL     }, 
   { EVf_DPROL,      EVb_DPROL      },
   { EVf_FLMYHF,     EVb_FLMYHF     },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

static struct board_names_struct evC_dpro_types[] = {  /* BID register name: FDBID */
   { EVf_FLMYDB,     EVb_FLMYDB     },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

static struct board_names_struct evC_ctmux_types[] = {  /* BID register name: CXBID */
   { EVf_CTMUX,      EVb_CTMUX      },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

static struct board_names_struct evC_trignt_types[] = { /*BID register name: TRBDID */ 
    {EVf_TRIGNT,	EVb_TRIGNT },
    {EVf_LAST_BOARD, EVb_LAST_BOARD }
};


//convert a short version of digital board part number into
//the real number
// input:
//   board_id: the raw data read from a board register
//   register: the register name
// output:
//   bd_type: the board type
//   serial:  board serial number
//   var:     board variation
//   rev:     board revision 
void proc_get_board_data (unsigned32 board_id, RegName reg, evC_board_types_t& bd_type, int32 &serial, int32 &var, int32 &rev)
{
    bd_type = EVb_BD_NOT_INSTALLED;
    switch (bd_type) {
        case EVb_PECHF:     /* PECHF has non-standard rev and serial number format */
        case EVb_HSDC:      /* HSDC has non-standard format */
        case EVb_CTMUX:     /* CTMUX has non-standard format */
        case EVb_PECCT:     /* PECCT has non-standard format */
	    serial = board_id & 0x0003FFFF;
            var = (board_id & 0x03800000) >> 23;
            rev = (board_id & 0x007C0000) >> 18;
	    break;

        case EVb_PECHV:     /* PECHV has non-standard rev and serial number format */
            serial = board_id & 0x00FFFFFF;
            if (board_id & 0x00FFFFFF) //Checks if valid data on EEPROM
                {
                var = 1;
                rev = 1;
                }
	    break;
            
        default:
	    serial = board_id & 0x0007FFFF;
            var = (board_id & 0x07000000) >> 24;
            rev = (board_id & 0x00F80000) >> 19;
	    break;
    }

}

void proc_get_board_data (unsigned32 board_id, const char *bd_name, evC_board_types_t& bd_type,
                                int32 &serial, int32 &var, int32 &rev, BOOL debug_data)
    {
    if (!board_id || board_id == 0xFFFFFFFF || !bd_name || !*bd_name) //validity check
        {
        bd_type = EVb_BD_NOT_INSTALLED;
        serial = var = rev = 0;
        if (debug_data)
            printf("\t\tThe board does not exist!\n");
        return;
        }
    proc_get_board_data(board_id, (RegName)0, bd_type, serial, var, rev);
    if (debug_data)
        {
        if (bd_type != EVb_BD_NOT_INSTALLED)
            {
            printf("\t\tBoard type     : %d(%s)\n", bd_type, EV_NS(env_board_type_to_name(bd_type)));
            printf("\t\tBoard serial # : %d\n", serial);
            printf("\t\tBoard variation: %d\n", var);
            printf("\t\tBoard revision : %d\n", rev);
            }
        else
            printf("\t\tUnknown board type!\n");
        }
    }

const char *env_board_type_to_name(evC_board_types_t type)
    {
    switch (type)
        {
        case EVb_BD_NOT_INSTALLED: // = 0,
            return NULL; //no board
        case EVb_CTMUX://      = 0x058,
            return "CTMUX";
        case EVb_HSDC://       = 0x068,
            return "HSDC";
        case EVb_PECHV://      = 0x069,
            return "PECHV";
        case EVb_PECVX://      = 0x06A,
            return "PECVX";
        case EVb_FACB://       = 0x06B,
            return "FACB";
        case EVb_VXBUF://      = 0x06C,
            return "VXBUF";
        case EVb_TLBD3://      = 0x06D,
            return "TLBD3";
        case EVb_TMBD://       = 0x06E,
            return "TMBD";
        case EVb_FTBP://       = 0x06F,
            return "FTBP";
        case EVb_CBIFGL2://    = 0x070,
            return "CBIFGL2";
        case EVb_DPROL://      = 0x078,
            return "DPROL";
        case EVb_DPROPL://     = 0x008  
            return "DPROPL"; 
        case EVb_FARMCT://     = 0x079,
            return "FARMCT";
        case EVb_TPATHF://     = 0x07B,
            return "TPATHF";
        case EVb_TLBD://       = 0x07C,
            return "TLBD";
        case EVb_TLBD2://      = 0x07D,
            return "TLBD2";
        case EVb_PECCT://      = 0x087,
            return "PECCT";
        case EVb_PECHF://      = 0x088,
            return "PECHF";
        case EVb_TPAT2://      = 0x0BE,
            return "TPAT2";
        case EVb_TPAT2A://     = 0x0CD,
            return "TPAT2A";
        case EVb_TPATNT://     = 0x0CE,
            return "TPATNT";
        case EVb_FLMYDB://     = 0x0D5,
            return "FLMYDB";
        case EVb_DPRO://       = 0x0D6,
            return "DPRO";
        case EVb_FARMNT://     = 0x0D9,
            return "FARMNT";
        case EVb_CBIFNT://     = 0x0E3,
            return "CBIFNT";
        case EVb_FARM500://    = 0x0E4,
            return "FARM500";
        case EVb_DWBFNT://     = 0x0E9,
            return "DWBFNT";
        case EVb_DWBFNTa://    = 0x0EA,  /* DWBFNT modified by Ando */
            return "DWBFNTa";
        case EVb_DWBFCT://     = 0x0EB,
            return "DWBFCT";
        case EVb_TSI500://     = 0x0F6,
            return "TSI500";
        case EVb_TSINT://      = 0x0F7,
            return "TSINT";
        case EVb_TSI3://       = 0x0FB,  /* Valid substitute board of TSI500 */
            return "TSI3";
        case EVb_FLMYHF://     = 0x0F8,
            return "FLMYHF";
        case EVb_TSICT://      = 0x0F9,
            return "TSICT";
        case EVb_TSINTa://     = 0x0FA,  /* TSINT modified by Ando */
            return "TSINTa";
        case EVb_TRIGNT://     = 0x0A0,  /* TRIGNT board in config */
            return "TRIGNT";
        default: //unknown board
            return "UNKNOWN";
        }
    }

//board name to type table: note: maintain ordered
static TKN_TAB digBdsNameToType[] = 
{
    {"\04DPRO",     EVb_DPRO    },//       = 0x0D6,
    {"\04FACB",     EVb_FACB    },//      = 0x06B,
    {"\04FTBP",     EVb_FTBP    },//       = 0x06F,
    {"\04HSDC",     EVb_HSDC    },//      = 0x068,
    {"\04TLBD",     EVb_TLBD    },//       = 0x07C,
    {"\04TMBD",     EVb_TMBD    },//       = 0x06E,
    {"\04TSI3",     EVb_TSI3    },//       = 0x0FB,  /* Valid substitute board of TSI500 */
    {"\05CTMUX",    EVb_CTMUX   },//      = 0x058,
    {"\05DPROL",    EVb_DPROL   },//      = 0x078,
    {"\05PECCT",    EVb_PECCT   },//      = 0x087,
    {"\05PECHF",    EVb_PECHF   },//      = 0x088,
    {"\05PECHV",    EVb_PECHV   },//      = 0x069,
    {"\05PECVX",    EVb_PECVX   },//      = 0x06A,
    {"\05TLBD2",    EVb_TLBD2   },//      = 0x07D,
    {"\05TLBD3",    EVb_TLBD3   },//      = 0x06D,
    {"\05TPAT2",    EVb_TPAT2   },//      = 0x0BE,
    {"\05TSICT",    EVb_TSICT   },//      = 0x0F9,
    {"\05TSINT",    EVb_TSINT   },//      = 0x0F7,
    {"\05VXBUF",    EVb_VXBUF   },//      = 0x06C,
    {"\06CBIFNT",   EVb_CBIFNT  },//     = 0x0E3,
    {"\06DPROPL",   EVb_DPROPL  },//     = 0x008  
    {"\06DWBFCT",   EVb_DWBFCT  },//     = 0x0EB,
    {"\06DWBFNT",   EVb_DWBFNT  },//     = 0x0E9,
    {"\06FARMCT",   EVb_FARMCT  },//     = 0x079,
    {"\06FARMNT",   EVb_FARMNT  },//     = 0x0D9,
    {"\06FLMYDB",   EVb_FLMYDB  },//     = 0x0D5,
    {"\06FLMYHF",   EVb_FLMYHF  },//     = 0x0F8,
    {"\06TPAT2A",   EVb_TPAT2A  },//     = 0x0CD,
    {"\06TPATHF",   EVb_TPATHF  },//     = 0x07B,
    {"\06TPATNT",   EVb_TPATNT  },//     = 0x0CE,
    {"\06TRIGNT",   EVb_TRIGNT  },//     = 0x0A0,  /* TRIGNT board in config */
    {"\06TSI500",   EVb_TSI500  },//     = 0x0F6,
    {"\06TSINTa",   EVb_TSINTa  },//     = 0x0FA,  /* TSINT modified by Ando */
    {"\07CBIFGL2",  EVb_CBIFGL2 },//    = 0x070,
    {"\07DWBFNTa",  EVb_DWBFNTa },//    = 0x0EA,  /* DWBFNT modified by Ando */
    {"\07FARM500",  EVb_FARM500 },//    = 0x0E4,
};

#define DIG_BOARDS_NAME_SIZE (sizeof(digBdsNameToType)/sizeof(TKN_TAB))

evC_board_types_t dig_board_name_to_type(char *name)
    {
    return (evC_board_types_t)tkn_search(digBdsNameToType, DIG_BOARDS_NAME_SIZE, name);
    }


//give a board name and the board instance, return the board raw id
int32 proc_read_env_board(const char *bd_name, int instance)
    {
        return 0;
    }





//
// Local Variables:
// c-file-style: "ltx"
// End:
//


