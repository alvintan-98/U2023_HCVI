/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: evConfArrays.c

    Created:  Mark Deome,  Date 4/27/90

    Purpose: To house configuration lookup table arrays. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
    05-12-93 -JNN- Modified PHBID to PHBID1 & PHBID2.
    09-16-93 -Neela Modified for C++
    10-05-93  vas  Added data for system config file enums
    10-21-93  vas  Removed evC_bid_config[] (now dynamic on TPA)
    10-25-93  vas  Moved evC_crates[] and evC_bd_status[] to PHASE_EXEC_LIB
    11-09-93  vas  Revised evB_bds[] for D50 boards
    01-31-94  vas  Added VME_CRATE to evC_crates[]
    02-23-94  vas  Added EVc_NO_BD_TYPE to evC_categories[]
    03-30-94  vas  Updates for D50 board ID changes: CABB and CBIF boards
    04-07-94  vas  Upgraded Power Board minimum rev level
    06-16-94  vas  Added TPAT2 board for D50 and EVb_EPIF, EVb_IDDQP for Delta Series
    06-17-94  vas  Added ABIF2 board
    06-21-94  vas  Added TSEQ50 board for D50
    07-08-94  bs   Updated TPA board IDs for diff testers
    08-29-94  vas  Removed EVb_APSB
    09-07-94  vas  Expanded evC_bd_status[]
    09-22-94  vas  Added evC_dps_names[]
    10-26-94  vas  Revised #ifdef's to include data arrays into EV_LIB
    03-14-95  vas  Revised board type THBD6 to THBD7
    03-16-95  vas  Added board types DWBFA, FARM50AC, VMOD_4M and VMOD_8M
    03-30-95  vas  Added EVb_APSMX, EVb_APSPX, EVb_APGNP
    04-11-95  vas  Added EVb_FARM50B
    05-02-95  vas  Added EVb_FARM50C and EVb_FARM50CX
    06-01-95 ISOBE Added EVb_TSEQET, EVb_TCALPET, EVb_FARMET, EVb_VMODET_4M and EVb_VMODET_8M
                     to support Delta50C and DeltaET
    09-14-95  vas  Added simulated SystemFile names to evS_systems[]
    11/08/95  vas  Added EVb_SPAG for D100 APS
    01/05/96  vas  Added EVb_SPMY2M, EVb_SPMY4M, EVb_SPMY8M and EVb_SPMY16M for D100 APS
    12-20-95  vas  Added EVs_DST to evS_systems[] and EVb_ASPU_HR/EVb_ASPU_HS boards
    01-19-96  MED  Added EVs_DSC, EVs_DNT, and Software Port data structure.
    05-10-96  MED  Added Delta/STE and Delta50D systems and boards.
    07-10-96  vas  Added EVs_DSTE to applicable systems for EVb_ASPU_HR/EVb_ASPU_HS boards
    08-30-96  DHJ  LTXtr07688:  Added EVb_DWBFM for EVs_DSTE_G,
                         Took out DSTE (EVs_DSTE_G) from EVb_DWBF.
    09-17-96  DHJ  LTXtr07970:  Added EVb_DWBFM for EVs_DSTE_G
                         added back in DSTE(EVs_DSTE_G) for EVb_DWBF, temporary.
    10-23-96  vas  Added EVb_TCALSET and EVb_TPAT2A boards (SPR LTXtr08454)
    12-05-96  vas  Added EVb_TSINT, EVb_FARMNT, EVb_DWBFNT, EVb_CBIFNT, EVb_TCALNT, EVb_TPATNT boards (SPR LTXtr08407)
    12-19-96  vas  Revised for Delta NT (SPR LTXtr08407)
    08-07-97  MED  Added EVb_CASET and EVb_IGSET (SPR LTXtr12475)
    04/14/98  las  Changed instances of Delta NT to Fusion DS and EVs_DNT to
                   EVs_FDS or EVs_FHF or EVs_FUSION_G - LTXsj20404
    05/08/98  jmd  Added evB_syn_bds
    07/30/98  vas  Revised for Fusion HF configuration (SPR LTXsj20758)
                   
    08-08-98  vas  Added EVb_TLBD board (SPR LTXsj22325)
    10-01-98  vas  Revised for new board ID register formats (SPR LTXun00454)
    11-13-98  vas  Fusion HF board type revision (SPR LTXun00454)
    02-25-99  vas  Added EVb_TPATHF board (SPR LTXun02771)
    05-25-99  vas  Added EVb_HSDC (SPR LTXun04326)
    07-29-99  gsm  Changed min. rev. to 0 for DNT Boards(SPR LTXun05452,05694) 
    02-16-00  vas  Update for hardware licensing (SPR LTXun08265)
    03-02-00  vas  Replaces FLMYHF that was deleted erroneously (SPR LTXun08265)
    03-06-00  vas  Revised DPRO/FLMY board IDs (SPR LTXun08265)
    02-23-00  vas  Revised to integrate config files with Cadence (SPR LTXun07372)
    03-13-00  aday Added CTMUX info
    04-17-00  vas  Revised for VX500 (SPR LTXun10607)
    06-20-00  vas  Revised DPRO/FLMY board type to EVb_DPRO (SPR LTXun08265)
    08-23-00  vas  Added hardware licensing for VX500 (SPR LTXun12883)
    11-07-00  vas  Added TLBD2 and CBIFGL2 to config (SPR LTXun13892)
    01-18-01  vas  Added VX4 boards (SPR LTXun151890)
    05-23-03  vas  Added evC_TesterType global (SPR 74258)
    08-09-04  vas  Added PECVX/JPEC GTO boards to config (SPR 90653)
    
   ***************************************************************************** */
#include "rtus_bit_codes.h"

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB)

/* *****************************************************************************
   custom integrity check pointers.
   ***************************************************************************** */

/* *****************************************************************************
   board category structure.
   ***************************************************************************** */

struct evC_cat_id_struct_t evC_categories[] = {
{ EVc_NO_BD_TYPE, "No Board Category Defined" 	, "EVc_NO_BD_TYPE"},
{ EVc_PIN_ELRF  , "Pin Elect. & Ref. Board"     , "EVc_PIN_ELRF"  },
{ EVc_DIGITAL_OP, "Digital Optional Board"      , "EVc_DIGITAL_OP"},
{ EVc_DIGITAL_BD, "Digital Support Board"       , "EVc_DIGITAL_BD"},
{ EVc_TH_BIF    , "TH Bus Interface Board"      , "EVc_TH_BIF"    },
{ EVc_DIGITAL_BIF, "Digital Bus Interface Board", "EVc_DIGITAL_BIF"},
{ EVc_SYNCHRO_BD , "Synchro Board"              , "EVc_SYNCHRO_BD" },
{ EVc_LOG_MEM_BD, "Log Memory Board"            , "EVc_LOG_MEM_BD" },
{ EVc_DPS_BD    , "Device Power Supply"         , "EVc_DPS_BD"    },
{ EVc_PIN_EL_A1 , "Pin Elect. Board Alternative", "EVc_PIN_EL_A1"  },
{ EVc_PIN_EL_A2 , "Pin Elect. Board Alternative", "EVc_PIN_EL_A2"  },
{ EVc_PIN_EL_A3 , "Pin Elect. Board Alternative", "EVc_PIN_EL_A3"  },
{ EVc_PIN_EL_A4 , "Pin Elect. Board Alternative", "EVc_PIN_EL_A4"  },
{ EVc_NEW_BD	, "Unknown Board type"		, "EVc_NEW_BD"    },  
};

/* *****************************************************************************
   board id test structure.
   ***************************************************************************** */

struct evB_board_id_struct_t evB_bds[] = {

{ EVb_BD_NOT_INSTALLED	, "EVb_BD_NOT_INSTALLED", "NOT INSTALLED"	,  0, (evC_board_cat_t)0 , 0	 , NULL		},
{ EVb_PECVX             , "EVb_PECVX"            , "TH_PECVX"          , 0, EVc_PIN_ELRF      , EVs_ALL_TRILL  , NULL         },
{ EVb_JPEC              , "EVb_JPEC"             , "TH_JPEC"           , 0, EVc_PIN_ELRF      , EVs_ALL_TRILL  , NULL         },
{ EVb_PECVX_GTO         , "EVb_PECVX_GTO"        , "TH_GTO_ML_PECVX"   , 0, EVc_PIN_EL_A1     , EVs_ALL_TRILL  , NULL         },
{ EVb_JPEC_GTO          , "EVb_JPEC_GTO"         , "TH_GTO_ML_JPEC"    , 0, EVc_PIN_EL_A1     , EVs_ALL_TRILL  , NULL         },  
{ EVb_PECVX_GTO_PIN     , "EVb_PECVX_GTO_PIN"    , "TH_GTO_ML_PECVX"   , 0, EVc_PIN_EL_A2     , EVs_ALL_TRILL  , NULL         },
{ EVb_JPEC_GTO_PIN      , "EVb_JPEC_GTO_PIN"     , "TH_GTO_ML_JPEC"    , 0, EVc_PIN_EL_A2     , EVs_ALL_TRILL  , NULL         },
{ EVb_GPCB              , "EVb_GPCB"             , "TH_GPCB"           , 0, EVc_PIN_EL_A3     , EVs_ALL_TRILL  , NULL         },
{ EVb_FACB              , "EVb_FACB"             , "TH_FACB"           , 0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_VXBUF             , "EVb_VXBUF"            , "TH_VXBUF"          , 0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_TLBD3             , "EVb_TLBD3"            , "VX4_TLBD3"         , 0, EVc_TH_BIF        , EVs_ALL_TRILL  , NULL         },
{ EVb_TMBD              , "EVb_TMBD"             , "TH_TMBD"           , 0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_TMBD2             , "EVb_TMBD2"            , "TH_TMBD2"          , 0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_FTBP              , "EVb_FTBP"             , "TH_FTBP"           , 0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_CPEC              , "EVb_CPEC"             , "TH_CPEC"           , 0, EVc_PIN_ELRF      , EVs_ALL_TRILL  , NULL         },
{ EVb_FAXB              , "EVb_FAXB"             , "TH_FAXB"           , 0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_TMXB              , "EVb_TMXB"             , "TH_TMXB"           , 0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_PECFX             , "EVb_PECFX"            , "TH_PECFX"          , 0, EVc_PIN_ELRF      , EVs_ALL_TRILL  , NULL         },
{ EVb_PECFX2            , "EVb_PECFX2"           , "TH_PECFX2"         , 0, EVc_PIN_ELRF      , EVs_ALL_TRILL  , NULL         },
{ EVb_PECHS             , "EVb_PECHS"            , "TH_PECHS"          , 0, EVc_PIN_ELRF      , EVs_ALL_TRILL  , NULL         },
{ EVb_PECFXHV           , "EVb_PECFXHV"          , "TH_PECHV"          , 0, EVc_PIN_ELRF      , EVs_ALL_TRILL  , NULL         },
{ EVb_FACFX             , "EVb_FACFX"            , "TH_FACFX"          , 0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_TMBDFX            , "EVb_TMBDFX"           , "TH_TMBDFX"         , 0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_TMBDFX_TMBD2_TMU        , "EVb_TMBDFX_TMU"              ,"TH_TMBDFX_TMU",                0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_TMBDFX_TMBD2_REFCLK     , "EVb_TMBDFX_REFCLK"           ,"TH_TMBDFX_REFCLK",             0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_TMBDFX_TMBD2_TMU_REFCLK , "EVb_TMBDFX_TMU_REFCLK"       ,"TH_TMBDFX_TMU_REFCLK",         0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_TMBDFX_TMBD3_TMP_REFCLK , "EVb_TMBDFX_TMBD3_TMP_REFCLK" , "TH_TMBDFX_TMBD3_TMP_REFCLK",  0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_TMBDFX_TMBD3            , "EVb_TMBDFX_TMBD3"            , "TH_TMBDFX_TMBD3",             0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_TMBDFX_TMBD3_REFCLK     , "EVb_TMBDFX_TMBD3_REFCLK"     , "TH_TMBDFX_TMBD3_REFCLK ",     0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_TMBDFX_TMBD3_TMP        , "EVb_TMBDFX_TMBD3_TMP"        , "TH_TMBDFX_TMBD3_TMP ",        0, EVc_DIGITAL_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_HSIO        	, "EVb_HSIO"            , "HSIO ",         0, EVc_PIN_EL_A2     , EVs_ALL_TRILL  , NULL         },
{ EVb_TMUPLUS           , "EVb_TMUPLUS"         , "TMU_PLUS"    ,  0, EVc_SYNCHRO_BD    , EVs_ALL_TRILL  , NULL         },
{ EVb_SDPS              , "EVb_SDPS"            , "DPS"		,  1, EVc_SYNCHRO_BD	, EVs_ALL_TRILL  , NULL		},
{ EVb_SCPS              , "EVb_SCPS"            , "CPS"		,  1, EVc_SYNCHRO_BD	, EVs_ALL_TRILL  , NULL		},
{ EVb_SPPS              , "EVb_SPPS"            , "PPS"		,  1, EVc_SYNCHRO_BD	, EVs_ALL_TRILL  , NULL		},
{ EVb_SECPS             , "EVb_SECPS"           , "ECPS"       	,  1, EVc_SYNCHRO_BD	, EVs_ALL_TRILL  , NULL		},
{ EVb_SOVI              , "EVb_SOVI"            , "OVI"		,  1, EVc_SYNCHRO_BD	, EVs_ALL_TRILL  , NULL		},
{ EVb_SVI16             , "EVb_SVI16"           , "VI16"	,  1, EVc_SYNCHRO_BD	, EVs_ALL_TRILL  , NULL		},
{ EVb_SVI16B            , "EVb_SVI16B"          , "VI16B"	,  1, EVc_SYNCHRO_BD	, EVs_ALL_TRILL  , NULL		},
{ EVb_HCOVI             , "EVb_HCOVI"           , "HCOVI"       ,  1, EVc_SYNCHRO_BD	, EVs_ALL_TRILL  , NULL		},   
{ EVb_LAST_BOARD	, "EVb_LAST_BOARD"      , "UNKNOWN"	,  0, EVc_NO_BD_TYPE	, 0              , NULL		},
};

/* *****************************************************************************
    crate ID structure.
   ***************************************************************************** */

struct evC_crate_id_struct_t evC_crates[] = {
{ "HEAD_1"     , HEAD_1      },
{ "HEAD_2"     , HEAD_2      },
{ "BOTH_HEADS" , BOTH_HEADS  },
{ "ANALOG_CR"  , ANALOG_CR   },
{ "CONTROL_CR" , CONTROL_CR  },
{ "QUAD_ONE"   , QUAD_ONE    },
{ "QUAD_TWO"   , QUAD_TWO    },
{ "QUAD_THREE" , QUAD_THREE  },
{ "QUAD_FOUR"  , QUAD_FOUR   },
{ "ALL_QUADS"  , ALL_QUADS   },
{ "ANA_ONE"    , ANA_ONE     },
{ "ANA_TWO"    , ANA_TWO     },
{ "ALL_ANA"    , ALL_ANA     },
{ "BARN_ONE"   , BARN_ONE    },
{ "BARN_TWO"   , BARN_TWO    },
{ "BARN_THREE" , BARN_THREE  },
{ "BARN_FOUR"  , BARN_FOUR   },
{ "ALL_BARNS"  , ALL_BARNS   },
{ "PAT_ONE"    , PAT_ONE     },
{ "PAT_TWO"    , PAT_TWO     },
{ "ALL_PAT"    , ALL_PAT     },
{ "CONT_ONE"   , CONT_ONE    },
{ "CONT_TWO"   , CONT_TWO    },
{ "VME_CRATE"  , VME_CRATE   },
{ "ALL_CONT"   , ALL_CONT    },
{ "DIGIT_ONE"  , DIGIT_ONE   },
{ "DIGIT_TWO"  , DIGIT_TWO   },
{ "ALL_DIGITAL", ALL_DIGITAL },
{ "SYNCHRO_BD" , SYNCHRO     },
{ "ALL_CRATES" , ALL_CRATES  }
};

/* *****************************************************************************
    board status structure.
   ***************************************************************************** */

struct evC_bd_status_t evC_bd_status[] = {
{ "NOT_IN_CONFIG"  , NOT_IN_CONFIG  },
{ "INSTALLED"      , INSTALLED      },
{ "NOT_INSTALLED"  , NOT_INSTALLED  },
{ "IN_CONFIG"      , IN_CONFIG      },
{ "AVAILABLE"      , AVAILABLE      },
{ "UNKNOWN_STATUS" , UNKNOWN_STATUS }
};

/* *****************************************************************************
    DPS board name structure.
   ***************************************************************************** */

struct dps_names_struct evC_dps_names[] = {
   { EVd_SDPS ,      "EVd_SDPS",         "xV/xA", "xV/xA" },
   { EVd_SCPS ,      "EVd_SCPS",         "xV/xA", "xV/xA" },
   { EVd_SPPS ,      "EVd_SPPS",         "xV/xA", "xV/xA" },
   { EVd_SECPS ,     "EVd_SECPS",        "xV/xA", "xV/xA" },
   { EVd_SOVI ,      "EVd_SOVI",         "xV/xA", "xV/xA" },
   { EVd_SVI16 ,     "EVd_SVI16",        "xV/xA", "xV/xA" },
   { EVd_SVI16B ,    "EVd_SVI16B",       "xV/xA", "xV/xA" },
   { EVd_HCOVI ,     "EVd_HCOVI",        "xV/xA", "xV/xA" },
   { EVd_LAST_BOARD, "EVd_LAST_BOARD", "" , ""       }
};

/* *****************************************************************************
    Fusion HF board type arrays. Relates upper board ID bit field from the
    board ID register data to the board type name enumeration.
    The array is selected by the board ID register name.
   ***************************************************************************** */

struct board_names_struct evC_pe_types[] = {  /* BID register name: PEBDID */
   { EVf_PECHF,      EVb_PECHF      },
   { EVf_PECHV,      EVb_PECHV      },
   { EVf_HSDC,       EVb_HSDC       },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

struct board_names_struct evC_cbif_types[] = {  /* BID register name: CBBDID */
   { EVf_CBIFNT,     EVb_CBIFNT     },
   { EVf_CBIFGL2,     EVb_CBIFGL2     },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

struct board_names_struct evC_farm_types[] = {  /* BID register name: FABID */
   { EVf_FARMNT,     EVb_FARMNT     },
   { EVf_FARM500,    EVb_FARM500    },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

struct board_names_struct evC_dwbf_types[] = {  /* BID register name: DWBBID */
   { EVf_DWBFNT,     EVb_DWBFNT     },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

struct board_names_struct evC_tsint_types[] = {  /* BID register name: TSBDID */
   { EVf_TSINT,      EVb_TSINT      },
   { EVf_TSI500,     EVb_TSI500     },
   { EVf_TSI3,	     EVb_TSI3       },          /* Valid substitute board of TSI500 */   
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

struct board_names_struct evC_tpat_types[] = {  /* BID register name: TTBID */
   { EVf_TPAT2A,     EVb_TPAT2A     },
   { EVf_TPATHF,     EVb_TPATHF     },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

struct board_names_struct evC_tlbd_types[] = {  /* BID register name: TLBBID */
   { EVf_TLBD,       EVb_TLBD       },
   { EVf_TLBD2,      EVb_TLBD2      },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

struct board_names_struct evC_flbd_types[] = {  /* BID register name: FLBID */
   { EVf_DPRO,       EVb_DPRO       },
   { EVf_DPROL,      EVb_DPROL      },
   { EVf_DPROPL,     EVb_DPROPL     },
   { EVf_FLMYHF,     EVb_FLMYHF     },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

struct board_names_struct evC_dpro_types[] = {  /* BID register name: FDBID */
   { EVf_FLMYDB,     EVb_FLMYDB     },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

struct board_names_struct evC_ctmux_types[] = {  /* BID register name: CXBID */
   { EVf_CTMUX,      EVb_CTMUX      },
   { EVf_LAST_BOARD, EVb_LAST_BOARD }
};

struct board_names_struct evC_trignt_types[] = { /*BID register name: TRBDID */ 
    {EVf_TRIGNT,	EVb_TRIGNT },
    {EVf_LAST_BOARD, EVb_LAST_BOARD }
};
struct board_names_struct evC_pecvx_types[] = {/*BID register name:PEXBID */
    {EVf_PECVX,		EVb_PECVX },
    {EVf_JPEC,  	EVb_JPEC },
    {EVf_CPEC,  	EVb_CPEC },
    {EVf_PECVX_GTO,	EVb_PECVX_GTO },
    {EVf_JPEC_GTO,  	EVb_JPEC_GTO },
    {EVf_PECVX_GTO_PIN, EVb_PECVX_GTO_PIN },
    {EVf_JPEC_GTO_PIN,  EVb_JPEC_GTO_PIN },
    {EVf_GPCB,          EVb_GPCB },
    {EVf_PECFX,  	EVb_PECFX },
    {EVf_PECFX2,        EVb_PECFX2},
    {EVf_PECHS,         EVb_PECHS},
    {EVf_PECFXHV,       EVb_PECFXHV},
    {EVf_LAST_BOARD, EVb_LAST_BOARD }
};
struct board_names_struct evC_vxbuf_types[] = {/*BID register name:VXBDID */
    {EVf_VXBUF,		EVb_VXBUF },
    {EVf_LAST_BOARD, EVb_LAST_BOARD }
};
struct board_names_struct evC_facb_types[] = {/*BID register name:FACBID  */
    {EVf_FACB,		EVb_FACB },
    {EVf_FAXB,		EVb_FAXB },
    {EVf_FACFX,		EVb_FACFX },
   {EVf_LAST_BOARD, EVb_LAST_BOARD }
};
struct board_names_struct evC_tmbd_types[] = {/*BID register name:TMBBID */
    {EVf_TMBD,		EVb_TMBD },
    {EVf_TMBD2,		EVb_TMBD2 },
    {EVf_TMXB,		EVb_TMXB },
    {EVf_TMBDFX,	EVb_TMBDFX },
   {EVf_LAST_BOARD, EVb_LAST_BOARD }
};
struct board_names_struct evC_tlbd3_types[] = {/*BID register name:TLBBID */
    {EVf_TLBD3,		EVb_TLBD3 },
    {EVf_LAST_BOARD, EVb_LAST_BOARD }
};

/* ***************************************************************************** */
/* * GLOBAL configuration definitions                                          * */
/* ***************************************************************************** */

const struct evC_board_part_numbers_info  evC_PartNumbersInfo[] = { 
//  board type    prefix  base
//                  ID
   {EVb_BD_NOT_INSTALLED , {0, 0}},
   {EVb_PECHF      ,  {865,  7393}},
   {EVb_PECHV      ,  {865,  207}},
   {EVb_TPATNT     ,  {865,  7310}},
   {EVb_TPAT2      ,  {865,  7219}},
   {EVb_TPAT2A     ,  {865,  7335}},
   {EVb_FARMNT     ,  {865,  7313}},
   {EVb_FARM500    ,  {865,  7446}},
   {EVb_CBIFNT     ,  {865,  7305}},
   {EVb_CBIFGL2    ,  {865,  7478}},
   {EVb_DWBFNT     ,  {865,  7284}},
   {EVb_CBIFNT     ,  {865,  7305}},
   {EVb_TSINT      ,  {865,  7368}},
   {EVb_TSI500     ,  {865,  7445}},
   {EVb_TSI3       ,  {865,  7495}}, 
   {EVb_TLBD       ,  {865,  7419}},
   {EVb_TLBD2      ,  {865,  7477}},
   {EVb_TPATHF     ,  {865,  7335}},
   {EVb_FLMYDB     ,  {865,  7448}},
   {EVb_FLMYHF     ,  {865,  7410}},
   {EVb_DPROL      ,  {865,  7438}},
   {EVb_DPRO       ,  {865,  7461}},
   {EVb_DPROPL     ,  {865,  2393}},
   {EVb_HSDC       ,  {865,  7439}},
   {EVb_CTMUX      ,  {865,  7449}},
   {EVb_TRIGNT     ,  {865 , 7455}}, 
   {EVb_PECVX      ,  {865 , 7493}}, 
   {EVb_VXBUF      ,  {865 , 7482}}, 
   {EVb_FACB       ,  {865 , 7474}}, 
   {EVb_TMBD       ,  {865 , 7475}}, 
   {EVb_TMBD2      ,  {865 , 2330}}, 
   {EVb_TLBD3      ,  {865 , 7479}}, 
   {EVb_JPEC       ,  {865 , 3038}}, 
   {EVb_CPEC       ,  {865 , 3033}}, 
   {EVb_FAXB       ,  {865 , 3037}}, 
   {EVb_TMXB       ,  {865 , 3068}}, 
   {EVb_PECVX_GTO  ,  {865 , 3202}}, 
   {EVb_JPEC_GTO   ,  {865 , 3157}},
   {EVb_PECVX_GTO_PIN,{865 , 3136}},
   {EVb_JPEC_GTO_PIN, {865 , 3136}},   /* Same GTO_PIN_BOARD  used in both tester VX4 and VX5 */
   {EVb_GPCB       ,  {865 , 3262}},
   {EVb_PECFX      ,  {974 , 1008}},
   {EVb_PECFX2     ,  {974 , 1061}},
   {EVb_PECHS      ,  {974 , 1060}},
   {EVb_PECFXHV    ,  {974 , 1062}},
   {EVb_FACFX      ,  {974,  1009}}, 
   {EVb_FACFX      ,  {974,  1630}}, 
   {EVb_TMBDFX     ,  {974 , 1010}},  // crate 1,2,3
   {EVb_TMBDFX_TMBD2_REFCLK          , {974 , 1012}}, // crate 0  
   {EVb_TMBDFX_TMBD2_TMU             , {974 , 1011}}, // crate 1,2,3
   {EVb_TMBDFX_TMBD2_TMU_REFCLK      , {974 , 500}},  // crate 0
   {EVb_TMBDFX_TMBD3_TMP_REFCLK      , {974 , 1110}}, // crate 0
   {EVb_TMBDFX_TMBD3     ,             {974 , 1107}}, // crate 1,2,3
   {EVb_TMBDFX_TMBD3_REFCLK   ,        {974 , 1109}}, // crate 0
   {EVb_TMBDFX_TMBD3_TMP     ,         {974 , 1108}}, // crate 1,2,3

   {EVb_TMBDFX_RIDR1    , {956,  1010}},
   {EVb_TMBDFX_RIDR2    , {956,  1011}},
   {EVb_TMBDFX_RIDR3    , {956,  1012}},
   {EVb_TMBDFX_RIDR4    , {956,  1107}},
   {EVb_TMBDFX_RIDR5    , {956,  1012}},

   {EVb_LAST_BOARD , {0, 0}}
};

int32  evC_PartNumbersInfoSize = { (sizeof evC_PartNumbersInfo) / (sizeof(evC_PartNumbersInfo[0])) };

/* board part number variation vs hardware feature bits */

/* There are no hardware features in VX4 */
/* This code has been added to get away  */
/* with the compiler warning             */
const struct evC_hw_feature_vars evC_HWFeatureVarInfo[] = {
      {EVb_BD_NOT_INSTALLED ,   0,  0}   
};

int32  evC_HWFeatureVarInfoSize = { (sizeof evC_HWFeatureVarInfo) / (sizeof(evC_HWFeatureVarInfo[0])) };

EVX_DIGITAL_CRATE_TYPE evC_TesterType = EVX_VX4;  /* Digital Hardware Type */

#endif			/* if defined PHASE_EXEC_LIB || PHASE_EV_LIB */



#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) || defined(PHASE_BUILD_PREP) 

/* *****************************************************************************
   software port structure.
   ***************************************************************************** */

struct evS_software_port_struct_t evS_sw_ports[] = {
  { EVc_AM_PORT,	"AM" },
  { EVc_MM_PORT, 	"MM" },
  { EVc_SM_PORT, 	"SM" },
  { EVc_D100_PORT, 	"D100" },
  { EVc_D50_PORT, 	"D50" },
  { EVc_DNT_PORT, 	"DNT" },
  { EVc_NO_PORT, 	"NOTESTER" },
};

/* *****************************************************************************
   system type structure.
   ***************************************************************************** */
//Note: the SystemFile information is not used in the new process model - yux 11/25/2003
struct evS_system_type_struct_t evS_systems[] = {
{ 0 		, "Unknown"			, "MMP_reg_sim_master.init"	, "MMP_SystemFile"   , (evC_code_port_t)0		,	"???"	},
{ EVs_AM	, "Arraymaster"			, "AM_reg_sim_master.init"	, "AM_SystemFile"    , EVc_AM_PORT	,	"AM"	},
{ EVs_VM	, "Validmaster"			, "VM_reg_sim_master.init"	, "VM_SystemFile"    , EVc_AM_PORT	,	"VM"	},
{ EVs_VMP	, "Validmaster_Plus"		, "VMP_reg_sim_master.init"	, "VMP_SystemFile"   , EVc_MM_PORT	,	"VMP"	},
{ EVs_MM	, "Micromaster"			, "MM_reg_sim_master.init"	, "MM_SystemFile"    , EVc_MM_PORT	,	"MM"	},
{ EVs_MM2	, "Micromaster_II"		, "MM2_reg_sim_master.init"	, "MM2_SystemFile"   , EVc_MM_PORT	,	"MM2"	},
{ EVs_MMP	, "Micromaster_Plus"		, "MMP_reg_sim_master.init"	, "MMP_SystemFile"   , EVc_MM_PORT	,	"MMP"	},
{ EVs_DM	, "Deltamaster"			, "DM_reg_sim_master.init"	, "DM_SystemFile"    , EVc_MM_PORT	,	"DM"	},
{ EVs_MM2H	, "MicroMaster_IIH"		, "MM2H_reg_sim_master.init"	, "MM2H_SystemFile"  , EVc_MM_PORT	,	"MM2H"	},
{ EVs_SM	, "Synchromaster"		, "SM_reg_sim_master.init"	, "SM_SystemFile"    , EVc_SM_PORT	,	"SM"	},
{ EVs_SE	, "Validmaster_Plus_Series_E"	, "SE_reg_sim_master.init"	, "SE_SystemFile"    , EVc_MM_PORT	,	"SE"	},
{ EVs_D100	, "Delta_Series_100"		, "D100_reg_sim_master.init"	, "D100_SystemFile"  , EVc_D100_PORT	,	"D100"	},
{ EVs_D50	, "Delta_Series_50"		, "D50_reg_sim_master.init"	, "D50_SystemFile"   , EVc_D50_PORT	,	"D50"	},
{ EVs_DST	, "Delta_Series_ST"		, "DST_reg_sim_master.init"	, "DST_SystemFile"   , EVc_D50_PORT	,	"DST"	},
{ EVs_DET	, "Delta_Series_ET"		, "DET_reg_sim_master.init"	, "DET_SystemFile"   , EVc_D50_PORT	,	"DET"	},
{ EVs_D50C	, "Delta_Series_50C"		, "D50C_reg_sim_master.init"	, "D50C_SystemFile"  , EVc_D50_PORT	,	"D50C"	},
{ EVs_DSC	, "Delta_Series_SC"		, "DSC_reg_sim_master.init"	, "DSC_SystemFile"   , EVc_D50_PORT	,	"DSC"	},
{ EVs_DSTE	, "Delta_Series_STE"		, "DSTE_reg_sim_master.init"	, "DSTE_SystemFile"  , EVc_D50_PORT	,	"DSTE"	},
{ EVs_D50D	, "Delta_Series_50D"		, "D50D_reg_sim_master.init"	, "D50D_SystemFile"  , EVc_D50_PORT	,	"D50D"	},
{ EVs_FDS	, "Fusion_DS"           	, "FDS_reg_sim_master.init"	, "FDS_SystemFile"   , EVc_DNT_PORT	,	"FDS"	}, 
{ EVs_FHF       , "Fusion_HF"                   , "reg_sim_master.init"         , "SystemFile"       , EVc_DNT_PORT     ,       "FHF"   }, 
{ EVs_SYS_MAX	, "Unknown"			, "MMP_reg_sim_master.init"	, "MMP_SystemFile"   , (evC_code_port_t)0		,	"???"	}
};

#endif

