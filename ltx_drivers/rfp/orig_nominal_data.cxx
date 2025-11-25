//////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// orig_nominal_data.cxx  --  
// 
//////////////////////////////////////////////////////////////////////
#include "rfp_std_lib_includes.h"
#include "include/ltx_std.h"
#include "include/tm_dbx_lib.ph"
#include "include/tm_macros.h"
#include "calfactors.hxx"
#include "orig_nominal_data.hxx"

// Used in arguments to add_nom_data()
#define TAB_SIZE_PTR(x,y) sizeof(x)/sizeof(x[0]),x,sizeof(y)/sizeof(y[0]),y                              
#define BULL 0.0

LWORD add_orig_characterized_data ( RFP_CALFACTORS *cal, WORD hd,
                                    RFP_CALFACTOR_SOURCE src )
    {
    RFP_CALFACTOR_TAB tab;
    WORD port;
    WORD port2 = 1;  // This would only matter for twoport vector, which we do not do in nominals (yet)
    DOUBLE freq_list     [] = {0.3e+6, 1.e+6 , 20.e+6, 100.e+6, 200.e+6, 500.e+6,  1.0e+9, 1.5e+9, 2.0e+9, 2.25e+9, 2.5e+9, 2.75e+9, 3.0e+9, 3.3e+9 };
    DOUBLE freq_list_6ghz[] = {0.3e+6, 1.e+6 , 20.e+6, 100.e+6, 500.e+6,  1.0e+9,  1.5e+9, 2.0e+9, 2.5e+9,  3.0e+9, 4.0e+9,  5.0e+9, 5.8e+9, 6.4e+9 };
    DOUBLE if_freq_list  [] = {16000., 17000., 18000.,  19000.,  20000.,  21000.,  22000., 23000., 24000.,  25000., 26000.,  32000., 64000., 129000.};
    DOUBLE gen_lev_list  [] = { -60.0,  -55.0,  -50.0,   -45.0,   -40.0,   -35.0,   -30.0,  -25.0,  -20.0,   -15.0,  -10.0,    -5.0,  -2.50,    0.0 };
    
    if ( src >= RFP_NUM_CALFACTOR_SOURCES ) return RFP_SW_FAULT;
    
    // ONETONE
    //                   Paths,                0.3,     1,    20,   100,   200,   500,  1000,  1500,  2000,  2250,  2500,  2750,  3000,  3300,    Comments                    
    //                   =====                 ===      =     ==    ===    ===    ===   ====   ====   ====   ====   ====   ====   ====   ====     ========                    
    FLOAT cal_SRC_1T_RF_THRU_THRU_PA   [] = { BULL,  BULL,  19.6,  19.2,  18.0,  17.0,  13.2,  10.2,   7.6,   4.9,   2.2,  -2.0,  -2.8,  -9.4};   // Characterized            
    FLOAT cal_SRC_1T_RF_ATTN_THRU_PA   [] = { BULL,  BULL,  -0.4,  -0.8,  -2.0,  -3.0,  -6.8,  -9.8, -12.4, -15.1, -17.8, -22.0, -22.8, -29.4};   // Characterized/Derived RF_THRU_THRU_PA  
    FLOAT cal_SRC_1T_RF_THRU_THRU_AMP  [] = { -9.6,   5.0,   9.0,   7.2,   6.0,   3.1,  -0.4,  -3.2,  -5.6,  -8.0, -13.2, -15.9, -16.3, -18.4};   // Characterized            
    FLOAT cal_SRC_1T_RF_ATTN_THRU_AMP  [] = {-27.8, -14.0, -11.0, -12.8, -14.0, -16.9, -20.4, -23.2, -25.6, -28.0, -33.2, -35.9, -36.3, -38.4};   // Characterized/Derived RF_THRU_THRU_AMP 
    FLOAT cal_SRC_1T_RF_THRU_THRU_ATTN [] = {-40.7, -30.9, -30.4, -32.4, -33.7, -36.2, -38.9, -41.8, -44.5, -46.7, -49.8, -53.8, -55.9, -59.1};   // Characterized            
    FLOAT cal_SRC_1T_RF_ATTN_THRU_ATTN [] = {-62.0, -51.1, -50.4, -52.4, -53.7, -56.2, -58.9, -61.8, -64.5, -66.7, -69.8, -73.8, -75.9, -79.1};   // Characterized/Derived RF_THRU_THRU_ATTN
    FLOAT cal_SRC_1T_AUX_THRU_THRU_AMP [] = {-13.0,   3.3,   9.0,   7.2,   6.0,   3.1,  -0.4,  -3.2,  -5.6,  -8.0, -13.2, -15.9, -16.3, -18.4};   // Same as RF_THRU_THRU_AMP 
    FLOAT cal_SRC_1T_AUX_ATTN_THRU_AMP [] = {-31.4, -15.5, -11.0, -12.8, -14.0, -16.9, -20.4, -23.2, -25.6, -28.0, -33.2, -35.9, -36.3, -38.4};   // Same as RF_ATTN_THRU_AMP 
    FLOAT cal_SRC_1T_AUX_THRU_THRU_ATTN[] = {-44.0, -32.2, -30.4, -32.4, -33.7, -36.2, -38.9, -41.8, -44.5, -46.7, -49.8, -53.8, -55.9, -59.1};   // Same as RF_THRU_THRU_ATTN
    FLOAT cal_SRC_1T_AUX_ATTN_THRU_ATTN[] = {-65.5, -52.5, -50.4, -52.4, -53.7, -56.2, -58.9, -61.8, -64.5, -66.7, -69.8, -73.8, -75.9, -79.1};   // Same as RF_ATTN_THRU_ATTN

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
    FLOAT cal_6ghz_SRC_1T_AUX_ATTN_THRU_AMP [] = {-34.1, -21.0, -05.9, -08.8, -15.1, -18.1, -22.1, -20.0, -18.4, -20.8, -25.4, -30.8, -46.1, -60.1 }; // Characterized 
    FLOAT cal_6ghz_SRC_1T_AUX_THRU_THRU_ATTN[] = {-39.8, -31.3, -19.9, -23.4, -29.1, -31.8, -35.0, -33.5, -32.3, -34.5, -36.1, -43.6, -52.4, -64.2 }; // Characterized 
    FLOAT cal_6ghz_SRC_1T_AUX_ATTN_THRU_ATTN[] = {-59.8, -51.7, -40.4, -43.7, -49.3, -52.0, -55.2, -54.0, -51.9, -52.8, -57.6, -61.6, -65.1, -83.0 }; // Characterized 

    tab = RFP_SRC_ONETONE;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        if (FALSE == is_6ghz_head_card ( hd, port ))
            {
            cal->add_nom_data( src, tab, hd, port, port2, RF_THRU_THRU_PA   , TAB_SIZE_PTR(freq_list, cal_SRC_1T_RF_THRU_THRU_PA    ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_ATTN_THRU_PA   , TAB_SIZE_PTR(freq_list, cal_SRC_1T_RF_ATTN_THRU_PA    ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_THRU_THRU_AMP  , TAB_SIZE_PTR(freq_list, cal_SRC_1T_RF_THRU_THRU_AMP   ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_ATTN_THRU_AMP  , TAB_SIZE_PTR(freq_list, cal_SRC_1T_RF_ATTN_THRU_AMP   ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_THRU_THRU_ATTN , TAB_SIZE_PTR(freq_list, cal_SRC_1T_RF_THRU_THRU_ATTN  ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_ATTN_THRU_ATTN , TAB_SIZE_PTR(freq_list, cal_SRC_1T_RF_ATTN_THRU_ATTN  ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_THRU_THRU_AMP , TAB_SIZE_PTR(freq_list, cal_SRC_1T_AUX_THRU_THRU_AMP  ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_ATTN_THRU_AMP , TAB_SIZE_PTR(freq_list, cal_SRC_1T_AUX_ATTN_THRU_AMP  ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_THRU_THRU_ATTN, TAB_SIZE_PTR(freq_list, cal_SRC_1T_AUX_THRU_THRU_ATTN ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_ATTN_THRU_ATTN, TAB_SIZE_PTR(freq_list, cal_SRC_1T_AUX_ATTN_THRU_ATTN ) ); 
            }
        else
            {
            cal->add_nom_data( src, tab, hd, port, port2, RF_THRU_THRU_PA   , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_RF_THRU_THRU_PA    ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_ATTN_THRU_PA   , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_RF_ATTN_THRU_PA    ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_THRU_THRU_AMP  , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_RF_THRU_THRU_AMP   ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_ATTN_THRU_AMP  , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_RF_ATTN_THRU_AMP   ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_THRU_THRU_ATTN , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_RF_THRU_THRU_ATTN  ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_ATTN_THRU_ATTN , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_RF_ATTN_THRU_ATTN  ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_THRU_THRU_AMP , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_AUX_THRU_THRU_AMP  ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_ATTN_THRU_AMP , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_AUX_ATTN_THRU_AMP  ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_THRU_THRU_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_AUX_THRU_THRU_ATTN ) ); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_ATTN_THRU_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_1T_AUX_ATTN_THRU_ATTN ) ); 
            }
        }
                                                                                                                                      
    // TWOTONE,  ,  ,                                                       dB gain Calfactor at MHz
    //                   Paths,                 0.3,     1,    20,   100,   200,   500,  1000,  1500,  2000,  2250,  2500,  2750,  3000,  3300,   Comments                    
    //                   =====                  ===      =     ==    ===    ===    ===   ====   ====   ====   ====   ====   ====   ====   ====    ========                    
    FLOAT cal_SRC_2T_RF_THRU_COMB_PA   [] = {  BULL,  BULL,  14.5,  13.2,  12.0,  11.0,   7.2,   4.2,   1.6,  -1.1,  -3.8,  -8.0,  -8.8, -15.4}; // Characterized/Derived -6.0 dB for comb 
    FLOAT cal_SRC_2T_RF_ATTN_COMB_PA   [] = {  BULL,  BULL,  -5.5,  -6.8,  -8.0,  -9.0, -12.8, -15.8, -18.4, -21.1, -23.8, -28.0, -28.8, -35.4}; // Characterized/Derived -6.0 dB for comb 
    FLOAT cal_SRC_2T_RF_THRU_COMB_AMP  [] = { -11.5,   1.4,   3.0,   1.2,   0.0,  -2.9,  -6.4,  -9.2, -11.6, -14.0, -19.2, -21.9, -22.3, -24.4}; // Characterized/Derived -6.0 dB for comb 
    FLOAT cal_SRC_2T_RF_ATTN_COMB_AMP  [] = { -30.3, -17.7, -17.0, -18.8, -20.0, -22.9, -26.4, -29.2, -31.6, -34.0, -39.2, -41.9, -42.3, -44.4}; // Characterized/Derived -6.0 dB for comb 
    FLOAT cal_SRC_2T_RF_THRU_COMB_ATTN [] = { -42.7, -35.0, -36.4, -38.4, -39.7, -42.2, -44.9, -47.8, -50.5, -52.7, -55.8, -59.8, -61.9, -65.1}; // Characterized/Derived -6.0 dB for comb 
    FLOAT cal_SRC_2T_RF_ATTN_COMB_ATTN [] = { -64.0, -54.6, -56.4, -58.4, -59.7, -62.2, -64.9, -67.8, -70.5, -72.7, -75.8, -79.8, -81.9, -85.1}; // Characterized/Derived -6.0 dB for comb 
    FLOAT cal_SRC_2T_AUX_THRU_COMB_PA  [] = {  BULL,  BULL,  14.5,  13.2,  12.0,  11.0,   7.2,   4.2,   1.6,  -1.1,  -3.8,  -8.0,  -8.8, -15.4}; // Same as RF_THRU_COMB_PA  
    FLOAT cal_SRC_2T_AUX_ATTN_COMB_PA  [] = {  BULL,  BULL,  -5.5,  -6.8,  -8.0,  -9.0, -14.8, -17.8, -24.4, -26.1, -27.8, -29.0, -30.8, -41.4}; // Characterized
    FLOAT cal_SRC_2T_AUX_THRU_COMB_AMP [] = { -15.6,  -0.9,   3.0,   1.2,   0.0,  -2.9,  -6.4,  -9.2, -11.6, -14.0, -19.2, -21.9, -22.3, -24.4}; // Characterized/Derived -6.0 dB for comb 
    FLOAT cal_SRC_2T_AUX_ATTN_COMB_AMP [] = { -34.8, -20.2, -17.0, -18.8, -20.0, -22.9, -26.4, -29.2, -31.6, -34.0, -39.2, -41.9, -42.3, -44.4}; // Characterized
    FLOAT cal_SRC_2T_AUX_THRU_COMB_ATTN[] = { -46.6, -37.1, -36.4, -38.4, -39.7, -42.2, -44.9, -47.8, -50.5, -52.7, -55.8, -59.8, -61.9, -65.1}; // Characterized/Derived -6.0 dB for comb 
    FLOAT cal_SRC_2T_AUX_ATTN_COMB_ATTN[] = { -68.5, -57.5, -56.4, -58.4, -59.7, -62.2, -64.9, -67.8, -70.5, -72.7, -75.8, -79.8, -81.9, -85.1}; // Characterized

    // TWOTONE 6GHz
    //                   Paths,                      0.3,     1,    20,   100,   500,  1000,  1500,  2000,  2500,  3000,  4000,  5000,  5800,  6400,    Comments                    
    //                   =====                       ===      =     ==    ===    ===    ===   ====   ====   ====   ====   ====   ====   ====   ====    ========                    
    FLOAT cal_6ghz_SRC_2T_RF_THRU_COMB_PA   [] = {  BULL,  BULL, +24.0, +24.0, +17.7, +15.7, +12.8, +14.5, +16.6, +12.3, +14.2, +03.6, +00.2, -12.6 }; // Characterized       
    FLOAT cal_6ghz_SRC_2T_RF_ATTN_COMB_PA   [] = {  BULL,  BULL, +04.0, +04.0, -02.3, -04.3, -07.2, -05.5, -03.4, -07.7, -05.8, -16.4, -19.8, -32.6 }; // Above -20dB for ATTN
    FLOAT cal_6ghz_SRC_2T_RF_THRU_COMB_AMP  [] = { -20.1, -04.8, +08.9, +06.0, -00.9, -03.6, -07.0, -05.1, -02.7, -07.0, -06.6, -18.9, -18.8, -29.7 }; // Characterized       
    FLOAT cal_6ghz_SRC_2T_RF_ATTN_COMB_AMP  [] = { -40.1, -24.8, -11.1, -14.0, -20.9, -23.6, -27.0, -25.1, -22.7, -27.0, -26.6, -38.9, -38.8, -49.7 }; // Above -20dB for ATTN
    FLOAT cal_6ghz_SRC_2T_RF_THRU_COMB_ATTN [] = { -45.8, -35.4, -26.3, -29.0, -35.3, -37.4, -39.4, -37.5, -35.6, -39.2, -37.1, -48.2, -47.5, -52.5 }; // Characterized       
    FLOAT cal_6ghz_SRC_2T_RF_ATTN_COMB_ATTN [] = { -65.8, -55.4, -46.3, -49.0, -55.3, -57.4, -59.4, -57.5, -55.6, -59.2, -57.1, -68.2, -67.5, -72.5 }; // Above -20dB for ATTN
    FLOAT cal_6ghz_SRC_2T_AUX_THRU_COMB_PA  [] = {  BULL,  BULL, +23.5, +23.5, +16.9, +14.2, +11.2, +12.9, +13.3, +12.1, +10.4, -02.8, -07.7, -19.0 }; // Characterized       
    FLOAT cal_6ghz_SRC_2T_AUX_ATTN_COMB_PA  [] = {  BULL,  BULL, +03.5, +03.5, -03.1, -05.8, -08.8, -07.1, -06.7, -07.9, -09.6, -22.8, -27.7, -39.0 }; // Above -20dB for ATTN
    FLOAT cal_6ghz_SRC_2T_AUX_THRU_COMB_AMP [] = { -20.1, -06.9, +08.3, +05.4, -02.0, -05.0, -08.8, -06.6, -05.9, -07.7, -10.5, -25.4, -27.3, -41.9 }; // Characterized       
    FLOAT cal_6ghz_SRC_2T_AUX_ATTN_COMB_AMP [] = { -40.1, -26.9, -11.7, -14.6, -22.0, -25.0, -28.8, -26.6, -25.9, -27.7, -30.5, -45.4, -47.3, -61.9 }; // Above -20dB for ATTN
    FLOAT cal_6ghz_SRC_2T_AUX_THRU_COMB_ATTN[] = { -45.8, -37.5, -26.8, -29.6, -36.0, -38.7, -42.0, -39.1, -37.9, -40.8, -43.3, -47.9, -50.4, -67.5 }; // Characterized       
    FLOAT cal_6ghz_SRC_2T_AUX_ATTN_COMB_ATTN[] = { -65.8, -57.5, -46.8, -49.6, -56.0, -58.7, -62.0, -59.1, -57.9, -60.8, -63.3, -67.9, -70.4, -87.5 }; // Above -20dB for ATTN

    tab = RFP_SRC_TWOTONE;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        if (FALSE == is_6ghz_head_card ( hd, port ))
            {
            cal->add_nom_data( src, tab, hd, port, port2, RF_THRU_COMB_PA    , TAB_SIZE_PTR(freq_list, cal_SRC_2T_RF_THRU_COMB_PA   )); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_ATTN_COMB_PA    , TAB_SIZE_PTR(freq_list, cal_SRC_2T_RF_ATTN_COMB_PA   )); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_THRU_COMB_AMP   , TAB_SIZE_PTR(freq_list, cal_SRC_2T_RF_THRU_COMB_AMP  )); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_ATTN_COMB_AMP   , TAB_SIZE_PTR(freq_list, cal_SRC_2T_RF_ATTN_COMB_AMP  )); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_THRU_COMB_ATTN  , TAB_SIZE_PTR(freq_list, cal_SRC_2T_RF_THRU_COMB_ATTN )); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_ATTN_COMB_ATTN  , TAB_SIZE_PTR(freq_list, cal_SRC_2T_RF_ATTN_COMB_ATTN )); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_THRU_COMB_PA   , TAB_SIZE_PTR(freq_list, cal_SRC_2T_AUX_THRU_COMB_PA  )); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_ATTN_COMB_PA   , TAB_SIZE_PTR(freq_list, cal_SRC_2T_AUX_ATTN_COMB_PA  )); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_THRU_COMB_AMP  , TAB_SIZE_PTR(freq_list, cal_SRC_2T_AUX_THRU_COMB_AMP )); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_ATTN_COMB_AMP  , TAB_SIZE_PTR(freq_list, cal_SRC_2T_AUX_ATTN_COMB_AMP )); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_THRU_COMB_ATTN , TAB_SIZE_PTR(freq_list, cal_SRC_2T_AUX_THRU_COMB_ATTN)); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_ATTN_COMB_ATTN , TAB_SIZE_PTR(freq_list, cal_SRC_2T_AUX_ATTN_COMB_ATTN)); 
            }
        else
            {
            cal->add_nom_data( src, tab, hd, port, port2, RF_THRU_COMB_PA    , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_RF_THRU_COMB_PA   )); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_ATTN_COMB_PA    , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_RF_ATTN_COMB_PA   )); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_THRU_COMB_AMP   , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_RF_THRU_COMB_AMP  )); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_ATTN_COMB_AMP   , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_RF_ATTN_COMB_AMP  )); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_THRU_COMB_ATTN  , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_RF_THRU_COMB_ATTN )); 
            cal->add_nom_data( src, tab, hd, port, port2, RF_ATTN_COMB_ATTN  , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_RF_ATTN_COMB_ATTN )); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_THRU_COMB_PA   , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_AUX_THRU_COMB_PA  )); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_ATTN_COMB_PA   , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_AUX_ATTN_COMB_PA  )); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_THRU_COMB_AMP  , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_AUX_THRU_COMB_AMP )); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_ATTN_COMB_AMP  , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_AUX_ATTN_COMB_AMP )); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_THRU_COMB_ATTN , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_AUX_THRU_COMB_ATTN)); 
            cal->add_nom_data( src, tab, hd, port, port2, AUX_ATTN_COMB_ATTN , TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_SRC_2T_AUX_ATTN_COMB_ATTN)); 
            }
        }

    // MEASURE 
    //                   Paths,               0.3,     1,    20,   100,   200,   500,  1000,  1500,  2000,  2250,  2500,  2750,  3000,  3300,   Comments                    
    //                   =====                ===      =     ==    ===    ===    ===   ====   ====   ====   ====   ====   ====   ====   ====    ========                    
    FLOAT cal_MEAS_SUB_SCAL_ATTN_ATTN[] = { -31.0, -26.0, -26.0, -26.1, -26.2, -26.5, -27.0, -28.5, -30.0, -30.8, -31.6, -32.3, -33.1, -34.0};  //  Characterized
    FLOAT cal_MEAS_SUB_SCAL_ATTN_THRU[] = { -10.0,  -7.0,  -7.0,  -6.9,  -6.8,  -6.5,  -6.0,  -8.0,  -9.9, -10.9, -11.9, -12.8, -13.8, -15.0};  //  Characterized
    FLOAT cal_MEAS_SUB_SCAL_ATTN_GAIN[] = {   2.0,  13.0,  13.0,  13.1,  13.2,  13.5,  14.0,  12.9,  11.8,   9.4,   7.1,   6.2,   5.2,   5.0};  //  Derived
    FLOAT cal_MEAS_SUB_SCAL_THRU_ATTN[] = { -18.0,  -7.0,  -7.0,  -7.0,  -7.0,  -7.0,  -7.0,  -6.9,  -6.8,  -6.7,  -6.7,  -9.0, -11.3, -15.0};  //  Derived
    FLOAT cal_MEAS_SUB_SCAL_THRU_THRU[] = {   1.0,  12.0,  12.0,  12.2,  12.4,  13.0,  14.0,  13.7,  13.3,  13.2,  13.0,  10.5,   8.0,   4.0};  //  Characterized
    FLOAT cal_MEAS_SUB_SCAL_THRU_GAIN[] = {  21.9,  32.0,  32.0,  32.2,  32.4,  33.0,  34.0,  34.5,  35.0,  33.5,  32.0,  29.5,  27.0,  24.0};  //  Characterized
    FLOAT cal_MEAS_SUB_SCAL_GAIN_ATTN[] = {  10.0,  28.0,  28.0,  27.9,  27.8,  27.5,  27.0,  26.8,  26.5,  26.4,  26.3,  24.6,  23.0,  21.0};  //  Derived
    FLOAT cal_MEAS_SUB_SCAL_GAIN_THRU[] = {  31.0,  47.0,  47.0,  47.1,  47.2,  47.5,  48.0,  47.3,  46.7,  46.3,  46.0,  44.1,  42.3,  40.0};  //  Characterized
    FLOAT cal_MEAS_SUB_SCAL_GAIN_GAIN[] = {  43.0,  66.0,  66.0,  66.2,  66.4,  67.0,  68.0,  69.0,  70.0,  68.8,  67.5,  66.3,  65.0,  60.0};  //  Characterized
    FLOAT cal_MEAS_SUB_INCI_THRU_ATTN[] = { -84.0, -68.0, -49.0, -38.0, -31.0, -22.0, -15.8, -11.6, -10.3, -10.0, -10.0, -10.0, -10.0, -10.0};  //  Derived       
    FLOAT cal_MEAS_SUB_INCI_THRU_THRU[] = { -64.0, -48.0, -29.0, -18.0, -11.0,  -2.0,   4.2,   8.4,   9.7,  10.0,  10.0,  10.0,  10.0,  10.0};  //  Characterized
    FLOAT cal_MEAS_SUB_INCI_THRU_GAIN[] = { -46.0, -35.0, -10.5,   1.5,   7.3,  18.1,  25.0,  28.6,  30.7,  32.0,  31.5,  30.0,  30.0,  30.0};  //  Characterized  
    FLOAT cal_MEAS_SUB_INCI_GAIN_ATTN[] = { -71.0, -52.0, -27.5, -17.5,  -8.0,   0.0,   5.0,   8.0,   9.0,   9.0,   9.0,   9.0,   9.0,   9.0};  //  Derived
    FLOAT cal_MEAS_SUB_INCI_GAIN_THRU[] = { -51.0, -32.0,  -7.5,   2.5,  12.0,  20.0,  25.0,  28.0,  29.0,  29.0,  29.0,  29.0,  29.0,  29.0};  //  Derived
    FLOAT cal_MEAS_SUB_INCI_GAIN_GAIN[] = { -33.0, -19.0,  11.0,  23.0,  30.0,  40.0,  46.5,  48.3,  50.5,  51.0,  50.0,  49.0,  49.0,  49.0};  //  Characterized  
    FLOAT cal_MEAS_SUB_REFL_THRU_ATTN[] = { -84.0, -68.0, -49.0, -38.0, -33.0, -24.0, -18.8, -15.6, -14.3, -14.0, -14.0, -15.0, -15.0, -16.0};  //  Derived       
    FLOAT cal_MEAS_SUB_REFL_THRU_THRU[] = { -64.0, -48.0, -29.0, -18.0, -13.0,  -4.0,   1.2,   4.4,   5.7,   6.0,   6.0,   5.0,   5.0,   4.0};  //  Characterized
    FLOAT cal_MEAS_SUB_REFL_THRU_GAIN[] = { -46.0, -35.0, -10.5,   1.5,   7.3,  17.1,  22.5,  25.6,  26.7,  28.0,  29.5,  26.0,  26.0,  26.0};  //  Characterized  
    FLOAT cal_MEAS_SUB_REFL_GAIN_ATTN[] = { -71.0, -52.0, -27.5, -17.5,  -9.0,  -1.0,   2.0,   5.0,   5.0,   5.0,   5.0,   4.0,   4.0,   4.0};  //  Derived
    FLOAT cal_MEAS_SUB_REFL_GAIN_THRU[] = { -51.0, -32.0,  -7.5,   2.5,  11.0,  19.0,  22.0,  25.0,  25.0,  25.0,  25.0,  24.0,  24.0,  24.0};  //  Derived
    FLOAT cal_MEAS_SUB_REFL_GAIN_GAIN[] = { -33.0, -19.0,  11.0,  23.0,  29.0,  39.0,  43.5,  45.3,  46.5,  47.0,  47.0,  44.0,  44.0,  44.0};  //  Characterized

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

    FLOAT cal_6ghz_MEAS_SUB_INCI_THRU_ATTN[] = { -81.0, -81.0, -60.5, -48.0, -36.3, -31.7, -29.0, -26.2, -24.4, -24.7, -31.3, -33.1, -41.8, -39.6 };  //  Derived       
    FLOAT cal_6ghz_MEAS_SUB_INCI_THRU_THRU[] = { -68.6, -68.6, -39.9, -27.5, -16.3, -12.0, -09.4, -06.5, -05.0, -05.3, -10.5, -14.1, -25.7, -25.7 };  //  Characterized
    FLOAT cal_6ghz_MEAS_SUB_INCI_THRU_GAIN[] = { -57.6, -57.6, -24.2, -11.4, +00.2, +04.0, +05.1, +06.7, +08.6, +08.8, +03.6, +01.9, -11.4, -10.1 };  //  Characterized  
    FLOAT cal_6ghz_MEAS_SUB_INCI_GAIN_ATTN[] = { -60.9, -60.9, -39.4, -26.6, -15.2, -11.9, -10.9, -10.0, -09.3, -10.7, -18.6, -21.4, -28.0, -27.7 };  //  Derived
    FLOAT cal_6ghz_MEAS_SUB_INCI_GAIN_THRU[] = { -48.4, -48.4, -18.8, -06.2, +04.7, +07.8, +08.8, +09.8, +10.1, +08.8, +02.2, -02.4, -11.9, -13.8 };  //  Derived
    FLOAT cal_6ghz_MEAS_SUB_INCI_GAIN_GAIN[] = { -37.5, -37.5, -03.1, +10.0, +21.3, +23.8, +23.3, +22.9, +23.7, +22.8, +16.4, +13.5, +02.4, +01.8 };  //  Characterized
    
    FLOAT cal_6ghz_MEAS_SUB_REFL_THRU_ATTN[] = { -81.0, -81.0, -60.5, -48.0, -36.3, -31.7, -29.0, -26.2, -24.4, -24.7, -31.3, -33.1, -41.8, -39.6 };  //  Derived       
    FLOAT cal_6ghz_MEAS_SUB_REFL_THRU_THRU[] = { -68.6, -68.6, -39.9, -27.5, -16.3, -12.0, -09.4, -06.5, -05.0, -05.3, -10.5, -14.1, -25.7, -25.7 };  //  Characterized
    FLOAT cal_6ghz_MEAS_SUB_REFL_THRU_GAIN[] = { -57.6, -57.6, -24.2, -11.4, +00.2, +04.0, +05.1, +06.7, +08.6, +08.8, +03.6, +01.9, -11.4, -10.1 };  //  Characterized  
    FLOAT cal_6ghz_MEAS_SUB_REFL_GAIN_ATTN[] = { -60.9, -60.9, -39.4, -26.6, -15.2, -11.9, -10.9, -10.0, -09.3, -10.7, -18.6, -21.4, -28.0, -27.7 };  //  Derived
    FLOAT cal_6ghz_MEAS_SUB_REFL_GAIN_THRU[] = { -48.4, -48.4, -18.8, -06.2, +04.7, +07.8, +08.8, +09.8, +10.1, +08.8, +02.2, -02.4, -11.9, -13.8 };  //  Derived
    FLOAT cal_6ghz_MEAS_SUB_REFL_GAIN_GAIN[] = { -37.5, -37.5, -03.1, +10.0, +21.3, +23.8, +23.3, +22.9, +23.7, +22.8, +16.4, +13.5, +02.4, +01.8 };  //  Characterized
    
    tab = RFP_MEAS_SUB;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        if (FALSE == is_6ghz_head_card ( hd, port ))
            {
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_ATTN_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_ATTN_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_ATTN_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_ATTN_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_ATTN_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_ATTN_GAIN ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_THRU_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_THRU_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_THRU_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_THRU_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_THRU_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_THRU_GAIN ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_GAIN_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_GAIN_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_GAIN_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_GAIN_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_GAIN_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_SCAL_GAIN_GAIN ));
            cal->add_nom_data( src, tab, hd, port, port2, INCI_THRU_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_INCI_THRU_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, INCI_THRU_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_INCI_THRU_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, INCI_THRU_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_INCI_THRU_GAIN ));
            cal->add_nom_data( src, tab, hd, port, port2, INCI_GAIN_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_INCI_GAIN_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, INCI_GAIN_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_INCI_GAIN_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, INCI_GAIN_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_INCI_GAIN_GAIN ));
            cal->add_nom_data( src, tab, hd, port, port2, REFL_THRU_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_REFL_THRU_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, REFL_THRU_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_REFL_THRU_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, REFL_THRU_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_REFL_THRU_GAIN ));
            cal->add_nom_data( src, tab, hd, port, port2, REFL_GAIN_ATTN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_REFL_GAIN_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, REFL_GAIN_THRU, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_REFL_GAIN_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, REFL_GAIN_GAIN, TAB_SIZE_PTR(freq_list, cal_MEAS_SUB_REFL_GAIN_GAIN ));
            }
        else
            {
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_ATTN_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_ATTN_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_ATTN_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_ATTN_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_ATTN_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_ATTN_GAIN ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_THRU_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_THRU_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_THRU_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_THRU_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_THRU_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_THRU_GAIN ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_GAIN_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_GAIN_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_GAIN_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_GAIN_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, SCAL_GAIN_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_SCAL_GAIN_GAIN ));
            cal->add_nom_data( src, tab, hd, port, port2, INCI_THRU_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_INCI_THRU_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, INCI_THRU_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_INCI_THRU_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, INCI_THRU_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_INCI_THRU_GAIN ));
            cal->add_nom_data( src, tab, hd, port, port2, INCI_GAIN_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_INCI_GAIN_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, INCI_GAIN_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_INCI_GAIN_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, INCI_GAIN_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_INCI_GAIN_GAIN ));
            cal->add_nom_data( src, tab, hd, port, port2, REFL_THRU_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_REFL_THRU_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, REFL_THRU_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_REFL_THRU_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, REFL_THRU_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_REFL_THRU_GAIN ));
            cal->add_nom_data( src, tab, hd, port, port2, REFL_GAIN_ATTN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_REFL_GAIN_ATTN ));
            cal->add_nom_data( src, tab, hd, port, port2, REFL_GAIN_THRU, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_REFL_GAIN_THRU ));
            cal->add_nom_data( src, tab, hd, port, port2, REFL_GAIN_GAIN, TAB_SIZE_PTR(freq_list_6ghz, cal_6ghz_MEAS_SUB_REFL_GAIN_GAIN ));
            }
        }

    // if subpaths.  These are offsets from the calibrated case of IF_SUB_IF_A2HI_A3LO_x1.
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

    tab = RFP_IF_SUB;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2HI_A3HI_x1, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3HI_x1 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2HI_A3HI_x2, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3HI_x2 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2HI_A3HI_x4, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3HI_x4 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2HI_A3HI_x8, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3HI_x8 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2HI_A3LO_x1, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3LO_x1 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2HI_A3LO_x2, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3LO_x2 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2HI_A3LO_x4, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3LO_x4 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2HI_A3LO_x8, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2HI_A3LO_x8 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2LO_A3HI_x1, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3HI_x1 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2LO_A3HI_x2, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3HI_x2 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2LO_A3HI_x4, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3HI_x4 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2LO_A3HI_x8, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3HI_x8 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2LO_A3LO_x1, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3LO_x1 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2LO_A3LO_x2, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3LO_x2 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2LO_A3LO_x4, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3LO_x4 ));
        cal->add_nom_data( src, tab, hd, port, port2, IF_A2LO_A3LO_x8, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_IF_A2LO_A3LO_x8 ));
        cal->add_nom_data( src, tab, hd, port, port2, WBIF_A9HI      , TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_WBIF_A9HI       ));
        cal->add_nom_data( src, tab, hd, port, port2, WBIF_A9LO      , TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_WBIF_A9LO       ));
        cal->add_nom_data( src, tab, hd, port, port2, WBIF_A11HI_A9HI, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_WBIF_A11HI_A9HI ));
        cal->add_nom_data( src, tab, hd, port, port2, WBIF_A11HI_A9LO, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_WBIF_A11HI_A9LO ));
        cal->add_nom_data( src, tab, hd, port, port2, WBIF_A11LO_A9HI, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_WBIF_A11LO_A9HI ));
        cal->add_nom_data( src, tab, hd, port, port2, WBIF_A11LO_A9LO, TAB_SIZE_PTR(if_freq_list, cal_IF_SUB_WBIF_A11LO_A9LO ));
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
    tab = RFP_NOISE_FIGURE_CAL;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        if (FALSE == is_6ghz_head_card ( hd, port ))
            {
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x8  ) );
            
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x8  ) );
            }
        else
            {
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LN_GAIN_GAIN_A2HI_A3HI_x8  ) );
            
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list_6ghz, calnf_DIR_LD_GAIN_GAIN_A2HI_A3HI_x8  ) );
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
    tab = RFP_GAIN_BANDWIDTH;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        if (FALSE == is_6ghz_head_card ( hd, port ))
            {
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x8  ) );

            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x8  ) );
            }
        else
            {    
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LN_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LN_GAIN_GAIN_A2HI_A3HI_x8  ) );

            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x1, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x1  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x2, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x2  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x4, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x4  ) );
            cal->add_nom_data( src, tab, hd, port, port2, DIR_LD_GAIN_GAIN_A2HI_A3HI_x8, TAB_SIZE_PTR(freq_list_6ghz, calgb_DIR_LD_GAIN_GAIN_A2HI_A3HI_x8  ) );
            }
        }
    
    // Generator level calfactors
    FLOAT cal_FAST_CW_ALC_ON [] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    FLOAT cal_FAST_CW_ALC_OFF[] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    FLOAT cal_FAST_CW_IQ_ATT [] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    FLOAT cal_FAST_IQ_MOD    [] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    FLOAT cal_FAST_WB_AM     [] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};

    tab = RFP_GEN_LEVEL_CAL;
    for (port = 1; port <= global_cal_infotab.get_port1(tab); port++)
        {
        cal->add_nom_data( src, tab, hd, port, port2, RFP_FAST_CW_ALC_ON , TAB_SIZE_PTR(gen_lev_list, cal_FAST_CW_ALC_ON  ) );
        cal->add_nom_data( src, tab, hd, port, port2, RFP_FAST_CW_ALC_OFF, TAB_SIZE_PTR(gen_lev_list, cal_FAST_CW_ALC_OFF ) );
        cal->add_nom_data( src, tab, hd, port, port2, RFP_FAST_CW_IQ_ATT , TAB_SIZE_PTR(gen_lev_list, cal_FAST_CW_IQ_ATT  ) );
        cal->add_nom_data( src, tab, hd, port, port2, RFP_FAST_IQ_MOD    , TAB_SIZE_PTR(gen_lev_list, cal_FAST_IQ_MOD     ) );
        cal->add_nom_data( src, tab, hd, port, port2, RFP_FAST_WB_AM     , TAB_SIZE_PTR(gen_lev_list, cal_FAST_WB_AM      ) );
        }
    
    return STS_OK;
    }


