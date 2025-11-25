//////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// orig_nominal_data.cxx  --  
// 
//////////////////////////////////////////////////////////////////////
#include "rfmp_std_lib_includes.h"
#include "include/ltx_std.h"
#include "include/tm_dbx_lib.ph"
#include "include/tm_macros.h"
#include "include/rfmp_enum_strings.h"
#include "rfmp_calfactors.hxx"
#include "rfmp_orig_nominal_data.hxx"

// Used in arguments to add_nom_data()
#define TAB_SIZE_PTR(x,y) sizeof(x)/sizeof(x[0]),x,sizeof(y)/sizeof(y[0]),y                              
#define BULL 0.0

LWORD add_orig_characterized_data ( RFMP_CALFACTORS *cal, WORD hd,
                                    RFMP_CALFACTOR_SOURCE src )
    {
    RFMP_CALFACTOR_TAB tab;
    LWORD sts;
    BOOL is_qp_scm;
    WORD port1, port;
    WORD port2 = 1;  // This would only matter for twoport vector, which we do not do in nominals (yet)
    DOUBLE freq_list     [] = {0.3e+6, 1.e+6 , 20.e+6, 100.e+6, 200.e+6, 500.e+6,  1.0e+9, 1.5e+9, 2.0e+9, 2.25e+9, 2.5e+9, 2.75e+9, 3.0e+9, 3.3e+9 };
    DOUBLE freq_list_6ghz[] = {0.3e+6, 1.e+6 , 20.e+6, 100.e+6, 500.e+6,  1.0e+9,  1.5e+9, 2.0e+9, 2.5e+9,  3.0e+9, 4.0e+9,  5.0e+9, 5.8e+9, 6.4e+9 };
    DOUBLE if_freq_list  [] = {16000., 17000., 18000.,  19000.,  20000.,  21000.,  22000., 23000., 24000.,  25000., 26000.,  32000., 64000., 129000.};
    DOUBLE gen_lev_list  [] = {-130.0, -120.0, -110.0,  -100.0,   -90.0,   -80.0,   -70.0,  -60.0,  -50.0,   -40.0,  -30.0,   -20.0,  -10.0,    0.0 };
                              
    
    if ( src >= RFMP_NUM_CALFACTOR_SOURCES ) return RFMP_SW_FAULT;
    is_qp_scm = tm_inv_iu_elem_present ( hd, "rfmp_is_quad_port_scm",1,&sts );
    
    // RFMP QUAD DAC 'Paths' as a db increment
    //              Paths,              0.3,     1,    20,   100,   500,  1000,  1500,  2000,  2500,  3000,  4000,  5000,  5800,  6400,    Comments       
    //              =====               ===      =     ==    ===    ===    ===   ====   ====   ====   ====   ====   ====   ====   ====     ========                    
    FLOAT cal_QUAD_DAC_0_00_VOLT[] = { +1.0,  +1.0,  +1.0,  +1.0,  +1.0,  +1.0,  +1.0,  +1.0,  +1.0,  +1.0,  +1.0,  +1.0,  +1.0,  +1.0, };   
    FLOAT cal_QUAD_DAC_0_05_VOLT[] = { +0.8,  +0.8,  +0.8,  +0.8,  +0.8,  +0.8,  +0.8,  +0.8,  +0.8,  +0.8,  +0.8,  +0.8,  +0.8,  +0.8, };   
    FLOAT cal_QUAD_DAC_0_10_VOLT[] = { +0.6,  +0.6,  +0.6,  +0.6,  +0.6,  +0.6,  +0.6,  +0.6,  +0.6,  +0.6,  +0.6,  +0.6,  +0.6,  +0.6, };   
    FLOAT cal_QUAD_DAC_0_20_VOLT[] = { +0.4,  +0.4,  +0.4,  +0.4,  +0.4,  +0.4,  +0.4,  +0.4,  +0.4,  +0.4,  +0.4,  +0.4,  +0.4,  +0.4, };   
    FLOAT cal_QUAD_DAC_0_30_VOLT[] = { +0.2,  +0.2,  +0.2,  +0.2,  +0.2,  +0.2,  +0.2,  +0.2,  +0.2,  +0.2,  +0.2,  +0.2,  +0.2,  +0.2, };   
    FLOAT cal_QUAD_DAC_0_40_VOLT[] = {  0.0,   0.0,   0.0,   0.0,   0.0,   0.0,   0.0,   0.0,   0.0,   0.0,   0.0,   0.0,   0.0,   0.0, };   
    FLOAT cal_QUAD_DAC_0_50_VOLT[] = { -0.2,  -0.2,  -0.2,  -0.2,  -0.2,  -0.2,  -0.2,  -0.2,  -0.2,  -0.2,  -0.2,  -0.2,  -0.2,  -0.2, };   
    FLOAT cal_QUAD_DAC_0_70_VOLT[] = { -0.4,  -0.4,  -0.4,  -0.4,  -0.4,  -0.4,  -0.4,  -0.4,  -0.4,  -0.4,  -0.4,  -0.4,  -0.4,  -0.4, };   
    FLOAT cal_QUAD_DAC_1_00_VOLT[] = { -0.6,  -0.6,  -0.6,  -0.6,  -0.6,  -0.6,  -0.6,  -0.6,  -0.6,  -0.6,  -0.6,  -0.6,  -0.6,  -0.6, };   
    FLOAT cal_QUAD_DAC_2_00_VOLT[] = { -0.8,  -0.8,  -0.8,  -0.8,  -0.8,  -0.8,  -0.8,  -0.8,  -0.8,  -0.8,  -0.8,  -0.8,  -0.8,  -0.8, };   
    FLOAT cal_QUAD_DAC_5_00_VOLT[] = { -1.0,  -1.0,  -1.0,  -1.0,  -1.0,  -1.0,  -1.0,  -1.0,  -1.0,  -1.0,  -1.0,  -1.0,  -1.0,  -1.0, };   

    tab = RFMP_QUAD_PORT_SRC_CAL;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        cal->add_nom_data ( src, tab, hd, port, port2, RFMP_QUAD_DAC_0_00_VOLT, TAB_SIZE_PTR(freq_list_6ghz, cal_QUAD_DAC_0_00_VOLT ) ); 
        cal->add_nom_data ( src, tab, hd, port, port2, RFMP_QUAD_DAC_0_05_VOLT, TAB_SIZE_PTR(freq_list_6ghz, cal_QUAD_DAC_0_05_VOLT ) ); 
        cal->add_nom_data ( src, tab, hd, port, port2, RFMP_QUAD_DAC_0_10_VOLT, TAB_SIZE_PTR(freq_list_6ghz, cal_QUAD_DAC_0_10_VOLT ) ); 
        cal->add_nom_data ( src, tab, hd, port, port2, RFMP_QUAD_DAC_0_20_VOLT, TAB_SIZE_PTR(freq_list_6ghz, cal_QUAD_DAC_0_20_VOLT ) ); 
        cal->add_nom_data ( src, tab, hd, port, port2, RFMP_QUAD_DAC_0_30_VOLT, TAB_SIZE_PTR(freq_list_6ghz, cal_QUAD_DAC_0_30_VOLT ) ); 
        cal->add_nom_data ( src, tab, hd, port, port2, RFMP_QUAD_DAC_0_40_VOLT, TAB_SIZE_PTR(freq_list_6ghz, cal_QUAD_DAC_0_40_VOLT ) ); 
        cal->add_nom_data ( src, tab, hd, port, port2, RFMP_QUAD_DAC_0_50_VOLT, TAB_SIZE_PTR(freq_list_6ghz, cal_QUAD_DAC_0_50_VOLT ) ); 
        cal->add_nom_data ( src, tab, hd, port, port2, RFMP_QUAD_DAC_0_70_VOLT, TAB_SIZE_PTR(freq_list_6ghz, cal_QUAD_DAC_0_70_VOLT ) ); 
        cal->add_nom_data ( src, tab, hd, port, port2, RFMP_QUAD_DAC_1_00_VOLT, TAB_SIZE_PTR(freq_list_6ghz, cal_QUAD_DAC_1_00_VOLT ) ); 
        cal->add_nom_data ( src, tab, hd, port, port2, RFMP_QUAD_DAC_2_00_VOLT, TAB_SIZE_PTR(freq_list_6ghz, cal_QUAD_DAC_2_00_VOLT ) ); 
        cal->add_nom_data ( src, tab, hd, port, port2, RFMP_QUAD_DAC_5_00_VOLT, TAB_SIZE_PTR(freq_list_6ghz, cal_QUAD_DAC_5_00_VOLT ) ); 
        }
    
    // ONETONE
    //                   Paths,                0.3,     1,    20,   100,   200,   500,  1000,  1500,  2000,  2250,  2500,  2750,  3000,  3300,    Comments                    
    //                   =====                 ===      =     ==    ===    ===    ===   ====   ====   ====   ====   ====   ====   ====   ====     ========                    
    FLOAT cal_SRC_1T_RF_THRU_THRU_PA   [] = { BULL,  BULL, +22.4, +21.5, +20.3, +18.3, +16.9, +18.6, +18.1, +18.2, +18.2, +16.3, +14.2, +13.7};   // Characterized            
    FLOAT cal_SRC_1T_RF_ATTN_THRU_PA   [] = { BULL,  BULL, +02.2, +01.4, +00.4, -01.6, -03.1, -01.2, -02.1, -01.4, -01.2, -03.2, -04.9, -05.8};   // Characterized            
    FLOAT cal_SRC_1T_RF_THRU_THRU_AMP  [] = {+13.2, +14.0, +12.5, +09.9, +08.6, +05.6, +03.9, +05.3, +06.5, +05.7, +04.5, +02.7, +01.8, +01.9};   // Characterized            
    FLOAT cal_SRC_1T_RF_ATTN_THRU_AMP  [] = {-06.8, -06.1, -07.7, -10.1, -11.3, -14.3, -16.0, -14.5, -13.6, -13.9, -14.8, -16.9, -17.3, -17.3};   // Characterized            
    FLOAT cal_SRC_1T_RF_THRU_THRU_ATTN [] = {-24.5, -23.8, -27.7, -30.6, -31.8, -33.7, -34.4, -33.5, -32.4, -32.7, -33.4, -35.3, -35.8, -36.0};   // Characterized            
    FLOAT cal_SRC_1T_RF_ATTN_THRU_ATTN [] = {-44.8, -44.1, -48.0, -50.6, -51.8, -53.7, -54.3, -52.9, -52.9, -53.2, -53.7, -55.4, -52.5, -56.0};   // Characterized            
    FLOAT cal_SRC_1T_AUX_THRU_THRU_AMP [] = {+13.6, +14.2, +12.6, +09.9, +08.8, +05.7, +04.2, +06.3, +06.9, +06.6, +05.8, +05.7, +02.7, +02.7};   // Characterized            
    FLOAT cal_SRC_1T_AUX_ATTN_THRU_AMP [] = {-06.2, -05.8, -07.6, -09.9, -11.1, -14.2, -15.7, -13.5, -12.9, -13.4, -14.2, -13.7, -15.8, -16.6};   // Characterized            
    FLOAT cal_SRC_1T_AUX_THRU_THRU_ATTN[] = {-24.3, -23.6, -27.0, -30.1, -31.3, -33.2, -33.8, -32.7, -31.8, -31.8, -32.2, -32.2, -34.4, -34.8};   // Characterized            
    FLOAT cal_SRC_1T_AUX_ATTN_THRU_ATTN[] = {-44.5, -43.9, -47.5, -50.1, -51.3, -53.2, -53.8, -52.9, -51.6, -51.9, -52.5, -50.7, -52.6, -53.2};   // Characterized            


    // ONETONE 6GHZ
    //                   Paths,                     0.3,     1,    20,   100,   500,  1000,  1500,  2000,  2500,  3000,  4000,  5000,  5800,  6400,    Comments                    
    //                   =====                      ===      =     ==    ===    ===    ===   ====   ====   ====   ====   ====   ====   ====   ====     ========                    
    FLOAT cal_6ghz_SRC_1T_RF_THRU_THRU_PA   [] = { BULL,  BULL, +29.6, +29.6, +24.1, +21.8, +18.6, +20.7, +22.4, +19.8, +20.8, +11.6, +05.2, -06.8 }; // Characterized            
    FLOAT cal_6ghz_SRC_1T_RF_ATTN_THRU_PA   [] = { BULL,  BULL, +09.6, +09.6, +04.2, +02.0, -01.3, +00.8, +03.1, +02.4, +01.6, -07.3, -13.5, -25.2 }; // Characterized            
    FLOAT cal_6ghz_SRC_1T_RF_THRU_THRU_AMP  [] = {-14.1, +00.3, +14.4, +11.6, +05.3, +02.5, -01.5, +01.1, +03.0, +00.5, +00.3, -11.5, -13.4, -24.4 }; // Characterized            
    FLOAT cal_6ghz_SRC_1T_RF_ATTN_THRU_AMP  [] = {-34.1, -19.7, -05.8, -08.6, -14.7, -17.4, -21.5, -18.6, -16.6, -17.2, -18.4, -31.9, -32.3, -42.2 }; // Characterized            
    FLOAT cal_6ghz_SRC_1T_RF_THRU_THRU_ATTN [] = {-39.8, -30.1, -20.6, -23.5, -29.0, -31.2, -33.7, -31.9, -29.6, -32.2, -31.1, -39.0, -42.2, -52.2 }; // Characterized            
    FLOAT cal_6ghz_SRC_1T_RF_ATTN_THRU_ATTN [] = {-59.8, -50.5, -40.9, -43.6, -48.9, -50.9, -53.6, -50.8, -49.7, -51.0, -49.4, -52.6, -63.5, -73.4 }; // Characterized            
    FLOAT cal_6ghz_SRC_1T_AUX_THRU_THRU_AMP [] = {-14.1, -01.0, +14.6, +11.6, +05.1, +02.1, -02.0, +00.2, +01.2, -00.7, -03.6, -11.3, -22.7, -36.0 }; // Characterized            
    FLOAT cal_6ghz_SRC_1T_AUX_ATTN_THRU_AMP [] = {-34.1, -21.0, -05.9, -08.8, -15.1, -18.1, -22.1, -20.0, -18.4, -20.8, -25.4, -30.8, -44.1, -56.1 }; // Characterized            
    FLOAT cal_6ghz_SRC_1T_AUX_THRU_THRU_ATTN[] = {-39.8, -31.3, -19.9, -23.4, -29.1, -31.8, -35.0, -33.5, -32.3, -34.5, -36.1, -43.6, -52.4, -64.2 }; // Characterized            
    FLOAT cal_6ghz_SRC_1T_AUX_ATTN_THRU_ATTN[] = {-59.8, -51.7, -40.4, -43.7, -49.3, -52.0, -55.2, -54.0, -51.9, -52.8, -57.6, -61.6, -65.1, -83.0 }; // Characterized            

    tab = RFMP_SRC_ONETONE;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        if (is_qp_scm) port1 = port;
        else           port1 = rfmp_quad_port_to_tm_chan_map( port );
        
        if (FALSE == is_6ghz_head_card ( hd, rfmp_quad_port_to_tm_chan_map( port ) ))
            {
            cal->add_nom_data( src, tab, hd, port1, port2, RF_THRU_THRU_PA   , TAB_SIZE_PTR(freq_list, cal_SRC_1T_RF_THRU_THRU_PA    ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_ATTN_THRU_PA   , TAB_SIZE_PTR(freq_list, cal_SRC_1T_RF_ATTN_THRU_PA    ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_THRU_THRU_AMP  , TAB_SIZE_PTR(freq_list, cal_SRC_1T_RF_THRU_THRU_AMP   ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_ATTN_THRU_AMP  , TAB_SIZE_PTR(freq_list, cal_SRC_1T_RF_ATTN_THRU_AMP   ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_THRU_THRU_ATTN , TAB_SIZE_PTR(freq_list, cal_SRC_1T_RF_THRU_THRU_ATTN  ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_ATTN_THRU_ATTN , TAB_SIZE_PTR(freq_list, cal_SRC_1T_RF_ATTN_THRU_ATTN  ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_THRU_THRU_AMP , TAB_SIZE_PTR(freq_list, cal_SRC_1T_AUX_THRU_THRU_AMP  ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_ATTN_THRU_AMP , TAB_SIZE_PTR(freq_list, cal_SRC_1T_AUX_ATTN_THRU_AMP  ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_THRU_THRU_ATTN, TAB_SIZE_PTR(freq_list, cal_SRC_1T_AUX_THRU_THRU_ATTN ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_ATTN_THRU_ATTN, TAB_SIZE_PTR(freq_list, cal_SRC_1T_AUX_ATTN_THRU_ATTN ) ); 
            }
        else
            {
            cal->add_nom_data( src, tab, hd, port1, port2, RF_THRU_THRU_PA   , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_RF_THRU_THRU_PA    ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_ATTN_THRU_PA   , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_RF_ATTN_THRU_PA    ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_THRU_THRU_AMP  , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_RF_THRU_THRU_AMP   ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_ATTN_THRU_AMP  , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_RF_ATTN_THRU_AMP   ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_THRU_THRU_ATTN , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_RF_THRU_THRU_ATTN  ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_ATTN_THRU_ATTN , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_RF_ATTN_THRU_ATTN  ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_THRU_THRU_AMP , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_AUX_THRU_THRU_AMP  ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_ATTN_THRU_AMP , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_AUX_ATTN_THRU_AMP  ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_THRU_THRU_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_AUX_THRU_THRU_ATTN ) ); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_ATTN_THRU_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_AUX_ATTN_THRU_ATTN ) ); 
            }
        }
                                                                                                                                                       
                                                                                                                                      
    // TWOTONE,  ,  ,                                                       dB gain Calfactor at MHz
    //                   Paths,                 0.3,     1,    20,   100,   200,   500,  1000,  1500,  2000,  2250,  2500,  2750,  3000,  3300,   Comments                    
    //                   =====                  ===      =     ==    ===    ===    ===   ====   ====   ====   ====   ====   ====   ====   ====    ========                    
    FLOAT cal_SRC_2T_RF_THRU_COMB_PA   [] = {  BULL,  BULL, +16.8, +15.8, +14.6, +12.2, +11.1, +13.3, +12.3, +12.9, +13.1, +10.2, +07.5, +06.2}; // Characterized
    FLOAT cal_SRC_2T_RF_ATTN_COMB_PA   [] = {  BULL,  BULL, -03.2, -04.2, -05.4, -07.8, -08.9, -06.7, -07.7, -07.1, -06.9, -09.8, -12.5, -13.8}; // 2T_RF_THRU_COMB_PA - 20dB
    FLOAT cal_SRC_2T_RF_THRU_COMB_AMP  [] = { +08.4, +09.3, +07.7, +04.2, +02.8, -00.5, -01.9, -00.4, +00.8, +00.5, -00.4, -03.6, -05.0, -05.4}; // Characterized
    FLOAT cal_SRC_2T_RF_ATTN_COMB_AMP  [] = { -11.6, -10.8, -12.4, -15.8, -17.2, -20.5, -21.9, -20.4, -19.2, -19.6, -20.4, -23.6, -25.0, -25.4}; // 2T_RF_THRU_COMB_AMP - 20dB
    FLOAT cal_SRC_2T_RF_THRU_COMB_ATTN [] = { -30.5, -29.8, -33.7, -36.6, -37.8, -39.7, -40.4, -39.5, -38.4, -38.7, -39.4, -41.3, -41.8, -42.0}; // Characterized/Derived -6.0 dB for comb 
    FLOAT cal_SRC_2T_RF_ATTN_COMB_ATTN [] = { -50.8, -50.1, -54.0, -56.6, -57.8, -59.7, -60.3, -58.9, -58.9, -59.2, -59.7, -61.4, -58.5, -62.0}; // Characterized/Derived -6.0 dB for comb 

    FLOAT cal_SRC_2T_AUX_THRU_COMB_PA  [] = {  BULL,  BULL, +16.5, +15.5, +14.2, +11.9, +10.7, +12.3, +11.8, +11.4, +11.7, +10.3, +07.0, +07.3}; // Same as RF_THRU_COMB_PA  
    FLOAT cal_SRC_2T_AUX_ATTN_COMB_PA  [] = {  BULL,  BULL, -03.5, -04.5, -05.8, -08.2, -09.3, -07.7, -08.3, -08.6, -08.3, -09.8, -13.0, -12.7}; // Characterized
    FLOAT cal_SRC_2T_AUX_THRU_COMB_AMP [] = { +08.3, +09.0, +07.4, +03.9, +02.4, -00.7, -02.2, -01.4, +00.1, -01.1, -01.7, -03.7, -05.5, -04.4}; // Characterized/Derived -6.0 dB for comb 
    FLOAT cal_SRC_2T_AUX_ATTN_COMB_AMP [] = { -12.2, -11.8, -13.6, -15.9, -17.1, -20.2, -21.7, -19.5, -18.9, -19.4, -20.2, -19.7, -21.8, -22.6}; // Characterized
    FLOAT cal_SRC_2T_AUX_THRU_COMB_ATTN[] = { -30.3, -29.6, -33.0, -36.1, -37.3, -39.2, -39.8, -38.7, -37.8, -37.8, -38.2, -38.2, -40.4, -40.8}; // Characterized/Derived -6.0 dB for comb 
    FLOAT cal_SRC_2T_AUX_ATTN_COMB_ATTN[] = { -50.5, -49.9, -53.5, -56.1, -57.3, -59.2, -59.8, -58.9, -57.6, -57.9, -58.5, -56.7, -58.6, -59.2}; // Characterized

    
    // TWOTONE 6GHz
    //                   Paths,                      0.3,     1,    20,   100,   500,  1000,  1500,  2000,  2500,  3000,  4000,  5000,  5800,  6400,    Comments                    
    //                   =====                       ===      =     ==    ===    ===    ===   ====   ====   ====   ====   ====   ====   ====   ====    ========                    
    FLOAT cal_6ghz_SRC_2T_RF_THRU_COMB_PA   [] = {  BULL,  BULL, +24.0, +24.0, +17.7, +15.7, +12.8, +14.5, +16.6, +12.3, +14.2, +03.6, +00.2, -12.6 }; // Characterized
    FLOAT cal_6ghz_SRC_2T_RF_ATTN_COMB_PA   [] = {  BULL,  BULL, +04.0, +04.0, -02.3, -04.3, -07.2, -05.5, -03.4, -07.7, -05.8, -16.4, -19.8, -32.6 }; // Above -20dB for ATTN
    FLOAT cal_6ghz_SRC_2T_RF_THRU_COMB_AMP  [] = { -20.1, -04.8, +08.9, +06.0, -00.9, -03.6, -07.0, -05.1, -02.7, -07.0, -06.6, -18.9, -18.8, -29.7 }; // Characterized       
    FLOAT cal_6ghz_SRC_2T_RF_ATTN_COMB_AMP  [] = { -40.1, -24.8, -11.1, -14.0, -20.9, -23.6, -27.0, -25.1, -22.7, -27.0, -26.6, -38.9, -38.8, -49.7 }; // Above -20dB for ATTN
    FLOAT cal_6ghz_SRC_2T_RF_THRU_COMB_ATTN [] = { -45.8, -35.4, -26.3, -29.0, -35.3, -37.4, -39.4, -37.5, -35.6, -39.2, -37.1, -53.2, -47.5, -57.5 }; // Characterized       
    FLOAT cal_6ghz_SRC_2T_RF_ATTN_COMB_ATTN [] = { -65.8, -55.4, -46.3, -49.0, -55.3, -57.4, -59.4, -57.5, -55.6, -59.2, -57.1, -73.2, -67.5, -77.5 }; // Above -20dB for ATTN
    FLOAT cal_6ghz_SRC_2T_AUX_THRU_COMB_PA  [] = {  BULL,  BULL, +23.5, +23.5, +16.9, +14.2, +11.2, +12.9, +13.3, +12.1, +10.4, -02.8, -07.7, -16.0 }; // Characterized       
    FLOAT cal_6ghz_SRC_2T_AUX_ATTN_COMB_PA  [] = {  BULL,  BULL, +03.5, +03.5, -03.1, -05.8, -08.8, -07.1, -06.7, -07.9, -09.6, -22.8, -27.7, -39.0 }; // Above -20dB for ATTN
    FLOAT cal_6ghz_SRC_2T_AUX_THRU_COMB_AMP [] = { -20.1, -06.9, +08.3, +05.4, -02.0, -05.0, -08.8, -06.6, -05.9, -07.7, -10.5, -25.4, -27.3, -41.9 }; // Characterized       
    FLOAT cal_6ghz_SRC_2T_AUX_ATTN_COMB_AMP [] = { -40.1, -26.9, -11.7, -14.6, -22.0, -25.0, -28.8, -26.6, -25.9, -27.7, -30.5, -45.4, -47.3, -61.9 }; // Above -20dB for ATTN
    FLOAT cal_6ghz_SRC_2T_AUX_THRU_COMB_ATTN[] = { -45.8, -37.5, -26.8, -29.6, -36.0, -38.7, -42.0, -39.1, -37.9, -40.8, -43.3, -47.9, -50.4, -67.5 }; // Characterized       
    FLOAT cal_6ghz_SRC_2T_AUX_ATTN_COMB_ATTN[] = { -65.8, -57.5, -46.8, -49.6, -56.0, -58.7, -62.0, -59.1, -57.9, -60.8, -63.3, -67.9, -70.4, -87.5 }; // Above -20dB for ATTN

    tab = RFMP_SRC_TWOTONE;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        if (is_qp_scm) port1 = port;
        else           port1 = rfmp_quad_port_to_tm_chan_map( port );
        
        if (FALSE == is_6ghz_head_card ( hd, rfmp_quad_port_to_tm_chan_map( port ) ))
            {
            cal->add_nom_data( src, tab, hd, port1, port2, RF_THRU_COMB_PA    , TAB_SIZE_PTR(freq_list, cal_SRC_2T_RF_THRU_COMB_PA   )); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_ATTN_COMB_PA    , TAB_SIZE_PTR(freq_list, cal_SRC_2T_RF_ATTN_COMB_PA   )); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_THRU_COMB_AMP   , TAB_SIZE_PTR(freq_list, cal_SRC_2T_RF_THRU_COMB_AMP  )); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_ATTN_COMB_AMP   , TAB_SIZE_PTR(freq_list, cal_SRC_2T_RF_ATTN_COMB_AMP  )); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_THRU_COMB_ATTN  , TAB_SIZE_PTR(freq_list, cal_SRC_2T_RF_THRU_COMB_ATTN )); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_ATTN_COMB_ATTN  , TAB_SIZE_PTR(freq_list, cal_SRC_2T_RF_ATTN_COMB_ATTN )); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_THRU_COMB_PA   , TAB_SIZE_PTR(freq_list, cal_SRC_2T_AUX_THRU_COMB_PA  )); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_ATTN_COMB_PA   , TAB_SIZE_PTR(freq_list, cal_SRC_2T_AUX_ATTN_COMB_PA  )); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_THRU_COMB_AMP  , TAB_SIZE_PTR(freq_list, cal_SRC_2T_AUX_THRU_COMB_AMP )); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_ATTN_COMB_AMP  , TAB_SIZE_PTR(freq_list, cal_SRC_2T_AUX_ATTN_COMB_AMP )); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_THRU_COMB_ATTN , TAB_SIZE_PTR(freq_list, cal_SRC_2T_AUX_THRU_COMB_ATTN)); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_ATTN_COMB_ATTN , TAB_SIZE_PTR(freq_list, cal_SRC_2T_AUX_ATTN_COMB_ATTN)); 
            }
        else
            {
            cal->add_nom_data( src, tab, hd, port1, port2, RF_THRU_COMB_PA    , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_RF_THRU_COMB_PA   )); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_ATTN_COMB_PA    , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_RF_ATTN_COMB_PA   )); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_THRU_COMB_AMP   , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_RF_THRU_COMB_AMP  )); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_ATTN_COMB_AMP   , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_RF_ATTN_COMB_AMP  )); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_THRU_COMB_ATTN  , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_RF_THRU_COMB_ATTN )); 
            cal->add_nom_data( src, tab, hd, port1, port2, RF_ATTN_COMB_ATTN  , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_RF_ATTN_COMB_ATTN )); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_THRU_COMB_PA   , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_AUX_THRU_COMB_PA  )); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_ATTN_COMB_PA   , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_AUX_ATTN_COMB_PA  )); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_THRU_COMB_AMP  , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_AUX_THRU_COMB_AMP )); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_ATTN_COMB_AMP  , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_AUX_ATTN_COMB_AMP )); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_THRU_COMB_ATTN , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_AUX_THRU_COMB_ATTN)); 
            cal->add_nom_data( src, tab, hd, port1, port2, AUX_ATTN_COMB_ATTN , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_AUX_ATTN_COMB_ATTN)); 
            }
        }

    // MEASURE 
    //                   Paths,               0.3,     1,    20,   100,   200,   500,  1000,  1500,  2000,  2250,  2500,  2750,  3000,  3300,   Comments                    
    //                   =====                ===      =     ==    ===    ===    ===   ====   ====   ====   ====   ====   ====   ====   ====    ========                    
    FLOAT cal_MEAS_SUB_SCAL_ATTN_ATTN[] = { -26.0, -25.6, -24.9, -27.0, -28.0, -27.2, -26.0, -25.0, -26.4, -26.8, -27.8, -28.8, -32.0, -35.0};  // Characterized
    FLOAT cal_MEAS_SUB_SCAL_ATTN_THRU[] = { -05.8, -05.4, -04.8, -07.1, -08.1, -07.4, -06.0, -05.1, -06.2, -07.2, -08.5, -09.2, -12.6, -16.4};  // Characterized
    FLOAT cal_MEAS_SUB_SCAL_ATTN_GAIN[] = { +11.4, +12.1, +13.2, +11.7, +11.0, +12.7, +14.8, +15.7, +15.0, +14.3, +13.2, +11.5, +07.5, +05.3};  // Derived      
    FLOAT cal_MEAS_SUB_SCAL_THRU_ATTN[] = { -06.0, -05.6, -05.0, -07.1, -08.1, -07.4, -06.1, -05.0, -06.6, -07.0, -08.0, -09.3, -13.4, -15.8};  // Derived      
    FLOAT cal_MEAS_SUB_SCAL_THRU_THRU[] = { +14.2, +14.6, +15.2, +12.8, +11.8, +12.5, +13.9, +14.9, +13.6, +12.7, +11.3, +10.2, +06.1, +02.9};  // Characterized
    FLOAT cal_MEAS_SUB_SCAL_THRU_GAIN[] = { +31.4, +32.1, +33.1, +31.6, +30.9, +32.6, +34.8, +35.7, +34.9, +34.2, +33.0, +30.9, +26.1, +24.5};  // Characterized
    FLOAT cal_MEAS_SUB_SCAL_GAIN_ATTN[] = { +24.9, +26.0, +28.1, +26.5, +25.7, +27.0, +28.6, +29.7, +29.4, +29.3, +28.4, +27.2, +23.5, +20.8};  // Derived      
    FLOAT cal_MEAS_SUB_SCAL_GAIN_THRU[] = { +45.1, +46.3, +48.3, +46.4, +45.6, +46.9, +48.5, +49.6, +49.6, +49.0, +47.6, +46.8, +43.0, +39.4};  // Characterized
    FLOAT cal_MEAS_SUB_SCAL_GAIN_GAIN[] = { +62.3, +63.7, +66.3, +65.2, +64.8, +67.0, +69.4, +70.3, +70.7, +70.4, +69.2, +67.4, +63.2, +60.8};  // Characterized
                                                                                                                                            
    FLOAT cal_MEAS_SUB_INCI_THRU_ATTN[] = { -81.0, -76.1, -49.3, -36.8, -31.6, -23.0, -16.1, -11.2, -09.5, -08.4, -08.2, -08.3, -10.3, -11.0};  //  Derived       
    FLOAT cal_MEAS_SUB_INCI_THRU_THRU[] = { -59.6, -55.2, -28.4, -16.9, -11.8, -03.1, +03.9, +08.7, +10.7, +11.3, +11.2, +11.3, +09.6, +07.1};  //  Characterized
    FLOAT cal_MEAS_SUB_INCI_THRU_GAIN[] = { -42.6, -37.7, -10.6, +02.0, +07.4, +17.0, +24.8, +29.6, +31.9, +32.8, +32.9, +32.0, +29.5, +28.6};  //  Characterized  
    FLOAT cal_MEAS_SUB_INCI_GAIN_ATTN[] = { -61.3, -55.8, -28.1, -15.2, -09.8, -01.1, +04.7, +08.4, +10.3, +10.7, +10.7, +10.9, +08.8, +07.7};  //  Derived
    FLOAT cal_MEAS_SUB_INCI_GAIN_THRU[] = { -39.8, -35.0, -07.1, +04.7, +10.1, +18.8, +24.8, +28.4, +30.5, +30.5, +30.1, +30.5, +28.6, +25.8};  //  Derived
    FLOAT cal_MEAS_SUB_INCI_GAIN_GAIN[] = { -22.8, -17.5, +10.7, +23.6, +29.2, +38.9, +45.6, +49.2, +51.8, +52.0, +51.8, +51.1, +48.5, +47.2};  //  Characterized  
                                                                                                                                            
    FLOAT cal_MEAS_SUB_REFL_THRU_ATTN[] = { -79.2, -74.5, -50.1, -37.8, -32.8, -24.7, -18.8, -14.9, -14.3, -13.8, -13.9, -14.4, -17.0, -18.4};  //  Derived       
    FLOAT cal_MEAS_SUB_REFL_THRU_THRU[] = { -60.6, -56.0, -29.1, -17.9, -12.9, -04.9, +01.2, +05.0, +05.9, +06.0, +05.5, +05.2, +02.8, -00.2};  //  Characterized
    FLOAT cal_MEAS_SUB_REFL_THRU_GAIN[] = { -43.4, -38.5, -11.4, +01.0, +06.2, +15.2, +22.0, +25.8, +27.2, +27.5, +27.2, +25.8, +22.8, +21.2};  //  Characterized  
    FLOAT cal_MEAS_SUB_REFL_GAIN_ATTN[] = { -59.1, -54.1, -28.9, -16.2, -11.0, -02.9, +02.0, +04.7, +05.6, +05.4, +04.9, +04.8, +02.0, +00.3};  //  Derived
    FLOAT cal_MEAS_SUB_REFL_GAIN_THRU[] = { -40.5, -35.6, -07.9, +03.7, +08.9, +17.0, +22.0, +24.6, +25.8, +25.1, +24.3, +24.4, +21.9, +18.4};  //  Derived
    FLOAT cal_MEAS_SUB_REFL_GAIN_GAIN[] = { -23.3, -18.1, +09.9, +22.6, +28.0, +37.1, +42.9, +45.5, +47.0, +46.7, +46.0, +45.0, +41.8, +39.9};  //  Characterized


    // MEASURE 6GHz  -- 
    //                   Paths,                    0.3,     1,    20,   100,   500,  1000,  1500,  2000,  2500,  3000,  4000,  5000,  5800,  6400,    Comments                    
    //                   =====                     ===      =     ==    ===    ===    ===   ====   ====   ====   ====   ====   ====   ====   ====    ========                    
    FLOAT cal_6ghz_MEAS_SUB_SCAL_ATTN_ATTN[] = { -35.3, -29.1, -26.4, -27.7, -29.6, -30.4, -30.5, -30.3, -29.3, -31.1, -41.5, -42.6, -39.7, -48.1 };  //  Characterized
    FLOAT cal_6ghz_MEAS_SUB_SCAL_ATTN_THRU[] = { -12.5, -08.7, -06.2, -07.8, -09.6, -10.7, -10.9, -10.4, -10.0, -11.6, -20.4, -23.9, -23.8, -39.0 };  //  Characterized
    FLOAT cal_6ghz_MEAS_SUB_SCAL_ATTN_GAIN[] = {  -7.0, +05.6, +09.7, +09.0, +07.6, +06.2, +04.9, +04.3, +05.3, +03.6, -06.0, -07.8, -09.5, -24.4 };  //  Characterized
    FLOAT cal_6ghz_MEAS_SUB_SCAL_THRU_ATTN[] = { -15.1, -08.9, -06.3, -07.6, -09.6, -10.5, -10.7, -11.0, -10.0, -11.9, -23.9, -25.3, -28.0, -31.5 };  //  Derived
    FLOAT cal_6ghz_MEAS_SUB_SCAL_THRU_THRU[] = {  +7.7, +11.6, +14.0, +12.3, +10.4, +09.3, +09.0, +08.9, +09.3, +07.6, -02.7, -06.6, -12.0, -22.4 };  //  Derived
    FLOAT cal_6ghz_MEAS_SUB_SCAL_THRU_GAIN[] = { +13.2, +25.8, +29.9, +29.1, +27.7, +26.2, +24.7, +23.6, +24.6, +22.8, +11.6, +09.5, +02.2, -07.8 };  //  Characterized
    FLOAT cal_6ghz_MEAS_SUB_SCAL_GAIN_ATTN[] = {  +5.0, +23.2, +29.3, +28.2, +25.8, +23.7, +22.2, +20.7, +19.9, +18.0, +05.8, +07.0, +03.1, +03.7 };  //  Derived
    FLOAT cal_6ghz_MEAS_SUB_SCAL_GAIN_THRU[] = { +27.8, +43.6, +49.2, +47.9, +45.7, +43.3, +41.8, +40.6, +39.2, +37.5, +27.1, +25.6, +18.9, +10.2 };  //  Characterized
    FLOAT cal_6ghz_MEAS_SUB_SCAL_GAIN_GAIN[] = { +34.4, +58.0, +65.4, +64.9, +63.0, +60.3, +57.6, +55.3, +54.4, +52.7, +41.3, +41.8, +33.3, +27.4 };  //  Characterized

    FLOAT cal_6ghz_MEAS_SUB_INCI_THRU_ATTN[] = { -81.0, -81.0, -60.5, -48.0, -36.3, -31.7, -29.0, -26.2, -24.4, -24.7, -31.3, -33.1, -39.8, -39.6 };  //  Derived       
    FLOAT cal_6ghz_MEAS_SUB_INCI_THRU_THRU[] = { -68.6, -68.6, -39.9, -27.5, -16.3, -12.0, -09.4, -06.5, -05.0, -05.3, -10.5, -14.1, -25.7, -25.7 };  //  Characterized
    FLOAT cal_6ghz_MEAS_SUB_INCI_THRU_GAIN[] = { -57.6, -57.6, -24.2, -11.4, +00.2, +04.0, +05.1, +06.7, +08.6, +08.8, +03.6, +01.9, -11.4, -10.1 };  //  Characterized  
    FLOAT cal_6ghz_MEAS_SUB_INCI_GAIN_ATTN[] = { -60.9, -60.9, -39.4, -26.6, -15.2, -11.9, -10.9, -10.0, -09.3, -10.7, -18.6, -21.4, -28.0, -27.7 };  //  Derived
    FLOAT cal_6ghz_MEAS_SUB_INCI_GAIN_THRU[] = { -48.4, -48.4, -18.8, -06.2, +04.7, +07.8, +08.8, +09.8, +10.1, +08.8, +02.2, -02.4, -11.9, -13.8 };  //  Derived
    FLOAT cal_6ghz_MEAS_SUB_INCI_GAIN_GAIN[] = { -37.5, -37.5, -03.1, +10.0, +21.3, +23.8, +23.3, +22.9, +23.7, +22.8, +16.4, +13.5, +02.4, +01.8 };  //  Characterized
    
    FLOAT cal_6ghz_MEAS_SUB_REFL_THRU_ATTN[] = { -81.0, -81.0, -60.5, -48.0, -36.3, -31.7, -29.0, -26.2, -24.4, -24.7, -31.3, -33.1, -39.8, -39.6 };  //  Derived       
    FLOAT cal_6ghz_MEAS_SUB_REFL_THRU_THRU[] = { -68.6, -68.6, -39.9, -27.5, -16.3, -12.0, -09.4, -06.5, -05.0, -05.3, -10.5, -14.1, -25.7, -25.7 };  //  Characterized
    FLOAT cal_6ghz_MEAS_SUB_REFL_THRU_GAIN[] = { -57.6, -57.6, -24.2, -11.4, +00.2, +04.0, +05.1, +06.7, +08.6, +08.8, +03.6, +01.9, -11.4, -10.1 };  //  Characterized  
    FLOAT cal_6ghz_MEAS_SUB_REFL_GAIN_ATTN[] = { -60.9, -60.9, -39.4, -26.6, -15.2, -11.9, -10.9, -10.0, -09.3, -10.7, -18.6, -21.4, -28.0, -27.7 };  //  Derived
    FLOAT cal_6ghz_MEAS_SUB_REFL_GAIN_THRU[] = { -48.4, -48.4, -18.8, -06.2, +04.7, +07.8, +08.8, +09.8, +10.1, +08.8, +02.2, -02.4, -11.9, -13.8 };  //  Derived
    FLOAT cal_6ghz_MEAS_SUB_REFL_GAIN_GAIN[] = { -37.5, -37.5, -03.1, +10.0, +21.3, +23.8, +23.3, +22.9, +23.7, +22.8, +16.4, +13.5, +02.4, +01.8 };  //  Characterized
    
    tab = RFMP_MEAS_SUB;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        if (is_qp_scm) port1 = port;
        else           port1 = rfmp_quad_port_to_tm_chan_map( port );
        
        if (FALSE == is_6ghz_head_card ( hd, rfmp_quad_port_to_tm_chan_map( port )) )
            {
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_ATTN_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_ATTN_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_ATTN_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_ATTN_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_ATTN_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_ATTN_GAIN ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_THRU_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_THRU_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_THRU_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_THRU_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_THRU_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_THRU_GAIN ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_GAIN_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_GAIN_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_GAIN_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_GAIN_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_GAIN_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_GAIN_GAIN ));
            cal->add_nom_data( src, tab, hd, port1, port2, INCI_THRU_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_INCI_THRU_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, INCI_THRU_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_INCI_THRU_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, INCI_THRU_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_INCI_THRU_GAIN ));
            cal->add_nom_data( src, tab, hd, port1, port2, INCI_GAIN_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_INCI_GAIN_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, INCI_GAIN_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_INCI_GAIN_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, INCI_GAIN_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_INCI_GAIN_GAIN ));
            cal->add_nom_data( src, tab, hd, port1, port2, REFL_THRU_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_REFL_THRU_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, REFL_THRU_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_REFL_THRU_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, REFL_THRU_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_REFL_THRU_GAIN ));
            cal->add_nom_data( src, tab, hd, port1, port2, REFL_GAIN_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_REFL_GAIN_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, REFL_GAIN_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_REFL_GAIN_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, REFL_GAIN_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_REFL_GAIN_GAIN ));
            }
        else
            {
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_ATTN_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_ATTN_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_ATTN_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_ATTN_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_ATTN_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_ATTN_GAIN ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_THRU_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_THRU_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_THRU_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_THRU_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_THRU_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_THRU_GAIN ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_GAIN_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_GAIN_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_GAIN_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_GAIN_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, SCAL_GAIN_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_GAIN_GAIN ));
            cal->add_nom_data( src, tab, hd, port1, port2, INCI_THRU_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_INCI_THRU_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, INCI_THRU_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_INCI_THRU_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, INCI_THRU_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_INCI_THRU_GAIN ));
            cal->add_nom_data( src, tab, hd, port1, port2, INCI_GAIN_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_INCI_GAIN_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, INCI_GAIN_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_INCI_GAIN_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, INCI_GAIN_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_INCI_GAIN_GAIN ));
            cal->add_nom_data( src, tab, hd, port1, port2, REFL_THRU_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_REFL_THRU_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, REFL_THRU_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_REFL_THRU_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, REFL_THRU_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_REFL_THRU_GAIN ));
            cal->add_nom_data( src, tab, hd, port1, port2, REFL_GAIN_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_REFL_GAIN_ATTN ));
            cal->add_nom_data( src, tab, hd, port1, port2, REFL_GAIN_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_REFL_GAIN_THRU ));
            cal->add_nom_data( src, tab, hd, port1, port2, REFL_GAIN_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_REFL_GAIN_GAIN ));
            }
        }
    
    // IF subpaths.  These are offsets from the calibrated case of IF_SUB_IF_A2HI_A3LO_x1.
    FLOAT cal_IF_SUB_IF_A2HI_A3HI_x1[] = { 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0};
    FLOAT cal_IF_SUB_IF_A2HI_A3HI_x2[] = { 30.0, 30.0, 30.0, 30.0, 30.0, 30.0, 30.0, 30.0, 30.0, 30.0, 30.0, 30.0, 30.0, 30.0};
    FLOAT cal_IF_SUB_IF_A2HI_A3HI_x4[] = { 36.0, 36.0, 36.0, 36.0, 36.0, 36.0, 36.0, 36.0, 36.0, 36.0, 36.0, 36.0, 36.0, 36.0};
    FLOAT cal_IF_SUB_IF_A2HI_A3HI_x8[] = { 42.0, 42.0, 42.0, 42.0, 42.0, 42.0, 42.0, 42.0, 42.0, 42.0, 42.0, 42.0, 42.0, 42.0};
    FLOAT cal_IF_SUB_IF_A2HI_A3LO_x1[] = {  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0};
    FLOAT cal_IF_SUB_IF_A2HI_A3LO_x2[] = {  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0};
    FLOAT cal_IF_SUB_IF_A2HI_A3LO_x4[] = { 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0};
    FLOAT cal_IF_SUB_IF_A2HI_A3LO_x8[] = { 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0};
    FLOAT cal_IF_SUB_IF_A2LO_A3HI_x1[] = {  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0,  6.0};
    FLOAT cal_IF_SUB_IF_A2LO_A3HI_x2[] = { 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0};
    FLOAT cal_IF_SUB_IF_A2LO_A3HI_x4[] = { 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0, 18.0};
    FLOAT cal_IF_SUB_IF_A2LO_A3HI_x8[] = { 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0, 24.0};
    FLOAT cal_IF_SUB_IF_A2LO_A3LO_x1[] = {-18.0,-18.0,-18.0,-18.0,-18.0,-18.0,-18.0,-18.0,-18.0,-18.0,-18.0,-18.0,-18.0,-18.0};
    FLOAT cal_IF_SUB_IF_A2LO_A3LO_x2[] = {-12.0,-12.0,-12.0,-12.0,-12.0,-12.0,-12.0,-12.0,-12.0,-12.0,-12.0,-12.0,-12.0,-12.0};
    FLOAT cal_IF_SUB_IF_A2LO_A3LO_x4[] = { -6.0, -6.0, -6.0, -6.0, -6.0, -6.0, -6.0, -6.0, -6.0, -6.0, -6.0, -6.0, -6.0, -6.0};
    FLOAT cal_IF_SUB_IF_A2LO_A3LO_x8[] = {  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,  0.0};
    FLOAT cal_IF_SUB_WBIF_A9HI      [] = {  4.0,  4.0,  4.0,  4.0,  4.0,  4.0,  4.0,  4.0,  4.0,  4.0,  4.0,  4.0,  4.0,  4.0};
    FLOAT cal_IF_SUB_WBIF_A9LO      [] = { -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0};
    FLOAT cal_IF_SUB_WBIF_A11HI_A9HI[] = { 19.0, 19.0, 19.0, 19.0, 19.0, 19.0, 19.0, 19.0, 19.0, 19.0, 19.0, 19.0, 19.0, 19.0};
    FLOAT cal_IF_SUB_WBIF_A11HI_A9LO[] = { 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0};
    FLOAT cal_IF_SUB_WBIF_A11LO_A9HI[] = {  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0};
    FLOAT cal_IF_SUB_WBIF_A11LO_A9LO[] = { -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0, -8.0}; 

    tab = RFMP_IF_SUB;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        if (is_qp_scm) port1 = port;
        else           port1 = rfmp_quad_port_to_tm_chan_map( port );
        
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2HI_A3HI_x1, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3HI_x1 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2HI_A3HI_x2, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3HI_x2 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2HI_A3HI_x4, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3HI_x4 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2HI_A3HI_x8, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3HI_x8 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2HI_A3LO_x1, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3LO_x1 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2HI_A3LO_x2, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3LO_x2 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2HI_A3LO_x4, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3LO_x4 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2HI_A3LO_x8, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3LO_x8 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2LO_A3HI_x1, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3HI_x1 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2LO_A3HI_x2, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3HI_x2 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2LO_A3HI_x4, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3HI_x4 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2LO_A3HI_x8, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3HI_x8 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2LO_A3LO_x1, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3LO_x1 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2LO_A3LO_x2, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3LO_x2 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2LO_A3LO_x4, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3LO_x4 ));
        cal->add_nom_data( src, tab, hd, port1, port2, IF_A2LO_A3LO_x8, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3LO_x8 ));
        cal->add_nom_data( src, tab, hd, port1, port2, WBIF_A9HI      , TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_WBIF_A9HI       ));
        cal->add_nom_data( src, tab, hd, port1, port2, WBIF_A9LO      , TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_WBIF_A9LO       ));
        cal->add_nom_data( src, tab, hd, port1, port2, WBIF_A11HI_A9HI, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_WBIF_A11HI_A9HI ));
        cal->add_nom_data( src, tab, hd, port1, port2, WBIF_A11HI_A9LO, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_WBIF_A11HI_A9LO ));
        cal->add_nom_data( src, tab, hd, port1, port2, WBIF_A11LO_A9HI, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_WBIF_A11LO_A9HI ));
        cal->add_nom_data( src, tab, hd, port1, port2, WBIF_A11LO_A9LO, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_WBIF_A11LO_A9LO ));
        }

    // Noise figure - Direct paths only
    /*
    FLOAT calnf_DIR_LN_ATTN_ATTN_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_ATTN_THRU_A2HI_A3LO_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_ATTN_THRU_A2HI_A3LO_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_ATTN_THRU_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_ATTN_GAIN_A2HI_A3LO_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_ATTN_GAIN_A2HI_A3LO_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_ATTN_GAIN_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_THRU_GAIN_A2HI_A3LO_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_THRU_GAIN_A2HI_A3LO_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_THRU_GAIN_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_GAIN_THRU_A2HI_A3LO_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_GAIN_THRU_A2HI_A3LO_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_GAIN_THRU_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_GAIN_GAIN_A2HI_A3LO_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_GAIN_GAIN_A2HI_A3LO_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_GAIN_GAIN_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_GAIN_GAIN_A2HI_A3LO_x8   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    */

    FLOAT calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x8   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};

    /*
    FLOAT calnf_DIR_LD_ATTN_ATTN_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_ATTN_ATTN_A2HI_A3LO_x8   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_ATTN_ATTN_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_ATTN_ATTN_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_ATTN_ATTN_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_ATTN_THRU_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_ATTN_THRU_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_ATTN_THRU_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_ATTN_GAIN_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_ATTN_GAIN_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_ATTN_GAIN_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_THRU_GAIN_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_THRU_GAIN_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_THRU_GAIN_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_GAIN_THRU_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_GAIN_THRU_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_GAIN_THRU_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    */

    FLOAT calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x8   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};

    /*
    FLOAT calnf_DIR_LN_WBIF_ATTN_ATTN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_ATTN_THRU_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_ATTN_THRU_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_ATTN_GAIN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_ATTN_GAIN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_THRU_GAIN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_THRU_GAIN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_GAIN_THRU_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_GAIN_THRU_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_GAIN_GAIN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_GAIN_GAIN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_ATTN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_ATTN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_THRU_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_THRU_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_GAIN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_GAIN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_THRU_GAIN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_THRU_GAIN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_GAIN_THRU_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_GAIN_THRU_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_GAIN_GAIN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_GAIN_GAIN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_ATTN_ATTN_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_ATTN_THRU_A11LO_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_ATTN_THRU_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_ATTN_GAIN_A11LO_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_ATTN_GAIN_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_THRU_GAIN_A11LO_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_THRU_GAIN_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_GAIN_THRU_A11LO_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_GAIN_THRU_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_GAIN_GAIN_A11LO_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_GAIN_GAIN_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_GAIN_GAIN_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LN_WBIF_GAIN_GAIN_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_ATTN_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_ATTN_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_ATTN_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_THRU_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_THRU_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_GAIN_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_ATTN_GAIN_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_THRU_GAIN_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_THRU_GAIN_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_GAIN_THRU_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_GAIN_THRU_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_GAIN_GAIN_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calnf_DIR_LD_WBIF_GAIN_GAIN_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    */

    // Only the gain-gain-hi-hi paths are used for noise figure
    tab = RFMP_NOISE_FIGURE_CAL;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        if (is_qp_scm) port1 = port;
        else           port1 = rfmp_quad_port_to_tm_chan_map( port );
        
        if (FALSE == is_6ghz_head_card ( hd, rfmp_quad_port_to_tm_chan_map( port )) )
            {
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x8  ) );
            
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x8  ) );
            }
        else
            {
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x8  ) );
            
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x8  ) );
            }
        }

    // gain Bandwidth - Direct paths only
    /*
    FLOAT calgb_DIR_LN_ATTN_ATTN_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_ATTN_THRU_A2HI_A3LO_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_ATTN_THRU_A2HI_A3LO_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_ATTN_THRU_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_ATTN_GAIN_A2HI_A3LO_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_ATTN_GAIN_A2HI_A3LO_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_ATTN_GAIN_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_THRU_GAIN_A2HI_A3LO_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_THRU_GAIN_A2HI_A3LO_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_THRU_GAIN_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_GAIN_THRU_A2HI_A3LO_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_GAIN_THRU_A2HI_A3LO_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_GAIN_THRU_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_GAIN_GAIN_A2HI_A3LO_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_GAIN_GAIN_A2HI_A3LO_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_GAIN_GAIN_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_GAIN_GAIN_A2HI_A3LO_x8   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    */

    FLOAT calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x8   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};

    /*
    FLOAT calgb_DIR_LD_ATTN_ATTN_A2HI_A3LO_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_ATTN_ATTN_A2HI_A3LO_x8   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_ATTN_ATTN_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_ATTN_ATTN_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_ATTN_ATTN_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_ATTN_THRU_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_ATTN_THRU_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_ATTN_THRU_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_ATTN_GAIN_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_ATTN_GAIN_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_ATTN_GAIN_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_THRU_GAIN_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_THRU_GAIN_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_THRU_GAIN_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_GAIN_THRU_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_GAIN_THRU_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_GAIN_THRU_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    */

    FLOAT calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x1   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x2   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x4   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x8   [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};

    /*
    FLOAT calgb_DIR_LN_WBIF_ATTN_ATTN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_ATTN_THRU_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_ATTN_THRU_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_ATTN_GAIN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_ATTN_GAIN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_THRU_GAIN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_THRU_GAIN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_GAIN_THRU_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_GAIN_THRU_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_GAIN_GAIN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_GAIN_GAIN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_ATTN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_ATTN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_THRU_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_THRU_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_GAIN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_GAIN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_THRU_GAIN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_THRU_GAIN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_GAIN_THRU_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_GAIN_THRU_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_GAIN_GAIN_A9LO      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_GAIN_GAIN_A9HI      [] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_ATTN_ATTN_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_ATTN_THRU_A11LO_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_ATTN_THRU_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_ATTN_GAIN_A11LO_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_ATTN_GAIN_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_THRU_GAIN_A11LO_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_THRU_GAIN_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_GAIN_THRU_A11LO_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_GAIN_THRU_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_GAIN_GAIN_A11LO_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_GAIN_GAIN_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_GAIN_GAIN_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LN_WBIF_GAIN_GAIN_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_ATTN_A11LO_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_ATTN_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_ATTN_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_THRU_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_THRU_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_GAIN_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_ATTN_GAIN_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_THRU_GAIN_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_THRU_GAIN_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_GAIN_THRU_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_GAIN_THRU_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_GAIN_GAIN_A11HI_A9LO[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    FLOAT calgb_DIR_LD_WBIF_GAIN_GAIN_A11HI_A9HI[] = { BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL, BULL};
    */

    // Only the gain-gain-hi-hi paths are used for noise figure
    tab = RFMP_GAIN_BANDWIDTH;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        if (is_qp_scm) port1 = port;
        else           port1 = rfmp_quad_port_to_tm_chan_map( port );
        
        if (FALSE == is_6ghz_head_card ( hd, rfmp_quad_port_to_tm_chan_map( port )) )
            {
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x8  ) );

            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x8  ) );
            }
        else
            {    
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x8  ) );

            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port1, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x8  ) );
            }
        }
    
    // Generator level calfactors
    FLOAT cal_FAST_CW_ALC_ON [] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    FLOAT cal_FAST_CW_ALC_OFF[] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    FLOAT cal_FAST_CW_IQ_ATT [] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    FLOAT cal_FAST_IQ_MOD    [] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    FLOAT cal_FAST_WB_AM     [] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};

    tab = RFMP_GEN_LEVEL_CAL;
    WORD gen_lvl;
    for (gen_lvl = 1; gen_lvl <= global_cal_infotab.get_port1(tab); gen_lvl++)
        {
        cal->add_nom_data( src, tab, hd, gen_lvl, port2, RFMP_FAST_CW_ALC_ON , TAB_SIZE_PTR(gen_lev_list, cal_FAST_CW_ALC_ON  ) );
        cal->add_nom_data( src, tab, hd, gen_lvl, port2, RFMP_FAST_CW_ALC_OFF, TAB_SIZE_PTR(gen_lev_list, cal_FAST_CW_ALC_OFF ) );
        cal->add_nom_data( src, tab, hd, gen_lvl, port2, RFMP_FAST_CW_IQ_ATT , TAB_SIZE_PTR(gen_lev_list, cal_FAST_CW_IQ_ATT  ) );
        cal->add_nom_data( src, tab, hd, gen_lvl, port2, RFMP_FAST_IQ_MOD    , TAB_SIZE_PTR(gen_lev_list, cal_FAST_IQ_MOD     ) );
        cal->add_nom_data( src, tab, hd, gen_lvl, port2, RFMP_FAST_WB_AM     , TAB_SIZE_PTR(gen_lev_list, cal_FAST_WB_AM      ) );
        }
    
    return STS_OK;
    }

