//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// rfp_local.cxx  --  
// 
//////////////////////////////////////////////////////////////////////


#include "rfp_std_lib_includes.h"
#include "include/tm_inventory_iudb.h"
#include "include/rfp_hw_regs.h"
#include "rfp_local.hxx"
#include "resbw_mode_tab.hxx"
#include "calfactor_type_tab.hxx"
#include "rfp_util.hxx"

PRIVATE FLOAT  meas_vect_freq_resp_gain( DOUBLE freq );

// The global lookup tables
CAL_INFO_TAB global_cal_infotab;

// The global inventory tracker
BOOL global_inventory_run;

// The gain component tables
RFP_GAIN_ENTRY    src_comp [NUM_SRC_GAIN_COMPONENTS];
RFP_GAIN_ENTRY    meas_comp[NUM_MEAS_GAIN_COMPONENTS];

// The path gain tables
RFP_GAIN_PATH     meas_subpath[NUM_MEAS_GAIN_SUBPATHS];
RFP_GAIN_PATH     if_subpath[NUM_IF_GAIN_SUBPATHS];
RFP_GAIN_PATH     meas_gain_path [NUM_RFP_MEASURE_PATHS];
RFP_GAIN_PATH     src_gain_path [NUM_RFP_SRC_PATHS];
RFP_GAIN_PATH     src_gain_twotone_path [NUM_RFP_SRC_TWOTONE_PATHS];
FLOAT             if_vect_gains [NUM_IF_GAIN_SUBPATHS];

// The lists of paths to consider for the various ranging modes.
RFP_SRC_PATH_LIST  *glbl_src_path_list;

// The generator tables
RF_GEN_MODEL_ENTRY global_rf_gen_tab[NUM_RF_GEN_MODELS];
RF_GEN_FAST_MODE_ENTRY sme_range_modes[RFP_NUM_RANGE_MODES];

// The table of first and last indices for each measure path
FIRST_LAST_ENTRY  meas_f_l_tab[RFP_NUM_ATTEN_PATH_MODES ]
                              [RFP_NUM_CONN_MEAS_OPTIONS]
                              [RFP_NUM_WBIF_OUTPUT_OPTS];

VOID init_gen_tables ( VOID )
    {
    // Sneak this in here.
    global_cal_infotab.init();

    // Not used at the moment
    sme_range_modes[RFP_STANDARD_MODE  ].init ( RFP_GEN_FIXED_MODE,       0.0, 157.0 );
    sme_range_modes[RFP_FAST_CW_ALC_ON ].init ( RFP_GEN_FIXED_MODE,      -3.0,  23.0 );
    sme_range_modes[RFP_FAST_CW_ALC_OFF].init ( RFP_GEN_FIXED_MODE,      -3.0,  23.0 );
    sme_range_modes[RFP_FAST_CW_IQ_ATT ].init ( RFP_GEN_ELECTRONIC_MODE, -3.0,  60.0 );
    sme_range_modes[RFP_FAST_IQ_MOD    ].init ( RFP_GEN_ELECTRONIC_MODE, -6.0,  60.0 );
    sme_range_modes[RFP_FAST_WB_AM     ].init ( RFP_GEN_ELECTRONIC_MODE, -3.0,  60.0 );
    
    global_rf_gen_tab[RF_GEN_SMHU  ].init ( sme_range_modes, NO , 4.32e+9, 100.0e+3, +19.0, -140.0, 500,  "!" );
    global_rf_gen_tab[RF_GEN_SME03 ].init ( sme_range_modes, NO , 3.00e+9,   5.0e+3, +13.0, -144.0, 500,  "!" );
    global_rf_gen_tab[RF_GEN_SMIQ  ].init ( sme_range_modes, YES, 3.30e+9, 300.0e+3, +13.0, -140.0, 500,  "!" );
    global_rf_gen_tab[RF_GEN_SME06 ].init ( sme_range_modes, NO , 6.00e+9,   5.0e+3, +13.0, -144.0, 500,  "!" );
    global_rf_gen_tab[RF_GEN_SMIQ06].init ( sme_range_modes, YES, 6.40e+9, 300.0e+3, +13.0, -140.0, 500,  "!" );
    global_rf_gen_tab[RF_GEN_ABSENT].init ( sme_range_modes, NO ,     0.0,      0.0,-140.0, -140.0,   0,  "\0");
    }

VOID init_global_gain_tables ( VOID )
    {
    // Initialize the measure path indices
    meas_f_l_tab[MODE_CW          ] [MEAS_SCALAR   ] [RFP_WBIF_OUTPUT      ].init ( FIRST_DIRECT_LOW_NOISE_WBIF_PATH  , LAST_DIRECT_LOW_NOISE_WBIF_PATH );
    meas_f_l_tab[MODE_CW          ] [MEAS_SCALAR   ] [RFP_ONBOARD_DIGITIZER].init ( FIRST_DIRECT_LOW_NOISE_PATH       , LAST_DIRECT_LOW_NOISE_PATH );
    meas_f_l_tab[MODE_CW          ] [MEAS_SCALAR   ] [RFP_WBIF_NEW_HW      ].init ( FIRST_DIRECT_LN_WBIF_PATH_NEW_HW  , LAST_DIRECT_LN_WBIF_PATH_NEW_HW );

    meas_f_l_tab[MODE_CW          ] [MEAS_INCIDENT ] [RFP_WBIF_OUTPUT      ].init ( FIRST_INCIDENT_LOW_NOISE_WBIF_PATH , LAST_INCIDENT_LOW_NOISE_WBIF_PATH );
    meas_f_l_tab[MODE_CW          ] [MEAS_INCIDENT ] [RFP_ONBOARD_DIGITIZER].init ( FIRST_INCIDENT_LOW_NOISE_PATH      , LAST_INCIDENT_LOW_NOISE_PATH );
    meas_f_l_tab[MODE_CW          ] [MEAS_INCIDENT ] [RFP_WBIF_NEW_HW      ].init ( FIRST_INCIDENT_LN_WBIF_PATH_NEW_HW , LAST_INCIDENT_LN_WBIF_PATH_NEW_HW );

    meas_f_l_tab[MODE_CW          ] [MEAS_REFLECTED] [RFP_WBIF_OUTPUT      ].init ( FIRST_REFLECTED_LOW_NOISE_WBIF_PATH , LAST_REFLECTED_LOW_NOISE_WBIF_PATH );
    meas_f_l_tab[MODE_CW          ] [MEAS_REFLECTED] [RFP_ONBOARD_DIGITIZER].init ( FIRST_REFLECTED_LOW_NOISE_PATH      , LAST_REFLECTED_LOW_NOISE_PATH );
    meas_f_l_tab[MODE_CW          ] [MEAS_REFLECTED] [RFP_WBIF_NEW_HW      ].init ( FIRST_REFLECTED_LN_WBIF_PATH_NEW_HW , LAST_REFLECTED_LN_WBIF_PATH_NEW_HW );
    
    meas_f_l_tab[MODE_LOW_INTERMOD] [MEAS_SCALAR   ] [RFP_WBIF_OUTPUT      ].init ( FIRST_DIRECT_LOW_DIST_WBIF_PATH   , LAST_DIRECT_LOW_DIST_WBIF_PATH  );
    meas_f_l_tab[MODE_LOW_INTERMOD] [MEAS_SCALAR   ] [RFP_ONBOARD_DIGITIZER].init ( FIRST_DIRECT_LOW_DIST_PATH        , LAST_DIRECT_LOW_DIST_PATH       );
    meas_f_l_tab[MODE_LOW_INTERMOD] [MEAS_SCALAR   ] [RFP_WBIF_NEW_HW      ].init ( FIRST_DIRECT_LD_WBIF_PATH_NEW_HW  , LAST_DIRECT_LD_WBIF_PATH_NEW_HW );

    meas_f_l_tab[MODE_LOW_INTERMOD] [MEAS_INCIDENT ] [RFP_WBIF_OUTPUT      ].init ( FIRST_INCIDENT_LOW_DIST_WBIF_PATH , LAST_INCIDENT_LOW_DIST_WBIF_PATH );
    meas_f_l_tab[MODE_LOW_INTERMOD] [MEAS_INCIDENT ] [RFP_ONBOARD_DIGITIZER].init ( FIRST_INCIDENT_LOW_DIST_PATH      , LAST_INCIDENT_LOW_DIST_PATH );
    meas_f_l_tab[MODE_LOW_INTERMOD] [MEAS_INCIDENT ] [RFP_WBIF_NEW_HW      ].init ( FIRST_INCIDENT_LD_WBIF_PATH_NEW_HW, LAST_INCIDENT_LD_WBIF_PATH_NEW_HW );

    meas_f_l_tab[MODE_LOW_INTERMOD] [MEAS_REFLECTED] [RFP_WBIF_OUTPUT      ].init ( FIRST_REFLECTED_LOW_DIST_WBIF_PATH , LAST_REFLECTED_LOW_DIST_WBIF_PATH );
    meas_f_l_tab[MODE_LOW_INTERMOD] [MEAS_REFLECTED] [RFP_ONBOARD_DIGITIZER].init ( FIRST_REFLECTED_LOW_DIST_PATH      , LAST_REFLECTED_LOW_DIST_PATH );
    meas_f_l_tab[MODE_LOW_INTERMOD] [MEAS_REFLECTED] [RFP_WBIF_NEW_HW      ].init ( FIRST_REFLECTED_LD_WBIF_PATH_NEW_HW, LAST_REFLECTED_LD_WBIF_PATH_NEW_HW );


    // Initialize the source gain components
    src_comp[PRE_RF_0_DB       ].init (   0.0,   0.0, MAX_1DB_COMPRESSION );
    src_comp[PRE_RF_NEG_20_DB  ].init ( -20.0, -20.0, MAX_1DB_COMPRESSION );
    src_comp[PRE_AUX_0_DB      ].init (   0.0,   0.0, MAX_1DB_COMPRESSION );
    src_comp[PRE_AUX_NEG_20_DB ].init ( -20.0, -20.0, MAX_1DB_COMPRESSION );
    src_comp[COMB_RF_0_DB      ].init (   0.0,   0.0, MAX_1DB_COMPRESSION );
    src_comp[COMB_AUX_0_DB     ].init (   0.0,   0.0, MAX_1DB_COMPRESSION );
    src_comp[COMB_NEG_06_DB    ].init (  -6.0,  -6.0, MAX_1DB_COMPRESSION );
    src_comp[POST_RF_POS_30_DB ].init ( +30.0, +30.0,               +30.0, RFP_PA_FREQ_LIM );
    src_comp[POST_RF_POS_17_DB ].init ( +20.0, +16.0,               +20.0 );
    src_comp[POST_RF_NEG_20_DB ].init ( -20.0, -20.0, MAX_1DB_COMPRESSION );
    src_comp[POST_AUX_POS_17_DB].init ( +20.0, +16.0,               +20.0 );
    src_comp[POST_AUX_NEG_20_DB].init ( -20.0, -20.0, MAX_1DB_COMPRESSION );
    src_comp[PORT_SRC_NEG_03DB ].init (  -3.0,  -3.0, MAX_1DB_COMPRESSION );

    // Initialize the 1 tone source paths
    src_gain_path[RF_THRU_THRU_PA    ].init_subpath ( RF_THRU_THRU_PA   , &src_comp[0], PRE_RF_0_DB      , COMB_RF_0_DB  , POST_RF_POS_30_DB , PORT_SRC_NEG_03DB );
    src_gain_path[RF_ATTN_THRU_PA    ].init_subpath ( RF_ATTN_THRU_PA   , &src_comp[0], PRE_RF_NEG_20_DB , COMB_RF_0_DB  , POST_RF_POS_30_DB , PORT_SRC_NEG_03DB );
    src_gain_path[RF_THRU_THRU_AMP   ].init_subpath ( RF_THRU_THRU_AMP  , &src_comp[0], PRE_RF_0_DB      , COMB_RF_0_DB  , POST_RF_POS_17_DB , PORT_SRC_NEG_03DB );
    src_gain_path[RF_ATTN_THRU_AMP   ].init_subpath ( RF_ATTN_THRU_AMP  , &src_comp[0], PRE_RF_NEG_20_DB , COMB_RF_0_DB  , POST_RF_POS_17_DB , PORT_SRC_NEG_03DB );
    src_gain_path[RF_THRU_THRU_ATTN  ].init_subpath ( RF_THRU_THRU_ATTN , &src_comp[0], PRE_RF_0_DB      , COMB_RF_0_DB  , POST_RF_NEG_20_DB , PORT_SRC_NEG_03DB );
    src_gain_path[RF_ATTN_THRU_ATTN  ].init_subpath ( RF_ATTN_THRU_ATTN , &src_comp[0], PRE_RF_NEG_20_DB , COMB_RF_0_DB  , POST_RF_NEG_20_DB , PORT_SRC_NEG_03DB );
    src_gain_path[AUX_THRU_THRU_AMP  ].init_subpath ( AUX_THRU_THRU_AMP , &src_comp[0], PRE_AUX_0_DB     , COMB_AUX_0_DB , POST_AUX_POS_17_DB, PORT_SRC_NEG_03DB );
    src_gain_path[AUX_ATTN_THRU_AMP  ].init_subpath ( AUX_ATTN_THRU_AMP , &src_comp[0], PRE_AUX_NEG_20_DB, COMB_AUX_0_DB , POST_AUX_POS_17_DB, PORT_SRC_NEG_03DB );
    src_gain_path[AUX_THRU_THRU_ATTN ].init_subpath ( AUX_THRU_THRU_ATTN, &src_comp[0], PRE_AUX_0_DB     , COMB_AUX_0_DB , POST_AUX_NEG_20_DB, PORT_SRC_NEG_03DB );
    src_gain_path[AUX_ATTN_THRU_ATTN ].init_subpath ( AUX_ATTN_THRU_ATTN, &src_comp[0], PRE_AUX_NEG_20_DB, COMB_AUX_0_DB , POST_AUX_NEG_20_DB, PORT_SRC_NEG_03DB );

    // Initialize the twotone source paths.  The post stage is all rf, not aux, because the combiner routs away from the aux post path
    src_gain_twotone_path[RF_THRU_COMB_PA    ].init_subpath ( RF_THRU_COMB_PA   , &src_comp[0], PRE_RF_0_DB      , COMB_NEG_06_DB, POST_RF_POS_30_DB, PORT_SRC_NEG_03DB );
    src_gain_twotone_path[RF_ATTN_COMB_PA    ].init_subpath ( RF_ATTN_COMB_PA   , &src_comp[0], PRE_RF_NEG_20_DB , COMB_NEG_06_DB, POST_RF_POS_30_DB, PORT_SRC_NEG_03DB );
    src_gain_twotone_path[RF_THRU_COMB_AMP   ].init_subpath ( RF_THRU_COMB_AMP  , &src_comp[0], PRE_RF_0_DB      , COMB_NEG_06_DB, POST_RF_POS_17_DB, PORT_SRC_NEG_03DB );
    src_gain_twotone_path[RF_ATTN_COMB_AMP   ].init_subpath ( RF_ATTN_COMB_AMP  , &src_comp[0], PRE_RF_NEG_20_DB , COMB_NEG_06_DB, POST_RF_POS_17_DB, PORT_SRC_NEG_03DB );
    src_gain_twotone_path[RF_THRU_COMB_ATTN  ].init_subpath ( RF_THRU_COMB_ATTN , &src_comp[0], PRE_RF_0_DB      , COMB_NEG_06_DB, POST_RF_NEG_20_DB, PORT_SRC_NEG_03DB );
    src_gain_twotone_path[RF_ATTN_COMB_ATTN  ].init_subpath ( RF_ATTN_COMB_ATTN , &src_comp[0], PRE_RF_NEG_20_DB , COMB_NEG_06_DB, POST_RF_NEG_20_DB, PORT_SRC_NEG_03DB );
    src_gain_twotone_path[AUX_THRU_COMB_PA   ].init_subpath ( AUX_THRU_COMB_PA  , &src_comp[0], PRE_AUX_0_DB     , COMB_NEG_06_DB, POST_RF_POS_30_DB, PORT_SRC_NEG_03DB );
    src_gain_twotone_path[AUX_ATTN_COMB_PA   ].init_subpath ( AUX_ATTN_COMB_PA  , &src_comp[0], PRE_AUX_NEG_20_DB, COMB_NEG_06_DB, POST_RF_POS_30_DB, PORT_SRC_NEG_03DB );
    src_gain_twotone_path[AUX_THRU_COMB_AMP  ].init_subpath ( AUX_THRU_COMB_AMP , &src_comp[0], PRE_AUX_0_DB     , COMB_NEG_06_DB, POST_RF_POS_17_DB, PORT_SRC_NEG_03DB );
    src_gain_twotone_path[AUX_ATTN_COMB_AMP  ].init_subpath ( AUX_ATTN_COMB_AMP , &src_comp[0], PRE_AUX_NEG_20_DB, COMB_NEG_06_DB, POST_RF_POS_17_DB, PORT_SRC_NEG_03DB );
    src_gain_twotone_path[AUX_THRU_COMB_ATTN ].init_subpath ( AUX_THRU_COMB_ATTN, &src_comp[0], PRE_AUX_0_DB     , COMB_NEG_06_DB, POST_RF_NEG_20_DB, PORT_SRC_NEG_03DB );
    src_gain_twotone_path[AUX_ATTN_COMB_ATTN ].init_subpath ( AUX_ATTN_COMB_ATTN, &src_comp[0], PRE_AUX_NEG_20_DB, COMB_NEG_06_DB, POST_RF_NEG_20_DB, PORT_SRC_NEG_03DB );

    //////////////////////////////////////////////////////////////////////////////////
    // Create and initialize the source path priority lists.  These lists control the order
    // in which paths are tried for acceptance.  The first path that works in the given
    // situation wins.  Please note the following:
    //     * In the onetone modes for rf, the last stage amp is used ahead of the
    //       PA because source intermodulation is not a problem.
    //     * In the onetone aux paths, there is no final stage PA
    //     * In fast mode, the point is to try to have many opportunities to stay
    //       within the 20dB band of the generator.  In standard mode, less
    //       attenuator hopping is desirable, hence, fewer paths.
    //     * In twotone operation, the PA is switched in earlier than the amp to avoid
    //       intermodulation effects.
    //     * In twotone operation, an additional requirement is that the last stage
    //       atten/amp/PA must be the same between the rf and aux paths.  This is done in
    //       the path selection algorithm.
    //     * In twotone standard mode, more choices are given for paths because
    //       it will give more chances for the last stage to agree without requiring the
    //       generator to output too high or the last stage to go into 1dB compression.
    //////////////////////////////////////////////////////////////////////////////////
    WORD CW_IQ_ATT_1t_rf [] = { 0, RF_ATTN_THRU_ATTN , RF_ATTN_THRU_AMP , RF_THRU_THRU_AMP , RF_THRU_THRU_PA      };
    WORD CW_IQ_ATT_1t_aux[] = { 0, AUX_ATTN_THRU_ATTN, AUX_ATTN_THRU_AMP, AUX_THRU_THRU_AMP                       };
    WORD CW_IQ_ATT_2t_rf [] = { 0, RF_ATTN_COMB_ATTN , RF_ATTN_COMB_AMP , RF_THRU_COMB_AMP , RF_THRU_COMB_PA      };
    WORD CW_IQ_ATT_2t_aux[] = { 0, AUX_ATTN_COMB_ATTN, AUX_ATTN_COMB_AMP, AUX_THRU_COMB_AMP, AUX_THRU_COMB_PA     };
    WORD STANDARD_1t_rf  [] = { 0, RF_THRU_THRU_ATTN , RF_THRU_THRU_AMP , RF_THRU_THRU_PA      };
    WORD STANDARD_1t_aux [] = { 0, AUX_THRU_THRU_ATTN, AUX_THRU_THRU_AMP                       };
    WORD STANDARD_2t_rf  [] = { 0, RF_THRU_COMB_ATTN , RF_THRU_COMB_PA  , RF_THRU_COMB_AMP     };
    WORD STANDARD_2t_aux [] = { 0, AUX_THRU_COMB_ATTN, AUX_THRU_COMB_PA , AUX_THRU_COMB_AMP    };

    // Fill in the sizes of the arrays into the first array element.
    CW_IQ_ATT_1t_rf [0] = (sizeof ( CW_IQ_ATT_1t_rf  ) / sizeof ( CW_IQ_ATT_1t_rf [0] )) - 1;
    CW_IQ_ATT_1t_aux[0] = (sizeof ( CW_IQ_ATT_1t_aux ) / sizeof ( CW_IQ_ATT_1t_aux[0] )) - 1;
    CW_IQ_ATT_2t_rf [0] = (sizeof ( CW_IQ_ATT_2t_rf  ) / sizeof ( CW_IQ_ATT_2t_rf [0] )) - 1;
    CW_IQ_ATT_2t_aux[0] = (sizeof ( CW_IQ_ATT_2t_aux ) / sizeof ( CW_IQ_ATT_2t_aux[0] )) - 1;
    STANDARD_1t_rf  [0] = (sizeof ( STANDARD_1t_rf   ) / sizeof ( STANDARD_1t_rf [0]  )) - 1;
    STANDARD_1t_aux [0] = (sizeof ( STANDARD_1t_aux  ) / sizeof ( STANDARD_1t_aux[0]  )) - 1;
    STANDARD_2t_rf  [0] = (sizeof ( STANDARD_2t_rf   ) / sizeof ( STANDARD_2t_rf [0]  )) - 1;
    STANDARD_2t_aux [0] = (sizeof ( STANDARD_2t_aux  ) / sizeof ( STANDARD_2t_aux[0]  )) - 1;
    
    glbl_src_path_list = new RFP_SRC_PATH_LIST;
    glbl_src_path_list->add ( RFP_STANDARD_MODE   , RFP_ONETONE , TYPE_RF_GEN   , STANDARD_1t_rf   );
    glbl_src_path_list->add ( RFP_STANDARD_MODE   , RFP_ONETONE , TYPE_AUX_GEN  , STANDARD_1t_aux  );
    glbl_src_path_list->add ( RFP_STANDARD_MODE   , RFP_TWOTONE , TYPE_RF_GEN   , STANDARD_2t_rf   );
    glbl_src_path_list->add ( RFP_STANDARD_MODE   , RFP_TWOTONE , TYPE_AUX_GEN  , STANDARD_2t_aux  );
    glbl_src_path_list->add ( RFP_FAST_CW_IQ_ATT  , RFP_ONETONE , TYPE_RF_GEN   , CW_IQ_ATT_1t_rf  );
    glbl_src_path_list->add ( RFP_FAST_CW_IQ_ATT  , RFP_ONETONE , TYPE_AUX_GEN  , CW_IQ_ATT_1t_aux );
    glbl_src_path_list->add ( RFP_FAST_CW_IQ_ATT  , RFP_TWOTONE , TYPE_RF_GEN   , CW_IQ_ATT_2t_rf  );
    glbl_src_path_list->add ( RFP_FAST_CW_IQ_ATT  , RFP_TWOTONE , TYPE_AUX_GEN  , CW_IQ_ATT_2t_aux );

    // Initialize the measure components
    // Port Module grouped components         
    meas_comp[PORT_DIRECT_ATT_NEG_26DB   ].init ( -26.0, -26.0, MAX_1DB_COMPRESSION );
    meas_comp[PORT_DIRECT_THRU_NEG_6DB   ].init ( -06.0, -06.0, MAX_1DB_COMPRESSION );
    meas_comp[PORT_DIRECT_AMP_POS_26DB   ].init ( +26.0, +26.0, MAX_1DB_COMPRESSION );
    meas_comp[PORT_INC_ATT_AMP_POS_8DB   ].init ( +08.0, +08.0, MAX_1DB_COMPRESSION );
    meas_comp[PORT_INC_ATT_THRU_NEG_10DB ].init ( -10.0, -10.0, MAX_1DB_COMPRESSION );
    meas_comp[PORT_REFL_ATT_AMP_POS_8DB  ].init ( +08.0, +08.0, MAX_1DB_COMPRESSION );
    meas_comp[PORT_REFL_ATT_THRU_NEG_10DB].init ( -10.0, -10.0, MAX_1DB_COMPRESSION );
                                         
    // Source Module Grouped Components  
    meas_comp[MEAS_ATT_NEG_23DB          ].init ( -23.0, -23.0, MAX_1DB_COMPRESSION );
    meas_comp[MEAS_THRU_NEG_3DB          ].init ( -03.0, -03.0, MAX_1DB_COMPRESSION );
    meas_comp[MEAS_AMP_POS_15DB          ].init ( +15.0, +15.0, MAX_1DB_COMPRESSION );
                                         
    // IF A3/A11 Components                  
    meas_comp[IF_A3_0DB                  ].init (   0.0,   0.0, MAX_1DB_COMPRESSION );
    meas_comp[IF_A3_POS_24DB             ].init ( +24.0, +24.0, MAX_1DB_COMPRESSION );
    meas_comp[IF_A11_0DB                 ].init (   0.0,   0.0, MAX_1DB_COMPRESSION );
    meas_comp[IF_A11_POS_18DB            ].init ( +18.0, +18.0, MAX_1DB_COMPRESSION );

    // IF A2/A9 Components
    meas_comp[IF_A2_0DB                  ].init (   0.0,   0.0, MAX_1DB_COMPRESSION );
    meas_comp[IF_A2_POS_18DB             ].init ( +18.0, +18.0, MAX_1DB_COMPRESSION );
    meas_comp[IF_A9_POS_6DB              ].init ( +06.0, +06.0, MAX_1DB_COMPRESSION );
    meas_comp[IF_A9_POS_18DB             ].init ( +18.0, +18.0, MAX_1DB_COMPRESSION );

    // IF PGA Components                 
    meas_comp[IF_PGA_MULTIPLY_1          ].init (   0.0,   0.0, MAX_1DB_COMPRESSION );
    meas_comp[IF_PGA_MULTIPLY_2          ].init ( +06.0, +06.0, MAX_1DB_COMPRESSION );
    meas_comp[IF_PGA_MULTIPLY_4          ].init ( +12.0, +12.0, MAX_1DB_COMPRESSION );
    meas_comp[IF_PGA_MULTIPLY_8          ].init ( +18.0, +18.0, MAX_1DB_COMPRESSION );
                                         
    // LO components                       
    meas_comp[LO_THRU_POS_8DB            ].init ( +08.0, +08.0, MAX_1DB_COMPRESSION );
    meas_comp[LO_INTEG2_POS_8DB          ].init ( +08.0, +08.0, MAX_1DB_COMPRESSION );

    ////////////////////////////////////////////////////////////////////////////////////////////////////
    //    SIMPLE MEASURE SUBPATHS
    ////////////////////////////////////////////////////////////////////////////////////////////////////
    // MEASURE subpaths.  Note, these should be aligned with the RFP_MEAS_COMPONENT_INDICES indices for stages 1 & 2
    meas_subpath[SCAL_ATTN_ATTN].init_subpath ( SCAL_ATTN_ATTN, &meas_comp[0],  PORT_DIRECT_ATT_NEG_26DB, MEAS_ATT_NEG_23DB); 
    meas_subpath[SCAL_ATTN_THRU].init_subpath ( SCAL_ATTN_THRU, &meas_comp[0],  PORT_DIRECT_ATT_NEG_26DB, MEAS_THRU_NEG_3DB); 
    meas_subpath[SCAL_ATTN_GAIN].init_subpath ( SCAL_ATTN_GAIN, &meas_comp[0],  PORT_DIRECT_ATT_NEG_26DB, MEAS_AMP_POS_15DB); 
    meas_subpath[SCAL_THRU_ATTN].init_subpath ( SCAL_THRU_ATTN, &meas_comp[0],  PORT_DIRECT_THRU_NEG_6DB, MEAS_ATT_NEG_23DB); 
    meas_subpath[SCAL_THRU_THRU].init_subpath ( SCAL_THRU_THRU, &meas_comp[0],  PORT_DIRECT_THRU_NEG_6DB, MEAS_THRU_NEG_3DB); 
    meas_subpath[SCAL_THRU_GAIN].init_subpath ( SCAL_THRU_GAIN, &meas_comp[0],  PORT_DIRECT_THRU_NEG_6DB, MEAS_AMP_POS_15DB); 
    meas_subpath[SCAL_GAIN_ATTN].init_subpath ( SCAL_GAIN_ATTN, &meas_comp[0],  PORT_DIRECT_AMP_POS_26DB, MEAS_ATT_NEG_23DB); 
    meas_subpath[SCAL_GAIN_THRU].init_subpath ( SCAL_GAIN_THRU, &meas_comp[0],  PORT_DIRECT_AMP_POS_26DB, MEAS_THRU_NEG_3DB); 
    meas_subpath[SCAL_GAIN_GAIN].init_subpath ( SCAL_GAIN_GAIN, &meas_comp[0],  PORT_DIRECT_AMP_POS_26DB, MEAS_AMP_POS_15DB); 
                                                                             
    meas_subpath[INCI_THRU_ATTN].init_subpath ( INCI_THRU_ATTN, &meas_comp[0],  PORT_INC_ATT_THRU_NEG_10DB, MEAS_ATT_NEG_23DB); 
    meas_subpath[INCI_THRU_THRU].init_subpath ( INCI_THRU_THRU, &meas_comp[0],  PORT_INC_ATT_THRU_NEG_10DB, MEAS_THRU_NEG_3DB); 
    meas_subpath[INCI_THRU_GAIN].init_subpath ( INCI_THRU_GAIN, &meas_comp[0],  PORT_INC_ATT_THRU_NEG_10DB, MEAS_AMP_POS_15DB); 
    meas_subpath[INCI_GAIN_ATTN].init_subpath ( INCI_GAIN_ATTN, &meas_comp[0],  PORT_INC_ATT_AMP_POS_8DB,   MEAS_ATT_NEG_23DB); 
    meas_subpath[INCI_GAIN_THRU].init_subpath ( INCI_GAIN_THRU, &meas_comp[0],  PORT_INC_ATT_AMP_POS_8DB,   MEAS_THRU_NEG_3DB); 
    meas_subpath[INCI_GAIN_GAIN].init_subpath ( INCI_GAIN_GAIN, &meas_comp[0],  PORT_INC_ATT_AMP_POS_8DB,   MEAS_AMP_POS_15DB); 
                                                                             
    meas_subpath[REFL_THRU_ATTN].init_subpath ( REFL_THRU_ATTN, &meas_comp[0],  PORT_REFL_ATT_THRU_NEG_10DB, MEAS_ATT_NEG_23DB); 
    meas_subpath[REFL_THRU_THRU].init_subpath ( REFL_THRU_THRU, &meas_comp[0],  PORT_REFL_ATT_THRU_NEG_10DB, MEAS_THRU_NEG_3DB); 
    meas_subpath[REFL_THRU_GAIN].init_subpath ( REFL_THRU_GAIN, &meas_comp[0],  PORT_REFL_ATT_THRU_NEG_10DB, MEAS_AMP_POS_15DB); 
    meas_subpath[REFL_GAIN_ATTN].init_subpath ( REFL_GAIN_ATTN, &meas_comp[0],  PORT_REFL_ATT_AMP_POS_8DB,   MEAS_ATT_NEG_23DB); 
    meas_subpath[REFL_GAIN_THRU].init_subpath ( REFL_GAIN_THRU, &meas_comp[0],  PORT_REFL_ATT_AMP_POS_8DB,   MEAS_THRU_NEG_3DB); 
    meas_subpath[REFL_GAIN_GAIN].init_subpath ( REFL_GAIN_GAIN, &meas_comp[0],  PORT_REFL_ATT_AMP_POS_8DB,   MEAS_AMP_POS_15DB); 
                                                               
    // IF MEASURE subpaths. Note, these should be aligned with the RFP_MEAS_COMPONENT_INDICES indices for stages 3 - 5
    if_subpath[IF_A2HI_A3HI_x1].init_subpath ( IF_A2HI_A3HI_x1, &meas_comp[0], IF_A2_POS_18DB, IF_A3_POS_24DB, IF_PGA_MULTIPLY_1);
    if_subpath[IF_A2HI_A3HI_x2].init_subpath ( IF_A2HI_A3HI_x2, &meas_comp[0], IF_A2_POS_18DB, IF_A3_POS_24DB, IF_PGA_MULTIPLY_2);
    if_subpath[IF_A2HI_A3HI_x4].init_subpath ( IF_A2HI_A3HI_x4, &meas_comp[0], IF_A2_POS_18DB, IF_A3_POS_24DB, IF_PGA_MULTIPLY_4);
    if_subpath[IF_A2HI_A3HI_x8].init_subpath ( IF_A2HI_A3HI_x8, &meas_comp[0], IF_A2_POS_18DB, IF_A3_POS_24DB, IF_PGA_MULTIPLY_8);
    if_subpath[IF_A2HI_A3LO_x1].init_subpath ( IF_A2HI_A3LO_x1, &meas_comp[0], IF_A2_POS_18DB, IF_A3_0DB     , IF_PGA_MULTIPLY_1);
    if_subpath[IF_A2HI_A3LO_x2].init_subpath ( IF_A2HI_A3LO_x2, &meas_comp[0], IF_A2_POS_18DB, IF_A3_0DB     , IF_PGA_MULTIPLY_2);
    if_subpath[IF_A2HI_A3LO_x4].init_subpath ( IF_A2HI_A3LO_x4, &meas_comp[0], IF_A2_POS_18DB, IF_A3_0DB     , IF_PGA_MULTIPLY_4);
    if_subpath[IF_A2HI_A3LO_x8].init_subpath ( IF_A2HI_A3LO_x8, &meas_comp[0], IF_A2_POS_18DB, IF_A3_0DB     , IF_PGA_MULTIPLY_8);
    if_subpath[IF_A2LO_A3HI_x1].init_subpath ( IF_A2LO_A3HI_x1, &meas_comp[0], IF_A2_0DB     , IF_A3_POS_24DB, IF_PGA_MULTIPLY_1);
    if_subpath[IF_A2LO_A3HI_x2].init_subpath ( IF_A2LO_A3HI_x2, &meas_comp[0], IF_A2_0DB     , IF_A3_POS_24DB, IF_PGA_MULTIPLY_2);
    if_subpath[IF_A2LO_A3HI_x4].init_subpath ( IF_A2LO_A3HI_x4, &meas_comp[0], IF_A2_0DB     , IF_A3_POS_24DB, IF_PGA_MULTIPLY_4);
    if_subpath[IF_A2LO_A3HI_x8].init_subpath ( IF_A2LO_A3HI_x8, &meas_comp[0], IF_A2_0DB     , IF_A3_POS_24DB, IF_PGA_MULTIPLY_8);
    if_subpath[IF_A2LO_A3LO_x1].init_subpath ( IF_A2LO_A3LO_x1, &meas_comp[0], IF_A2_0DB     , IF_A3_0DB     , IF_PGA_MULTIPLY_1);
    if_subpath[IF_A2LO_A3LO_x2].init_subpath ( IF_A2LO_A3LO_x2, &meas_comp[0], IF_A2_0DB     , IF_A3_0DB     , IF_PGA_MULTIPLY_2);
    if_subpath[IF_A2LO_A3LO_x4].init_subpath ( IF_A2LO_A3LO_x4, &meas_comp[0], IF_A2_0DB     , IF_A3_0DB     , IF_PGA_MULTIPLY_4);
    if_subpath[IF_A2LO_A3LO_x8].init_subpath ( IF_A2LO_A3LO_x8, &meas_comp[0], IF_A2_0DB     , IF_A3_0DB     , IF_PGA_MULTIPLY_8);
    
    // WBIF Measure subpaths
    if_subpath[WBIF_A9HI].init_subpath ( WBIF_A9HI, &meas_comp[0], IF_A9_POS_18DB );
    if_subpath[WBIF_A9LO].init_subpath ( WBIF_A9LO, &meas_comp[0], IF_A9_POS_6DB  );

    if_subpath[WBIF_A11HI_A9HI].init_subpath ( WBIF_A11HI_A9HI, &meas_comp[0], IF_A9_POS_18DB, IF_A11_POS_18DB);
    if_subpath[WBIF_A11HI_A9LO].init_subpath ( WBIF_A11HI_A9LO, &meas_comp[0], IF_A9_POS_6DB , IF_A11_POS_18DB);
    if_subpath[WBIF_A11LO_A9HI].init_subpath ( WBIF_A11LO_A9HI, &meas_comp[0], IF_A9_POS_18DB, IF_A11_0DB);
    if_subpath[WBIF_A11LO_A9LO].init_subpath ( WBIF_A11LO_A9LO, &meas_comp[0], IF_A9_POS_6DB , IF_A11_0DB);


    ////////////////////////////////////////////////////////////////////////////////////////////////////
    //    COMPOUND MEASURE PATHS
    ////////////////////////////////////////////////////////////////////////////////////////////////////
    // IF MEASURE paths Note, these should be aligned with the
    // RFP_MEAS_SUBPATH_INDICES indices for stages 1 & 2.
    // Note that a value of -999 means it is not used in the ranging
    //                                                                             TH MODULE
    //                                                                            3.3GHz  6.4GHz
    meas_gain_path[DIR_LN_ATTN_ATTN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[DIR_LN_ATTN_ATTN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[DIR_LN_ATTN_ATTN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0], +36.0,  +36.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[DIR_LN_ATTN_ATTN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[DIR_LN_ATTN_ATTN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[DIR_LN_ATTN_ATTN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[DIR_LN_ATTN_ATTN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[DIR_LN_ATTN_ATTN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                            
    meas_gain_path[DIR_LN_ATTN_THRU_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], +30.0,  +30.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[DIR_LN_ATTN_THRU_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0], +24.0,  +24.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[DIR_LN_ATTN_THRU_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0], +18.0,  +18.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[DIR_LN_ATTN_THRU_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[DIR_LN_ATTN_THRU_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[DIR_LN_ATTN_THRU_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[DIR_LN_ATTN_THRU_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[DIR_LN_ATTN_THRU_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                            
    meas_gain_path[DIR_LN_ATTN_GAIN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], +12.0,  +12.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[DIR_LN_ATTN_GAIN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0], +06.0,  +06.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[DIR_LN_ATTN_GAIN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0], +00.0,  +00.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[DIR_LN_ATTN_GAIN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[DIR_LN_ATTN_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[DIR_LN_ATTN_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[DIR_LN_ATTN_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[DIR_LN_ATTN_GAIN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                            
    meas_gain_path[DIR_LN_THRU_GAIN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], -06.0,  -06.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[DIR_LN_THRU_GAIN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0], -12.0,  -12.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[DIR_LN_THRU_GAIN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0], -18.0,  -18.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[DIR_LN_THRU_GAIN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[DIR_LN_THRU_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[DIR_LN_THRU_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[DIR_LN_THRU_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[DIR_LN_THRU_GAIN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                            
    meas_gain_path[DIR_LN_GAIN_THRU_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], -24.0,  -24.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[DIR_LN_GAIN_THRU_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0], -30.0,  -30.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[DIR_LN_GAIN_THRU_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0], -36.0,  -36.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[DIR_LN_GAIN_THRU_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[DIR_LN_GAIN_THRU_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[DIR_LN_GAIN_THRU_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[DIR_LN_GAIN_THRU_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[DIR_LN_GAIN_THRU_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                            
    meas_gain_path[DIR_LN_GAIN_GAIN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], -42.0,  -42.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[DIR_LN_GAIN_GAIN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0], -48.0,  -48.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[DIR_LN_GAIN_GAIN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0], -54.0,  -54.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[DIR_LN_GAIN_GAIN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0], -60.0,  -60.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[DIR_LN_GAIN_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0], -66.0,  -66.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[DIR_LN_GAIN_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0], -72.0,  -72.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[DIR_LN_GAIN_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0], -78.0,  -78.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[DIR_LN_GAIN_GAIN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0], -84.0,  -84.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                            
                                                                                                                            
    // Low distortion direct paths                                                                                          
    meas_gain_path[DIR_LD_ATTN_ATTN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0], +36.0,  +36.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[DIR_LD_ATTN_ATTN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0], +30.0,  +30.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3LO_x8] );
                                                                                                                            
    meas_gain_path[DIR_LD_ATTN_ATTN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0], +24.0,  +24.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[DIR_LD_ATTN_ATTN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0], +18.0,  +18.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[DIR_LD_ATTN_ATTN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0], +12.0,  +12.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[IF_A2HI_A3HI_x4] );
                                                                                                                            
    meas_gain_path[DIR_LD_ATTN_THRU_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0], +06.0,  +06.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[DIR_LD_ATTN_THRU_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0], +00.0,  +00.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[DIR_LD_ATTN_THRU_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0], -06.0,  -06.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[IF_A2HI_A3HI_x4] );
                                                                                                                            
    meas_gain_path[DIR_LD_ATTN_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0], -12.0,  -12.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[DIR_LD_ATTN_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0], -18.0,  -18.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[DIR_LD_ATTN_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0], -24.0,  -24.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
                                                                                                                            
    meas_gain_path[DIR_LD_THRU_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0], -30.0,  -30.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[DIR_LD_THRU_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0], -36.0,  -36.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[DIR_LD_THRU_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0], -42.0,  -42.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
                                                                                                                            
    meas_gain_path[DIR_LD_GAIN_THRU_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0], -48.0,  -48.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[DIR_LD_GAIN_THRU_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0], -54.0,  -54.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[DIR_LD_GAIN_THRU_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0], -60.0,  -60.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[IF_A2HI_A3HI_x4] );
                                                                                                                            
    meas_gain_path[DIR_LD_GAIN_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0], -66.0,  -66.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[DIR_LD_GAIN_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0], -72.0,  -72.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[DIR_LD_GAIN_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0], -78.0,  -78.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[DIR_LD_GAIN_GAIN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0], -84.0,  -84.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                  
    // WBIF MEASURE direct low noise paths                                                                  
    meas_gain_path[DIR_LN_WBIF_ATTN_ATTN_A9HI   ].init_multi_path ( &meas_comp[0], +36.0,  +36.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[WBIF_A9HI] );
                                                                                                                               
    meas_gain_path[DIR_LN_WBIF_ATTN_THRU_A9LO   ].init_multi_path ( &meas_comp[0], +30.0,  +30.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[WBIF_A9LO] );
    meas_gain_path[DIR_LN_WBIF_ATTN_THRU_A9HI   ].init_multi_path ( &meas_comp[0], +18.0,  +18.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[WBIF_A9HI] );
                                                                                                                               
    meas_gain_path[DIR_LN_WBIF_ATTN_GAIN_A9LO   ].init_multi_path ( &meas_comp[0], +12.0,  +12.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[DIR_LN_WBIF_ATTN_GAIN_A9HI   ].init_multi_path ( &meas_comp[0], +00.0,  +00.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[WBIF_A9HI] );
                                                                                                                               
    meas_gain_path[DIR_LN_WBIF_THRU_GAIN_A9LO   ].init_multi_path ( &meas_comp[0], -06.0,  -06.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[DIR_LN_WBIF_THRU_GAIN_A9HI   ].init_multi_path ( &meas_comp[0], -18.0,  -18.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[WBIF_A9HI] );
                                                                                                                               
    meas_gain_path[DIR_LN_WBIF_GAIN_THRU_A9LO   ].init_multi_path ( &meas_comp[0], -24.0,  -24.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[WBIF_A9LO] );
    meas_gain_path[DIR_LN_WBIF_GAIN_THRU_A9HI   ].init_multi_path ( &meas_comp[0], -36.0,  -36.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[WBIF_A9HI] );
                                                                                                                               
    meas_gain_path[DIR_LN_WBIF_GAIN_GAIN_A9LO   ].init_multi_path ( &meas_comp[0], -42.0,  -42.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[DIR_LN_WBIF_GAIN_GAIN_A9HI   ].init_multi_path ( &meas_comp[0], -54.0,  -54.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[WBIF_A9HI] );
                                                                                                  
    // WBIF MEASURE direct low distortion paths                                                                  
    meas_gain_path[DIR_LD_WBIF_ATTN_ATTN_A9LO   ].init_multi_path ( &meas_comp[0], +30.0,  +30.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[DIR_LD_WBIF_ATTN_ATTN_A9HI   ].init_multi_path ( &meas_comp[0], +21.0,  +21.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[WBIF_A9HI] );
                                                                                                 
    meas_gain_path[DIR_LD_WBIF_ATTN_THRU_A9LO   ].init_multi_path ( &meas_comp[0], +12.0,  +12.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[WBIF_A9LO] );
    meas_gain_path[DIR_LD_WBIF_ATTN_THRU_A9HI   ].init_multi_path ( &meas_comp[0],  +3.0,   +3.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[WBIF_A9HI] );
                                                                                                 
    meas_gain_path[DIR_LD_WBIF_ATTN_GAIN_A9LO   ].init_multi_path ( &meas_comp[0],  -6.0,   -6.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[DIR_LD_WBIF_ATTN_GAIN_A9HI   ].init_multi_path ( &meas_comp[0], -15.0,  -15.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[WBIF_A9HI] );
                                                                                                 
    meas_gain_path[DIR_LD_WBIF_THRU_GAIN_A9LO   ].init_multi_path ( &meas_comp[0], -24.0,  -24.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[DIR_LD_WBIF_THRU_GAIN_A9HI   ].init_multi_path ( &meas_comp[0], -33.0,  -33.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[WBIF_A9HI] );
                                                                                                 
    meas_gain_path[DIR_LD_WBIF_GAIN_THRU_A9LO   ].init_multi_path ( &meas_comp[0], -42.0,  -42.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[WBIF_A9LO] );
    meas_gain_path[DIR_LD_WBIF_GAIN_THRU_A9HI   ].init_multi_path ( &meas_comp[0], -51.0,  -51.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[WBIF_A9HI] );
                                                                                                 
    meas_gain_path[DIR_LD_WBIF_GAIN_GAIN_A9LO   ].init_multi_path ( &meas_comp[0], -60.0,  -60.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[DIR_LD_WBIF_GAIN_GAIN_A9HI   ].init_multi_path ( &meas_comp[0], -69.0,  -69.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[WBIF_A9HI] );
                                                                                                  
    // MEASURE incident  low noise paths.  The switching gains were adjusted                      
    // downward by 10dB from Manfreds spec because the initial estimates were                     
    // 7dB too low and we have 3dB for a safety buffer.  These paths are freq-                    
    // dependent, so only the rfpath is chosen.  The ifpath is chosen separately.                 
    meas_gain_path[INC_LN_THRU_ATTN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], +26.0,  +36.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[INC_LN_THRU_ATTN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[INC_LN_THRU_ATTN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[INC_LN_THRU_ATTN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[INC_LN_THRU_ATTN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[INC_LN_THRU_ATTN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[INC_LN_THRU_ATTN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[INC_LN_THRU_ATTN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                                                            
    meas_gain_path[INC_LN_THRU_THRU_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0],  +8.0,  +18.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[INC_LN_THRU_THRU_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[INC_LN_THRU_THRU_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[INC_LN_THRU_THRU_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[INC_LN_THRU_THRU_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[INC_LN_THRU_THRU_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[INC_LN_THRU_THRU_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[INC_LN_THRU_THRU_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                                                            
    meas_gain_path[INC_LN_THRU_GAIN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], -10.0,    0.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[INC_LN_THRU_GAIN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[INC_LN_THRU_GAIN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[INC_LN_THRU_GAIN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[INC_LN_THRU_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[INC_LN_THRU_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[INC_LN_THRU_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[INC_LN_THRU_GAIN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                                                            
    meas_gain_path[INC_LN_GAIN_GAIN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], -28.0,  -18.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[INC_LN_GAIN_GAIN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[INC_LN_GAIN_GAIN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[INC_LN_GAIN_GAIN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[INC_LN_GAIN_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[INC_LN_GAIN_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[INC_LN_GAIN_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[INC_LN_GAIN_GAIN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                  
    // MEASURE reflected low noise paths  The switching gains were adjusted                       
    // downward by 10dB from Manfreds spec because the initial estimates were                     
    // 7dB too low and we have 3dB for a safety buffer. These paths are frequency                 
    // dependent, so only the rfpath is chosen.  The ifpath is chosen separately.                 
    meas_gain_path[REF_LN_THRU_ATTN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], +26.0,  +36.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[REF_LN_THRU_ATTN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[REF_LN_THRU_ATTN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[REF_LN_THRU_ATTN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[REF_LN_THRU_ATTN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[REF_LN_THRU_ATTN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[REF_LN_THRU_ATTN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[REF_LN_THRU_ATTN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                                                            
    meas_gain_path[REF_LN_THRU_THRU_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0],  +8.0,  +18.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[REF_LN_THRU_THRU_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[REF_LN_THRU_THRU_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[REF_LN_THRU_THRU_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[REF_LN_THRU_THRU_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[REF_LN_THRU_THRU_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[REF_LN_THRU_THRU_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[REF_LN_THRU_THRU_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                                                            
    meas_gain_path[REF_LN_THRU_GAIN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], -10.0,    0.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[REF_LN_THRU_GAIN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[REF_LN_THRU_GAIN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[REF_LN_THRU_GAIN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[REF_LN_THRU_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[REF_LN_THRU_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[REF_LN_THRU_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[REF_LN_THRU_GAIN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                                                            
    meas_gain_path[REF_LN_GAIN_GAIN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], -28.0,  -18.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[REF_LN_GAIN_GAIN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[REF_LN_GAIN_GAIN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[REF_LN_GAIN_GAIN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[REF_LN_GAIN_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[REF_LN_GAIN_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[REF_LN_GAIN_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[REF_LN_GAIN_GAIN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                  
    // MEASURE incident  low distortion paths.  These paths were derived from                     
    // the low-noise paths.  Only the max-level is adjusted downward by 16dB.  This will  s will  
    // increase the gain in the rear of the path.  These paths are frequency                      
    // dependent, so only the rfpath is chosen.  The ifpath is chosen separately.                 
    meas_gain_path[INC_LD_THRU_ATTN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], +26.0,  +36.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[INC_LD_THRU_ATTN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[INC_LD_THRU_ATTN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[INC_LD_THRU_ATTN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[INC_LD_THRU_ATTN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[INC_LD_THRU_ATTN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[INC_LD_THRU_ATTN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[INC_LD_THRU_ATTN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                                                            
    meas_gain_path[INC_LD_THRU_THRU_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0],  -8.0,   +2.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[INC_LD_THRU_THRU_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[INC_LD_THRU_THRU_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[INC_LD_THRU_THRU_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[INC_LD_THRU_THRU_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[INC_LD_THRU_THRU_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[INC_LD_THRU_THRU_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[INC_LD_THRU_THRU_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                                                            
    meas_gain_path[INC_LD_THRU_GAIN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], -26.0,  -16.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[INC_LD_THRU_GAIN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[INC_LD_THRU_GAIN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[INC_LD_THRU_GAIN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[INC_LD_THRU_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[INC_LD_THRU_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[INC_LD_THRU_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[INC_LD_THRU_GAIN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                                                            
    meas_gain_path[INC_LD_GAIN_GAIN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], -44.0,  -34.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[INC_LD_GAIN_GAIN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[INC_LD_GAIN_GAIN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[INC_LD_GAIN_GAIN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[INC_LD_GAIN_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[INC_LD_GAIN_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[INC_LD_GAIN_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[INC_LD_GAIN_GAIN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                  
    // MEASURE reflected low distortion paths.  These paths were derived from                     
    // the low-noise paths.  Only the max-level is adjusted downward by 16dB.  This will
    // increase the gain in the rear of the path.   These paths are frequency                     
    // dependent, so only the rfpath is chosen.  The ifpath is chosen separately.                 
    meas_gain_path[REF_LD_THRU_ATTN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], +26.0,  +36.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[REF_LD_THRU_ATTN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[REF_LD_THRU_ATTN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[REF_LD_THRU_ATTN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[REF_LD_THRU_ATTN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[REF_LD_THRU_ATTN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[REF_LD_THRU_ATTN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[REF_LD_THRU_ATTN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                                                            
    meas_gain_path[REF_LD_THRU_THRU_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0],  -8.0,   +2.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[REF_LD_THRU_THRU_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[REF_LD_THRU_THRU_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[REF_LD_THRU_THRU_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[REF_LD_THRU_THRU_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[REF_LD_THRU_THRU_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[REF_LD_THRU_THRU_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[REF_LD_THRU_THRU_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                                                            
    meas_gain_path[REF_LD_THRU_GAIN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], -26.0,  -16.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[REF_LD_THRU_GAIN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[REF_LD_THRU_GAIN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[REF_LD_THRU_GAIN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[REF_LD_THRU_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[REF_LD_THRU_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[REF_LD_THRU_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[REF_LD_THRU_GAIN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[IF_A2HI_A3HI_x8] );
                                                                                                                                                            
    meas_gain_path[REF_LD_GAIN_GAIN_A2HI_A3LO_x1].init_multi_path ( &meas_comp[0], -44.0,  -34.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x1] );
    meas_gain_path[REF_LD_GAIN_GAIN_A2HI_A3LO_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x2] );
    meas_gain_path[REF_LD_GAIN_GAIN_A2HI_A3LO_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x4] );
    meas_gain_path[REF_LD_GAIN_GAIN_A2HI_A3LO_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3LO_x8] );
    meas_gain_path[REF_LD_GAIN_GAIN_A2HI_A3HI_x1].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x1] );
    meas_gain_path[REF_LD_GAIN_GAIN_A2HI_A3HI_x2].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x2] );
    meas_gain_path[REF_LD_GAIN_GAIN_A2HI_A3HI_x4].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x4] );
    meas_gain_path[REF_LD_GAIN_GAIN_A2HI_A3HI_x8].init_multi_path ( &meas_comp[0],-999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[IF_A2HI_A3HI_x8] );

    // WBIF MEASURE direct low noise paths new hardware                                                    
    meas_gain_path[DIR_LN_WBIF_ATTN_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LN_WBIF_ATTN_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  +39.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LN_WBIF_ATTN_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0,  +39.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LN_WBIF_ATTN_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LN_WBIF_ATTN_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0],  +30.0, -999.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LN_WBIF_ATTN_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0],  +21.0,  +30.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LN_WBIF_ATTN_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0,  +21.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LN_WBIF_ATTN_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LN_WBIF_THRU_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LN_WBIF_THRU_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LN_WBIF_THRU_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LN_WBIF_THRU_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LN_WBIF_ATTN_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],  +12.0, -999.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LN_WBIF_ATTN_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0],   +3.0,  +12.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LN_WBIF_ATTN_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0,   +3.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LN_WBIF_ATTN_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LN_WBIF_THRU_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LN_WBIF_THRU_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LN_WBIF_THRU_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LN_WBIF_THRU_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LN_WBIF_GAIN_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_GAIN_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LN_WBIF_GAIN_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_GAIN_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LN_WBIF_GAIN_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_GAIN_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LN_WBIF_GAIN_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_GAIN_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LN_WBIF_THRU_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],   -6.0, -999.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LN_WBIF_THRU_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -15.0,   -6.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LN_WBIF_THRU_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0,  -15.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LN_WBIF_THRU_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LN_WBIF_GAIN_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0],  -24.0, -999.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LN_WBIF_GAIN_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -33.0,  -24.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LN_WBIF_GAIN_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0,  -33.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LN_WBIF_GAIN_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LN_WBIF_GAIN_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],  -42.0, -999.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LN_WBIF_GAIN_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -51.0,  -42.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LN_WBIF_GAIN_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -60.0,  -51.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LN_WBIF_GAIN_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -69.0,  -60.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[WBIF_A11HI_A9HI] );

    // WBIF MEASURE direct low distortion paths new hardware                                                   
    meas_gain_path[DIR_LD_WBIF_ATTN_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LD_WBIF_ATTN_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  +39.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LD_WBIF_ATTN_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0,  +39.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LD_WBIF_ATTN_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_ATTN_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LD_WBIF_ATTN_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0],  +30.0, -999.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LD_WBIF_ATTN_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0],  +21.0,  +30.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LD_WBIF_ATTN_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0,  +21.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LD_WBIF_ATTN_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_ATTN_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LD_WBIF_THRU_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LD_WBIF_THRU_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LD_WBIF_THRU_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LD_WBIF_THRU_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LD_WBIF_ATTN_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],  +12.0, -999.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LD_WBIF_ATTN_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0],   +3.0,  +12.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LD_WBIF_ATTN_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0,   +3.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LD_WBIF_ATTN_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_ATTN_GAIN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LD_WBIF_THRU_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LD_WBIF_THRU_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LD_WBIF_THRU_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LD_WBIF_THRU_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LD_WBIF_GAIN_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_GAIN_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LD_WBIF_GAIN_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_GAIN_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LD_WBIF_GAIN_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_GAIN_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LD_WBIF_GAIN_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_GAIN_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LD_WBIF_THRU_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],   -6.0, -999.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LD_WBIF_THRU_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -15.0,   -6.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LD_WBIF_THRU_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0,  -15.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LD_WBIF_THRU_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_THRU_GAIN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LD_WBIF_GAIN_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0],  -24.0, -999.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LD_WBIF_GAIN_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -33.0,  -24.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LD_WBIF_GAIN_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0,  -33.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LD_WBIF_GAIN_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[SCAL_GAIN_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[DIR_LD_WBIF_GAIN_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],  -42.0, -999.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[DIR_LD_WBIF_GAIN_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -51.0,  -42.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[DIR_LD_WBIF_GAIN_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -60.0,  -51.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[DIR_LD_WBIF_GAIN_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -69.0,  -60.0, &meas_subpath[SCAL_GAIN_GAIN], &if_subpath[WBIF_A11HI_A9HI] );

    
    // WBIF MEASURE incident low noise paths.  Note that only the rfpath  is chosen here                                                   
    meas_gain_path[INC_LN_WBIF_THRU_ATTN_A9LO].init_multi_path ( &meas_comp[0],  +26.0,  +36.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[INC_LN_WBIF_THRU_ATTN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[WBIF_A9HI] );
    meas_gain_path[INC_LN_WBIF_THRU_THRU_A9LO].init_multi_path ( &meas_comp[0],   -8.0,   +2.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[WBIF_A9LO] );
    meas_gain_path[INC_LN_WBIF_THRU_THRU_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[WBIF_A9HI] );
    meas_gain_path[INC_LN_WBIF_THRU_GAIN_A9LO].init_multi_path ( &meas_comp[0],  -26.0,  -16.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[INC_LN_WBIF_THRU_GAIN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[WBIF_A9HI] );
    meas_gain_path[INC_LN_WBIF_GAIN_ATTN_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_ATTN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[INC_LN_WBIF_GAIN_ATTN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_ATTN], &if_subpath[WBIF_A9HI] );
    meas_gain_path[INC_LN_WBIF_GAIN_THRU_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_THRU], &if_subpath[WBIF_A9LO] );
    meas_gain_path[INC_LN_WBIF_GAIN_THRU_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_THRU], &if_subpath[WBIF_A9HI] );
    meas_gain_path[INC_LN_WBIF_GAIN_GAIN_A9LO].init_multi_path ( &meas_comp[0],  -44.0,  -34.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[INC_LN_WBIF_GAIN_GAIN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[WBIF_A9HI] );
                                                                                               
    // WBIF MEASURE incident low distortion paths.  Note that only the rfpath                  
    // is chosen here                                                                          
    meas_gain_path[INC_LD_WBIF_THRU_ATTN_A9LO].init_multi_path ( &meas_comp[0],  +26.0,  +36.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[INC_LD_WBIF_THRU_ATTN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[WBIF_A9HI] );
    meas_gain_path[INC_LD_WBIF_THRU_THRU_A9LO].init_multi_path ( &meas_comp[0],   -8.0,   +2.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[WBIF_A9LO] );
    meas_gain_path[INC_LD_WBIF_THRU_THRU_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[WBIF_A9HI] );
    meas_gain_path[INC_LD_WBIF_THRU_GAIN_A9LO].init_multi_path ( &meas_comp[0],  -26.0,  -16.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[INC_LD_WBIF_THRU_GAIN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[WBIF_A9HI] );
    meas_gain_path[INC_LD_WBIF_GAIN_ATTN_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_ATTN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[INC_LD_WBIF_GAIN_ATTN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_ATTN], &if_subpath[WBIF_A9HI] );
    meas_gain_path[INC_LD_WBIF_GAIN_THRU_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_THRU], &if_subpath[WBIF_A9LO] );
    meas_gain_path[INC_LD_WBIF_GAIN_THRU_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_THRU], &if_subpath[WBIF_A9HI] );
    meas_gain_path[INC_LD_WBIF_GAIN_GAIN_A9LO].init_multi_path ( &meas_comp[0],  -44.0,  -34.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[INC_LD_WBIF_GAIN_GAIN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[WBIF_A9HI] );
                                                                                               
    // WBIF MEASURE reflected low noise paths.  Note that only the rfpath                      
    // is chosen here                                                                          
    meas_gain_path[REF_LN_WBIF_THRU_ATTN_A9LO].init_multi_path ( &meas_comp[0],  +26.0,  +36.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[REF_LN_WBIF_THRU_ATTN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[WBIF_A9HI] );
    meas_gain_path[REF_LN_WBIF_THRU_THRU_A9LO].init_multi_path ( &meas_comp[0],   -8.0,   +2.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[WBIF_A9LO] );
    meas_gain_path[REF_LN_WBIF_THRU_THRU_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[WBIF_A9HI] );
    meas_gain_path[REF_LN_WBIF_THRU_GAIN_A9LO].init_multi_path ( &meas_comp[0],  -26.0,  -16.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[REF_LN_WBIF_THRU_GAIN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[WBIF_A9HI] );
    meas_gain_path[REF_LN_WBIF_GAIN_ATTN_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_GAIN_ATTN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[REF_LN_WBIF_GAIN_ATTN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_GAIN_ATTN], &if_subpath[WBIF_A9HI] );
    meas_gain_path[REF_LN_WBIF_GAIN_THRU_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_GAIN_THRU], &if_subpath[WBIF_A9LO] );
    meas_gain_path[REF_LN_WBIF_GAIN_THRU_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_GAIN_THRU], &if_subpath[WBIF_A9HI] );
    meas_gain_path[REF_LN_WBIF_GAIN_GAIN_A9LO].init_multi_path ( &meas_comp[0],  -44.0,  -34.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[REF_LN_WBIF_GAIN_GAIN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[WBIF_A9HI] );
                                                                                               
    // WBIF MEASURE reflected low distortion paths.  Note that only the rfpath                 
    // is chosen here                                                                          
    meas_gain_path[REF_LD_WBIF_THRU_ATTN_A9LO].init_multi_path ( &meas_comp[0],  +26.0,  +36.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[REF_LD_WBIF_THRU_ATTN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[WBIF_A9HI] );
    meas_gain_path[REF_LD_WBIF_THRU_THRU_A9LO].init_multi_path ( &meas_comp[0],   -8.0,   +2.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[WBIF_A9LO] );
    meas_gain_path[REF_LD_WBIF_THRU_THRU_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[WBIF_A9HI] );
    meas_gain_path[REF_LD_WBIF_THRU_GAIN_A9LO].init_multi_path ( &meas_comp[0],  -26.0,  -16.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[REF_LD_WBIF_THRU_GAIN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[WBIF_A9HI] );
    meas_gain_path[REF_LD_WBIF_GAIN_ATTN_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_GAIN_ATTN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[REF_LD_WBIF_GAIN_ATTN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_GAIN_ATTN], &if_subpath[WBIF_A9HI] );
    meas_gain_path[REF_LD_WBIF_GAIN_THRU_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_GAIN_THRU], &if_subpath[WBIF_A9LO] );
    meas_gain_path[REF_LD_WBIF_GAIN_THRU_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_GAIN_THRU], &if_subpath[WBIF_A9HI] );
    meas_gain_path[REF_LD_WBIF_GAIN_GAIN_A9LO].init_multi_path ( &meas_comp[0],  -44.0,  -34.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[WBIF_A9LO] );
    meas_gain_path[REF_LD_WBIF_GAIN_GAIN_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[WBIF_A9HI] );

    // WBIF MEASURE incident low noise paths new hardware.  Note that only the
    // rfpath is chosen here                                                    
    meas_gain_path[INC_LN_WBIF_THRU_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0],  +26.0,  +36.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[INC_LN_WBIF_THRU_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[INC_LN_WBIF_THRU_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[INC_LN_WBIF_THRU_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[INC_LN_WBIF_THRU_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0],   -8.0,   +2.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[INC_LN_WBIF_THRU_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[INC_LN_WBIF_THRU_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[INC_LN_WBIF_THRU_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[INC_LN_WBIF_THRU_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],  -26.0,  -16.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[INC_LN_WBIF_THRU_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[INC_LN_WBIF_THRU_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[INC_LN_WBIF_THRU_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[INC_LN_WBIF_GAIN_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[INC_LN_WBIF_GAIN_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[INC_LN_WBIF_GAIN_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[INC_LN_WBIF_GAIN_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[INC_LN_WBIF_GAIN_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[INC_LN_WBIF_GAIN_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[INC_LN_WBIF_GAIN_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[INC_LN_WBIF_GAIN_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[INC_LN_WBIF_GAIN_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],  -44.0,  -34.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[INC_LN_WBIF_GAIN_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[INC_LN_WBIF_GAIN_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[INC_LN_WBIF_GAIN_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0], -999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[WBIF_A11HI_A9HI] );
                                                                                                        
    // WBIF MEASURE incident low distortion paths new hardware.  Note that only the 
    // rfpath is chosen here                                            
    meas_gain_path[INC_LD_WBIF_THRU_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0],   +26.0,  +36.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[INC_LD_WBIF_THRU_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[INC_LD_WBIF_THRU_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[INC_LD_WBIF_THRU_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_THRU_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[INC_LD_WBIF_THRU_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0],    -8.0,   +2.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[INC_LD_WBIF_THRU_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[INC_LD_WBIF_THRU_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[INC_LD_WBIF_THRU_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_THRU_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[INC_LD_WBIF_THRU_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],   -26.0,  -16.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[INC_LD_WBIF_THRU_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[INC_LD_WBIF_THRU_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[INC_LD_WBIF_THRU_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_THRU_GAIN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[INC_LD_WBIF_GAIN_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_GAIN_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[INC_LD_WBIF_GAIN_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_GAIN_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[INC_LD_WBIF_GAIN_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_GAIN_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[INC_LD_WBIF_GAIN_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_GAIN_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[INC_LD_WBIF_GAIN_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_GAIN_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[INC_LD_WBIF_GAIN_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_GAIN_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[INC_LD_WBIF_GAIN_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_GAIN_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[INC_LD_WBIF_GAIN_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_GAIN_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[INC_LD_WBIF_GAIN_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],   -44.0,  -34.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[INC_LD_WBIF_GAIN_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[INC_LD_WBIF_GAIN_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[INC_LD_WBIF_GAIN_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[INCI_GAIN_GAIN], &if_subpath[WBIF_A11HI_A9HI] );
                                                                                                      
    // WBIF MEASURE reflected low noise paths new hardware.  Note that only the                       
    // rfpath is chosen here                                                                          
    meas_gain_path[REF_LN_WBIF_THRU_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0],   +26.0,  +36.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[REF_LN_WBIF_THRU_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[REF_LN_WBIF_THRU_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[REF_LN_WBIF_THRU_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[REF_LN_WBIF_THRU_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0],    -8.0,   +2.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[REF_LN_WBIF_THRU_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[REF_LN_WBIF_THRU_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[REF_LN_WBIF_THRU_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[REF_LN_WBIF_THRU_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],   -26.0,  -16.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[REF_LN_WBIF_THRU_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[REF_LN_WBIF_THRU_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[REF_LN_WBIF_THRU_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[REF_LN_WBIF_GAIN_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[REF_LN_WBIF_GAIN_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[REF_LN_WBIF_GAIN_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[REF_LN_WBIF_GAIN_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[REF_LN_WBIF_GAIN_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[REF_LN_WBIF_GAIN_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[REF_LN_WBIF_GAIN_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[REF_LN_WBIF_GAIN_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[REF_LN_WBIF_GAIN_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],   -44.0,  -34.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[REF_LN_WBIF_GAIN_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[REF_LN_WBIF_GAIN_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[REF_LN_WBIF_GAIN_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[WBIF_A11HI_A9HI] );
                                                                                                                
    // WBIF MEASURE reflected low distortion paths new hardware.  Note that only the                  
    // rfpath  is chosen here                                                                         
    meas_gain_path[REF_LD_WBIF_THRU_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0],   +26.0,  +36.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[REF_LD_WBIF_THRU_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[REF_LD_WBIF_THRU_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[REF_LD_WBIF_THRU_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[REF_LD_WBIF_THRU_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0],    -8.0,   +2.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[REF_LD_WBIF_THRU_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[REF_LD_WBIF_THRU_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[REF_LD_WBIF_THRU_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[REF_LD_WBIF_THRU_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],   -26.0,  -16.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[REF_LD_WBIF_THRU_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[REF_LD_WBIF_THRU_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[REF_LD_WBIF_THRU_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_THRU_GAIN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[REF_LD_WBIF_GAIN_ATTN_A11LO_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_ATTN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[REF_LD_WBIF_GAIN_ATTN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_ATTN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[REF_LD_WBIF_GAIN_ATTN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_ATTN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[REF_LD_WBIF_GAIN_ATTN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_ATTN], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[REF_LD_WBIF_GAIN_THRU_A11LO_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_THRU], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[REF_LD_WBIF_GAIN_THRU_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_THRU], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[REF_LD_WBIF_GAIN_THRU_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_THRU], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[REF_LD_WBIF_GAIN_THRU_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_THRU], &if_subpath[WBIF_A11HI_A9HI] );
    meas_gain_path[REF_LD_WBIF_GAIN_GAIN_A11LO_A9LO].init_multi_path ( &meas_comp[0],   -44.0,  -34.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[WBIF_A11LO_A9LO] );
    meas_gain_path[REF_LD_WBIF_GAIN_GAIN_A11LO_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[WBIF_A11LO_A9HI] );
    meas_gain_path[REF_LD_WBIF_GAIN_GAIN_A11HI_A9LO].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[WBIF_A11HI_A9LO] );
    meas_gain_path[REF_LD_WBIF_GAIN_GAIN_A11HI_A9HI].init_multi_path ( &meas_comp[0],  -999.0, -999.0, &meas_subpath[REFL_GAIN_GAIN], &if_subpath[WBIF_A11HI_A9HI] );

    // This is the coupler gain if-path finder.  The coupler gain should always be negative.
    // We need two of the same if_subpath data because we will only use the second one.
    if_vect_gains[IF_A2HI_A3LO_x1] =    0.0 ;
    if_vect_gains[IF_A2HI_A3LO_x2] =   -6.0 ;
    if_vect_gains[IF_A2HI_A3LO_x4] =  -12.0 ;
    if_vect_gains[IF_A2HI_A3LO_x8] =  -18.0 ;
    if_vect_gains[IF_A2HI_A3HI_x1] =  -24.0 ;
    if_vect_gains[IF_A2HI_A3HI_x2] =  -30.0 ;
    if_vect_gains[IF_A2HI_A3HI_x4] =  -36.0 ;
    if_vect_gains[IF_A2HI_A3HI_x8] =  -42.0 ;

    // wbif old
    if_vect_gains[WBIF_A9LO      ] =    0.0 ;
    if_vect_gains[WBIF_A9HI      ] =  -12.0 ;

    // wbif new
    if_vect_gains[WBIF_A11LO_A9LO] =    0.0 ;
    if_vect_gains[WBIF_A11LO_A9HI] =   -9.0 ;
    if_vect_gains[WBIF_A11HI_A9LO] =  -18.0 ;
    if_vect_gains[WBIF_A11HI_A9HI] =  -27.0 ;
    }

/*-h- VOID RFP_GAIN_PATH::init_subpath ( RFP_GAIN_ENTRY *base, 
 *                                         WORD entry1, WORD entry2, WORD entry3,
 *                                         WORD entry4, WORD entry5, WORD entry6,
 *                                         WORD entry7, WORD entry8, WORD entry9 ) 
 * 
 *       *base      - The component table pointer for lookups
 *       entry1 - 9 - The component entry indices.
 *
 *  This function adds components to a subpath table.  This can be called
 *  multiple times, but will not add any more than MAX_INLINE_COMPONENTs.
 */
LWORD RFP_GAIN_PATH::init_subpath ( WORD id, RFP_GAIN_ENTRY *base, WORD entry1, WORD entry2, WORD entry3,
                                                WORD entry4, WORD entry5, WORD entry6,
                                                WORD entry7, WORD entry8, WORD entry9 )

    {
    LWORD sts = STS_OK;
    WORD entry[] = { entry1, entry2, entry3, entry4, entry5, entry6, entry7, entry8, entry9, NO_ENTRY };
    WORD i;
    if ( NULL == base )
        {
        sts_fail (&sts, __FILE__, __LINE__, RFP_SW_FAULT );
        return sts;
        }
    m_base = base;
    m_max_path_level      = -99.0;
    m_max_path_level_6ghz = -99.0;
    m_id = id;
    m_num_subpaths = 0;
    m_subpath[0]  = NULL;

    for ( i=0; entry[i] != NO_ENTRY; i++ )
        {
        add_component ( base, entry[i] );
        }
    return sts;
    }

/*-h- VOID init_multi_path ( RFP_GAIN_ENTRY *base, FLOAT max_level, RFP_GAIN_PATH *entry1, RFP_GAIN_PATH *entry2 ) 
 * 
 *       *base      - The component table pointer for lookups
 *       max_level  - The max level for switching
 *       *entry1    - The first subpath entry 
 *       *entry2    - The second subpath entry
 *
 *  This adds subpaths to a path component table.
 */
LWORD RFP_GAIN_PATH::init_multi_path ( RFP_GAIN_ENTRY *base, FLOAT max_level,  FLOAT max_level_6ghz,
                                       RFP_GAIN_PATH *entry1,  RFP_GAIN_PATH *entry2 )
    {
    LWORD sts = STS_OK;
    RFP_GAIN_PATH *entry_ptr[RFP_MAX_INLINE_COMPONENTS] = { entry1, entry2, NULL };
    WORD i,j;
    WORD component, num_comps;
    if ( NULL == base )
        {
        sts_fail (&sts, __FILE__, __LINE__, RFP_SW_FAULT );
        return sts;
        }
    m_base = base;
    m_max_path_level      = max_level;
    m_max_path_level_6ghz = max_level_6ghz;
    m_id = NO_ENTRY;
    m_num_subpaths = 0;
    m_subpath[0]  = NULL;
    
    // For each entry, ...
    for ( j=0; entry_ptr[j] != NULL; j++ )
        {
        m_num_subpaths = j+1;
        m_subpath[j] = entry_ptr[j];
        
        num_comps = entry_ptr[j]->get_num_components();
        // ... add the components one at a time.
        for ( i=0; i < num_comps; i++ )
            {
            component = entry_ptr[j]->get_component(i);
            add_component ( base, component );
            }
        }
    return sts;
    }
    
/*-h- VOID RFP_GAIN_PATH::add_component ( RFP_GAIN_ENTRY *base, WORD entry ) 
 * 
 *       *base - Base address of the component table
 *       entry - The entry to add
 * 
 *
 *  This function adds components to a path table.  This can be called
 *  multiple times, but will not add any more than MAX_INLINE_COMPONENTs.
 */
LWORD RFP_GAIN_PATH::add_component ( RFP_GAIN_ENTRY *base, WORD entry )
    {
    LWORD sts = STS_OK;
    // If we are adding more entries, make sure the base is the same
    if ( NULL != m_base )
        {
        if ( m_base != base )
            {
            sts_fail (&sts, __FILE__, __LINE__, RFP_SW_FAULT );
            return sts;
            }
        }

    if ( (NO_ENTRY != entry) &&
         (RFP_MAX_INLINE_COMPONENTS > (m_num_inline_components + 1)) )
        {
        m_entry[m_num_inline_components] = entry;
        m_num_inline_components++;
        }
    return sts;
    }

DOUBLE RFP_GAIN_PATH::get_low_max_freq ( WORD start_idx,
                          WORD end_idx )  
    {
    LWORD sts = STS_OK;
    DOUBLE min, cur;
    if ( 0 >= m_num_inline_components )
        {
        sts_fail (&sts, __FILE__, __LINE__, RFP_SW_FAULT );
        return 0;
        }
    if ( NULL == m_base )
        {
        sts_fail (&sts, __FILE__, __LINE__, RFP_SW_FAULT );
        return 0;
        }

    // Compiler didnt like m_num_... in the top line.
    if ( NO_ENTRY == end_idx ) end_idx =  m_num_inline_components;
    min = 1.0e+100;
    for ( WORD i = start_idx; i < end_idx; i++ )
        {
        cur = m_base[m_entry[i]].get_freq_max();
        if ( cur < min ) min = cur;
        }
    return min;
    }
    
DOUBLE RFP_GAIN_PATH::get_high_min_freq ( WORD start_idx,
                           WORD end_idx )  
    {
    LWORD sts = STS_OK;
    DOUBLE max, cur;
    if ( 0 >= m_num_inline_components )
        {
        sts_fail (&sts, __FILE__, __LINE__, RFP_SW_FAULT );
        return 0;
        }
    if ( NULL == m_base )
        {
        sts_fail (&sts, __FILE__, __LINE__, RFP_SW_FAULT );
        return 0;
        }

    // Compiler didnt like m_num_... in the top line.
    if ( NO_ENTRY == end_idx ) end_idx =  m_num_inline_components;
    max = 0.0;
    for ( WORD i = start_idx; i < end_idx; i++ )
        {
        cur = m_base[m_entry[i]].get_freq_min();
        if ( cur > max ) max = cur;
        }
    return max;
    }


RF_GEN_SHORT_STS rfp_port_state_to_short_sts ( RF_GEN_TYPE gen,
                                               RFP_PORT_STATE conn_state )
    {
    RF_GEN_SHORT_STS conn_sts;

    // If the port is sourcing and not measuring ...
    if ( PORT_IS_SRC(conn_state) && (! PORT_IS_MEAS(conn_state)) )
        {
        if ( PORT_IS_TT(conn_state) )    conn_sts = GEN_SOURCING_TT;
        else                             conn_sts = GEN_SOURCING;
        }
    
    // If it is both sourcing and measuring ...
    else if ( PORT_IS_SRC(conn_state) && (PORT_IS_MEAS(conn_state)) )
        {
        if ( LOCAL_OSC == gen )          conn_sts = GEN_MEASURING;
        else
            {
            if ( PORT_IS_TT(conn_state) )  conn_sts = GEN_SOURCING_TT;
            else                           conn_sts = GEN_SOURCING;
            }
        }

    // If the port is only measuring ...
    else if ( PORT_IS_MEAS(conn_state) ) conn_sts = GEN_MEASURING;

    // The port is not doing anything
    else                                 conn_sts = GEN_NOT_CONN;
    return conn_sts;
    }

// This function returns gain path from the conn_sts
VOID get_gain_path (RF_GEN_SHORT_STS conn_sts,
                    RFP_GAIN_PATH  **gain_path )
    {
    switch ( conn_sts )
        {
        case GEN_SOURCING :
            *gain_path = src_gain_path;
            break;
        case GEN_SOURCING_TT :
            *gain_path = src_gain_twotone_path;
            break;
        case GEN_MEASURING :
            *gain_path = NULL;
            break;
        default:
            *gain_path = NULL;
            break;
        }
    }

// This function returns path type from the conn_sts
VOID get_path_type (RF_GEN_SHORT_STS conn_sts, RFP_PATH_TYPES *path_type )
    {
    switch ( conn_sts )
        {
        case GEN_SOURCING :
            *path_type = TYPE_SRC_PATH;
            break;
        case GEN_SOURCING_TT :
            *path_type = TYPE_SRC_TWOTONE_PATH;
            break;
        case GEN_MEASURING :
            *path_type = TYPE_MEASURE_PATH;
            break;
        default:
            *path_type = (RFP_PATH_TYPES)NO_ENTRY;
            break;
        }
    }

// This function returns the first and last path indices
// from the conn_sts
VOID get_first_and_last_path_index ( RF_GEN_SHORT_STS conn_sts, RF_GEN_TYPE gen_type,
                                     INT *first, INT *last )
    {
    switch ( conn_sts )
        {
        case GEN_SOURCING :
             if ( ( RF_GEN_1 == gen_type ) || ( RF_GEN_2 == gen_type ) )
                {
                *first = (INT )FIRST_RF_ONETONE_PATH;
                *last  = (INT )LAST_RF_ONETONE_PATH;
                }
            else
                {
                *first = (INT )FIRST_AUX_ONETONE_PATH ;
                *last  = (INT )LAST_AUX_ONETONE_PATH ;
                }
            break;

        case GEN_SOURCING_TT :
             if ( ( RF_GEN_1 == gen_type ) || ( RF_GEN_2 == gen_type ) )
                {
                *first = (INT )FIRST_RF_COMB_PATH ;
                *last  = (INT )LAST_RF_COMB_PATH ;
                }
            else
                {
                *first = (INT )FIRST_AUX_COMB_PATH ;
                *last  = (INT )LAST_AUX_COMB_PATH ;
                }
            break;
        case GEN_MEASURING :
        default:
            *first = 0;
            *last = (INT)NUM_RFP_MEASURE_PATHS - 1;
            break;
        }
    }


    
VOID get_first_and_last_meas_path_index ( RF_GEN_SHORT_STS conn_sts, INT *first, INT *last,
                                          RFP_ATTEN_PATH_MODE mode,  WBIF_OUTPUT_OPTS opt,
                                          RFP_CONN_MEAS_OPTIONS meas_path )
    {                
    *first = 0;
    *last = 1;
    switch ( conn_sts )
        {
        case GEN_MEASURING :
            meas_f_l_tab[mode][meas_path][opt].get ( first, last );
            break;
        case GEN_SOURCING:
        case GEN_SOURCING_TT:
        default:
            break;
        }
    }

VOID gen_short_sts_to_tone_type ( RF_GEN_SHORT_STS conn_sts, RFP_TONE_TYPE *tone_type )
    {
    switch (conn_sts)
        {
        case GEN_SOURCING:
            *tone_type = RFP_ONETONE;
            break;
        case GEN_SOURCING_TT:
            *tone_type = RFP_TWOTONE;
            break;
        default:
            *tone_type = (RFP_TONE_TYPE) NO_ENTRY;
            break;
        }
    }

VOID gen_type_to_short_type ( RF_GEN_TYPE in_gen_type, SHORT_GEN_TYPE *gen_type )
    {
    switch ( in_gen_type )
        {
        case RF_GEN_1:
        case RF_GEN_2:
            *gen_type = TYPE_RF_GEN;
            break;
        case AUX_GEN:
        case LOCAL_OSC:
            *gen_type = TYPE_AUX_GEN;
            break;
        default :
            *gen_type = (SHORT_GEN_TYPE)NO_ENTRY;
            break;
        }
    }

/*-h- VOID src_short_type_to_gen_type ( WORD port_gens, SHORT_GEN_TYPE short_type, BOOL lo_is_src, RF_GEN_TYPE *gen_type ) 
 * 
 *       port_gens  - The bitmap of generators on the port
 *       short_type - The short type of generator
 *       lo_is_src  - TRUE if the LO is sourcing
 *       *gen_type  - The output gen type
 *
 *  This function uses the input information to determine the generator type
 *  that is sourcing. 
 */
VOID src_short_type_to_gen_type ( WORD port_gens, SHORT_GEN_TYPE short_type,
                                  RF_GEN_TYPE *gen_type, BOOL lo_is_src )
    {
    *gen_type = (RF_GEN_TYPE)NO_ENTRY;
    switch ( short_type )
        {
        case TYPE_RF_GEN:
            if      ( GEN_BIT(RF_GEN_1) & port_gens ) *gen_type = RF_GEN_1;
            else if ( GEN_BIT(RF_GEN_2) & port_gens ) *gen_type = RF_GEN_2;
            break;
        case TYPE_AUX_GEN:
            if      ( GEN_BIT(AUX_GEN)   & port_gens ) *gen_type = AUX_GEN;
            else if ( (GEN_BIT(LOCAL_OSC) & port_gens) && lo_is_src )
                {
                *gen_type = LOCAL_OSC;
                }
            break;
        default:
            break;
        }
    }


/*-h- VOID get_caltab_from_path_type ( RFP_PATH_TYPES path_type, RFP_CALFACTOR_TAB *caltab ) 
 * 
 *       path_type - The path type through the module
 *       *caltab   - The corresponding cal table to call
 *
 *  These params are very similar for sources.
 */
VOID get_caltab_from_path_type  ( RFP_PATH_TYPES path_type, RFP_CALFACTOR_TAB *caltab )
    {
    switch ( path_type )
        {
        case TYPE_SRC_PATH :
            *caltab = RFP_SRC_ONETONE ;
            break;
        case TYPE_SRC_TWOTONE_PATH :
            *caltab = RFP_SRC_TWOTONE ;
            break;
        default  :
            *caltab = (RFP_CALFACTOR_TAB)NO_ENTRY;
            break;
        }
    }

/*-h- LWORD anything_to_dbm ( RFP_VOLTS_DBM units, FLOAT level_in, FLOAT *dbm_out ) 
 * 
 *       units    - The units of the incoming level
 *       level_in - The level coming in 
 *       *dbm_out - The dbm level out
 *
 *   This function converts volts to dbm, or does nothing.  It passes back
 *   status.
 */
LWORD any_level_units_to_dbm ( RFP_VOLTS_DBM units, FLOAT level_in, FLOAT *dbm_out )
    {
    LWORD sts = STS_OK;

    if ( RFP_DBM == units )  *dbm_out = level_in;
    else                     *dbm_out = voltsToDbm ( level_in );

    return sts;
    }

/*-h- LWORD any_ratio_to_pct ( FLOAT ratio, RFP_RATIO_UNITS ratio_units, FLOAT *ratio_pct ) 
 * 
 *       ratio       - The input ratio in some units
 *       ratio_units - The units the ratio is input in
 *       *ratio_pct  - The output ration in percent
 *
 *  Converts any ratio of any units into a percent
 */
LWORD any_ratio_to_pct ( FLOAT ratio, RFP_RATIO_UNITS ratio_units, FLOAT
                         *ratio_pct )
    {
    LWORD sts = STS_OK;

    if      ( RFP_RATIO_PCT == ratio_units )    *ratio_pct = ratio;
    else if ( RFP_RATIO_LINEAR == ratio_units ) *ratio_pct = 100 * ratio;
    else if ( RFP_RATIO_DB == ratio_units )     *ratio_pct = 100 * pow(10.0, (ratio / 10.0));
    else    sts_fail (&sts, __FILE__, __LINE__, RFP_SW_FAULT );
    
    return sts;
    }

/*-h- LWORD get_atten_measure_path ( INT first, INT last, FLOAT level, FLOAT *path ) 
 * 
 *       first - The first(lowest) index of paths to search
 *       last  - The last(greatest) index of paths to search
 *       level - The level that must be below the path maxlevel
 *       *path - The pointer to the path
 *
 *    This function goes from high index to low index searching for the
 *    measure path with the lowest max_level which is greater than level.
 */
LWORD get_atten_measure_path ( WORD hd, WORD port, INT first, INT last,
                               FLOAT in_level, DOUBLE freq, RFP_MEASURE_PATHS *path )
    {
    LWORD sts = STS_OK;
    INT i;
    RFP_HEAD_CARD_TYPE card;
    FLOAT  level = 0;

    // Get the testhead module type (6ghz, 3ghz)
    card = get_head_card_type( hd, port );
    
    // Figure out the card-specific rolloff adjustment
    if      (RFP_3GHZ_HEAD_CARD == card)  level = in_level;  // no adjustment - flat response
    else if (RFP_6GHZ_HEAD_CARD == card)
        {
        FLOAT db_gain_per_Mhz = -15.0/6000.0;  // avg 15dB drop over 6 GHz
        FLOAT freq_MHz;
        freq_MHz = freq/1.0e+6;
        level = in_level + (db_gain_per_Mhz * freq_MHz);
        }
    
    // Default to the highest level path
    *path = (RFP_MEASURE_PATHS) first;
    for ( i = last; i >= first; i-- )
        {
        if ( level <= meas_gain_path[i].get_max_path_level(card) )
            {
            *path = (RFP_MEASURE_PATHS) i;
            sts = STS_OK;
            break;
            }
        }
    return sts;
    }


/*-h- LWORD get_atten_vector_measure_path ( INT first, INT last, FLOAT level, DOUBLE freq, RFP_MEASURE_PATHS *path ) 
 * 
 *       first - The first(lowest) index of paths to search
 *       last  - The last(greatest) index of paths to search
 *       level - The level that must be below the path maxlevel
 *       freq  - The frequency that the measure path is determined at.
 *       *path - The pointer to the path
 *
 *    This function goes from high index to low index searching for the
 *    measure path with the lowest max_level which is greater than level
 *    to determine the rfpath.  Then it uses the frequency to determine
 *    the ifpath. 
 */
LWORD get_atten_vector_measure_path ( WORD hd, WORD port, INT first, INT last,
                                      FLOAT level, DOUBLE freq,
                                      RFP_MEASURE_PATHS *path )
    {
    RFP_MEASURE_PATHS     local  = (RFP_MEASURE_PATHS)0;
    RFP_IF_GAIN_SUBPATH   ifpath = (RFP_IF_GAIN_SUBPATH)0;
    RFP_MEAS_GAIN_SUBPATH rfpath;
    FLOAT                 coupler_gain;
    FLOAT                 if_range_level;
    FLOAT                 rf_level_diff;
    LWORD sts = STS_OK;
    INT i;
    RFP_IF_GAIN_SUBPATH if_low_to_high[] = { IF_A2HI_A3LO_x1 ,
                                             IF_A2HI_A3LO_x2 ,       
                                             IF_A2HI_A3LO_x4 ,       
                                             IF_A2HI_A3LO_x8 ,       
                                             IF_A2HI_A3HI_x1 ,       
                                             IF_A2HI_A3HI_x2 ,         
                                             IF_A2HI_A3HI_x4 ,         
                                             IF_A2HI_A3HI_x8 };

    RFP_IF_GAIN_SUBPATH wbif_low_to_high[] = { WBIF_A9LO, WBIF_A9HI };
  
    RFP_IF_GAIN_SUBPATH wbif_new_low_to_high[] = { WBIF_A11LO_A9LO,
                                                   WBIF_A11LO_A9HI,
                                                   WBIF_A11HI_A9LO,
                                                   WBIF_A11HI_A9HI  };
    
    RFP_IF_GAIN_SUBPATH *if_wbif_low_to_high = NULL;
    INT first_if = 0;
    INT last_if  = 0;
    INT last_if_only  = (sizeof(if_low_to_high)/sizeof(if_low_to_high[0])) - 1;
    INT last_wbif     = (sizeof(wbif_low_to_high)/sizeof(wbif_low_to_high[0])) - 1;
    INT last_wbif_new = (sizeof(wbif_new_low_to_high)/sizeof(wbif_new_low_to_high[0])) - 1;

    RFP_HEAD_CARD_TYPE card;

    // Get the testhead module type (6ghz, 3ghz)
    card = get_head_card_type( hd, port );

    // Get the first path that is higher than the input level and save rfpath
    // and the amount that our level input is below the max for the rfpath
    rf_level_diff = level - meas_gain_path[first].get_max_path_level(card);
    for ( i = last; i >= first; i-- )
        {
        local = (RFP_MEASURE_PATHS) i;
        if ( level <= meas_gain_path[i].get_max_path_level(card) )
            {
            rf_level_diff = level - meas_gain_path[i].get_max_path_level(card);
            break;
            }
        }

    // Now take out the rfpath and save it
    rfpath = (RFP_MEAS_GAIN_SUBPATH) meas_gain_path[local].get_path_id ( TYPE_RFPATH );

    // Figure what type of path this is and set the 'if' params
    if (IS_IF_PATH(first))
        {
        if_wbif_low_to_high = if_low_to_high;
        last_if = last_if_only;
        }
    else if (IS_WBIF_PATH(first))
        {
        if_wbif_low_to_high = wbif_low_to_high;
        last_if = last_wbif;
        }
    else if (IS_NEW_WBIF_PATH(first))
        {
        if_wbif_low_to_high = wbif_new_low_to_high;
        last_if = last_wbif_new;
        }
    else
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
        return sts;
        }
        
    // Get the IF ranging level and use to select the ifpath level.
    // Try to make up for any rfpath level deficit by applying it
    // back to the if_range by making the loss greater(if more sensitive).
    coupler_gain = meas_vect_freq_resp_gain( freq );
    if_range_level = coupler_gain + rf_level_diff;

    // Get the first ifpath that is higher than the input level and save rfpath
    for ( i = last_if; i >= first_if; i-- )
        {
        ifpath = if_wbif_low_to_high[i];
        if (if_range_level <= if_vect_gains[ifpath] ) break;
        }

    // Now get the path with the ifpath and rfpath
    for ( i = last; i >= first; i-- )
        {
        *path = (RFP_MEASURE_PATHS) i;
        if ( (rfpath == meas_gain_path[i].get_path_id ( TYPE_RFPATH )) &&
             (ifpath == meas_gain_path[i].get_path_id ( TYPE_IFPATH )) )
            {
            break;
            }
        }
    
    return sts;
    }

/*-h- FLOAT meas_vect_freq_resp_gain( DOUBLE freq ) 
 * 
 *       freq - The frequency to get the gain at
 *
 *  This function returns the frequency-dependent gain in dB
 *  of the measure vector paths.  This is required because the coupler
 *  has such an extreme gain curve.
 *
 *  The IF gain curves are close enough for the 3ghz and 6ghz cards
 *  that the same curve can be used. 
 */
PRIVATE FLOAT  meas_vect_freq_resp_gain( DOUBLE freq )
    {
    // Characterized data
    DOUBLE lcl_freq_GHz[] = { 0.0003, 0.005,  0.01,  0.02,  0.05, 0.1,   0.2,   0.4,   0.6,  1.3,    2,  2.2,  3.3,  3.8,  4.9,   5.4,   5.7,    6.4 };
    FLOAT  lcl_gain_dB[]  = {    -67, -54.3, -44.9, -38.5, -32.7, -27, -22.4, -16.2, -12.8, -4.9, -0.8, -0.6, -0.8, -5.7, -7.3, -11.3, -15.6, -14.12 };
    
    DOUBLE freq_GHz;
    DOUBLE this_freq, prev_freq;
    FLOAT  this_gain, prev_gain, out_gain;
    
    FLOAT  safe_buffer_db = +3.0;
    WORD   i, num_freqs, num_gains;

    // Check number of array elems
    num_freqs = sizeof(lcl_freq_GHz)/sizeof(DOUBLE);
    num_gains = sizeof(lcl_gain_dB) /sizeof(FLOAT) ;
    if (num_gains != num_freqs)
        {
        printf("Error, Wrong number of array elements in file %s, Line %d\n", __FILE__, __LINE__);
        return -9999.0;
        }
    
    // Get the frequency in GHz.  This eases the curve-fit
    // and reduces roundoff error.
    freq_GHz = freq * 1.0e-9;

    // Loop until we bracket the frequency
    prev_freq = lcl_freq_GHz[0];
    prev_gain = lcl_gain_dB[0];
    this_freq = lcl_freq_GHz[1];  // quiet compiler
    this_gain = lcl_gain_dB[1];   // quiet compiler
    for (i = 1; i < num_freqs; i++)
        {
        this_freq = lcl_freq_GHz[i];
        this_gain = lcl_gain_dB[i];

        if (this_freq >= freq_GHz) break;
        else if (i+1 != num_freqs)  // Allows extrapolation
            {
            prev_freq = this_freq;
            prev_gain = this_gain;
            }
        }

    // Now interpolate to get the gain
    out_gain = d_f_interpolate( prev_freq, prev_gain, this_freq, this_gain, freq_GHz );
    
    // Add a buffer to account for variations in modules
    out_gain += safe_buffer_db;
    
    return ( (FLOAT)out_gain );
    }

RFP_HEAD_CARD_TYPE get_head_card_type( WORD hd, WORD port )
    {
    RFP_HEAD_CARD_TYPE typ;
    if (TRUE == is_6ghz_head_card( hd, port )) typ = RFP_6GHZ_HEAD_CARD;
    else                                       typ = RFP_3GHZ_HEAD_CARD;
    return typ;
    }

BOOL  is_6ghz_head_card ( WORD hd, WORD port )
    {
    LWORD sts = STS_OK;

    /* If the global inventory has not been received, just return
     * that the 6ghz card is not present.
     */
    if (NO == global_inventory_run)
        {
        return NO;
        }
    
    return  tm_inv_iu_elem_present ( hd, "rfp_6ghz_hd_card",port,&sts );
    }

/*-h- LWORD get_meas1_register_setting ( BOOL is_6ghz_card, MEAS1_META_SWITCH_TYPES typ ) 
 * 
 *       port - The port to check for the head card
 *       typ  - The register value to accomplish this
 */
LWORD meas1_reg ( BOOL is_6ghz_card, LWORD typ )
    {
    LWORD reg_val;

    switch ( typ )
        {
        case MEAS1_META_RESET         :   if (is_6ghz_card) return MEAS1_6GHZ_RESET;            else return MEAS1_RESET;  
        case MEAS1_META_DEFAULT       :   if (is_6ghz_card) return MEAS1_6GHZ_DEFAULT;          else return MEAS1_DEFAULT;
        case MEAS1_META_CHAN_MASK     :   if (is_6ghz_card) return MEAS1_6GHZ_CHAN_MASK;        else return MEAS1_CHAN_MASK;
        case MEAS1_META_CH0           :   if (is_6ghz_card) return MEAS1_6GHZ_CH0;              else return MEAS1_CH0; 
        case MEAS1_META_CH1           :   if (is_6ghz_card) return MEAS1_6GHZ_CH1;              else return MEAS1_CH1;   
        case MEAS1_META_CH2           :   if (is_6ghz_card) return MEAS1_6GHZ_CH2;              else return MEAS1_CH2;        
        case MEAS1_META_CH3           :   if (is_6ghz_card) return MEAS1_6GHZ_CH3;              else return MEAS1_CH3;         
        case MEAS1_META_PATH_MASK     :   if (is_6ghz_card) return MEAS1_6GHZ_PATH_MASK;        else return MEAS1_PATH_MASK; 
        case MEAS1_META_THRU          :   if (is_6ghz_card) return MEAS1_6GHZ_THRU;             else return MEAS1_THRU;        
        case MEAS1_META_ATTEN         :   if (is_6ghz_card) return MEAS1_6GHZ_ATTEN;            else return MEAS1_ATTEN;       
        case MEAS1_META_GAIN          :   if (is_6ghz_card) return MEAS1_6GHZ_GAIN;             else return MEAS1_GAIN;       
        case MEAS1_META_WBIF_MASK     :   if (is_6ghz_card) return MEAS1_6GHZ_WBIF_MASK;        else return 0;                
        case MEAS1_META_WBIF_SCM_PATH :   if (is_6ghz_card) return MEAS1_6GHZ_WBIF_SCM_PATH;    else return 0;                
        case MEAS1_META_WBIF_IF_PATH  :   if (is_6ghz_card) return MEAS1_6GHZ_WBIF_IF_PATH;     else return 0;                ;
        default: reg_val = 0; break;
        }
    return reg_val;
    }

/*-h- LWORD get_meas2_register_setting ( BOOL is_6ghz_card, MEAS2_META_SWITCH_TYPES typ ) 
 * 
 *       port - The port to check for the head card
 *       typ  - The register value to accomplish this
 */
LWORD meas2_reg ( BOOL is_6ghz_card, LWORD typ )
    {
    LWORD reg_val;

    switch ( typ )
        {
        case MEAS2_META_RESET              :   if (is_6ghz_card) return MEAS2_6GHZ_RESET;               else return MEAS2_RESET;
        case MEAS2_META_TEST               :   if (is_6ghz_card) return MEAS2_6GHZ_TEST;                else return MEAS2_TEST;               
        case MEAS2_META_MEASURE            :   if (is_6ghz_card) return MEAS2_6GHZ_MEASURE;             else return MEAS2_MEASURE;
        case MEAS2_META_LO_THRU            :   if (is_6ghz_card) return MEAS2_6GHZ_LO_THRU;             else return MEAS2_LO_THRU;
        case MEAS2_META_LO_ECL             :   if (is_6ghz_card) return 0;                              else return MEAS2_LO_ECL;
        case MEAS2_META_MEAS_GAIN_BIAS_ON  :   if (is_6ghz_card) return MEAS2_6GHZ_MEAS_GAIN_BIAS_ON;   else return MEAS2_MEAS_GAIN_BIAS_ON;
        case MEAS2_META_A2_ON              :   if (is_6ghz_card) return 0;                              else return MEAS2_A2_ON;                      
        case MEAS2_META_A11_ON             :   if (is_6ghz_card) return MEAS2_6GHZ_A11_ON;              else return MEAS2_A11_ON;
        case MEAS2_META_A3_ON              :   if (is_6ghz_card) return MEAS2_6GHZ_A3_ON;               else return MEAS2_A3_ON;
        case MEAS2_META_A9_ON              :   if (is_6ghz_card) return MEAS2_6GHZ_A9_ON;               else return MEAS2_A9_ON;
        case MEAS2_META_MEASURE_SETUP      :   if (is_6ghz_card) return MEAS2_6GHZ_MEASURE_SETUP;       else return MEAS2_MEASURE_SETUP;
        case MEAS2_META_PATH_MASK          :   if (is_6ghz_card) return MEAS2_6GHZ_PATH_MASK;           else return MEAS2_PATH_MASK;
        case MEAS2_META_THRU               :   if (is_6ghz_card) return MEAS2_6GHZ_THRU;                else return MEAS2_THRU;
        case MEAS2_META_ATTEN              :   if (is_6ghz_card) return MEAS2_6GHZ_ATTEN;               else return MEAS2_ATTEN;
        case MEAS2_META_GAIN               :   if (is_6ghz_card) return MEAS2_6GHZ_GAIN;                else return MEAS2_GAIN;
        case MEAS2_META_FREQ_MASK          :   if (is_6ghz_card) return MEAS2_6GHZ_FREQ_MASK;           else return 0;
        case MEAS2_META_FREQ_RESET         :   if (is_6ghz_card) return MEAS2_6GHZ_FREQ_RESET;          else return 0;
        case MEAS2_META_HI_FREQ            :   if (is_6ghz_card) return MEAS2_6GHZ_HI_FREQ;             else return 0;
        case MEAS2_META_LO_FREQ            :   if (is_6ghz_card) return MEAS2_6GHZ_LO_FREQ ;            else return 0;
        default: reg_val = 0; break;
        }
    return reg_val;
    }






