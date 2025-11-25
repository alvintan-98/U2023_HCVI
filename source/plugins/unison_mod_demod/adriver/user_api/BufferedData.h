#pragma once
#include<cfloat> // For DBL_MIN and DBL_MAX

namespace UTL {
    namespace APPS {
    
    const StringS DOT11_SPEC_TAG = "WLAN_MDM_SPEC";
    const StringS DOT11_SPEC_MARGIN_UPPER = "WLAN_UPPER";
    const StringS DOT11_SPEC_MARGIN_LOWER = "WLAN_LOWER";
    const StringS DOT11_SPEC_MARGIN_UPPER_ADJACENT = "WLAN_UPPER_ADJACENT";
    const StringS DOT11_SPEC_MARGIN_LOWER_ADJACENT = "WLAN_LOWER_ADJACENT";

    const StringS LTE_SPEC_TAG = "LTE_MDM_SPEC"; // TODO: Check tags
    const StringS LTE_ACLR_TAG = "4G_ACLR";
    const StringS LTE_EUTRA_TAG = "4G_EUTRA";
    const StringS LTE_UTRA_1_TAG = "4G_EUTRA_1";
    const StringS LTE_UTRA_2_TAG = "4G_EUTRA_2";
    
    const StringS NR5G_SPEC_TAG = "NR5G_MDM_SPEC";
    const StringS NR5G_ACLR_TAG = "5G_ACLR";
    const StringS NR5G_EUTRA_TAG = "5G_EUTRA";
    const StringS NR5G_UTRA_1_TAG = "5G_EUTRA_1";
    const StringS NR5G_UTRA_2_TAG = "5G_EUTRA_2"; 
    
    const std::array<std::array<double, 4>, 5> dot11MaskData {{{{ 9e6, 11e6, 20e6, 30e6 }},  //20MHZ
                                                         {{ 19e6, 21e6, 40e6, 60e6 }},   //40MHz
                                                         {{ 39e6, 41e6, 80e6, 120e6}},   //80MHz
                                                        {{ 79e6, 81e6, 160e6, 240e6 }},//160MHz
                                                        {{ 159.5e6, 160.5e6, 320e6, 480e6 }}} };
                                                        
    const std::array<std::array<double, 4>, 5> dot11MaskAxData {{{{ 9.75e6, 10.5e6, 20e6, 30e6 }}, //20MHz
                                                         {{ 19.5e6, 20.5e6, 40e6, 60e6 }},     //40MHz
                                                         {{ 39.5e6, 40.5e6, 80e6, 120e6}},     //80MHz
                                                        {{ 79.5e6, 80.5e6, 160e6, 240e6 }}, //160MHz
                                                        {{ 159.5e6, 160.5e6, 320e6, 480e6 }}} };

    
                                                        //nominal bw, aclr bw   ref TS36 101-1 table 6.6.2.3.1-1 & T36 521-1 Table 6.6.2.3.3.1-1
                                                        //https://www.etsi.org/deliver/etsi_ts/136100_136199/136101/17.06.00_60/ts_136101v170600p.pdf
                                                        // Table 6.6.2.3.3A-2 (row 2- CC and Adjacet Channel measurement bandwidth) ??
                                                        // {Channel BW, E-UTRA channel meas BW, UTRA-ACLR1 offset low, UTRA-ACLR1 offset high, UTRA-ACLR2 offset low, UTRA-ACLR2 offset high}
    const std::array<std::array<double, 2>, 8> aclrData4g {{{{ 1.4e6, 1.08e6}},  
                                                            {{ 1.6e6, DBL_MAX}}, // Not clear from table 6.6.2.3.1-1
                                                            {{ 3.0e6, 2.7e6 }},
                                                            {{ 3.2e6, DBL_MAX}}, // Not specified
                                                            {{ 5.0e6, 4.5e6}},   
                                                            {{ 10e6,  9.0e6}},   
                                                            {{ 15e6,  13.5e6}},   
                                                            {{ 20e6,  18e6}} }};
                                                        
                                                        //nominal bw, aclr bw   ref TS38 101-1 table 6.5.2.4.1-1
    const std::array<std::array<double, 2>, 15> aclrData5g {{{{ 5e6, 4.515e6 }},  
                                                         {{ 10e6, 9.375e6 }},   
                                                         {{ 15e6, 14.235e6 }},   
                                                         {{ 20e6, 19.095e6 }},   
                                                         {{ 25e6, 23.955e6 }},   
                                                         {{ 30e6, 28.815e6 }},   
                                                         {{ 40e6, 38.895e6 }},   
                                                         {{ 50e6, 48.615e6 }},   
                                                         {{ 60e6, 58.35e6 }},   
                                                         {{ 80e6, 78.15e6 }},   
                                                         {{ 90e6, 88.23e6 }},   
                                                         {{ 100e6, 98.31e6 }},
                                                         {{ 70e6, 68.07e6 }},       // Added for Release 17
                                                         {{ 35e6, 33.855e6 }},      // Added for Release 17
                                                         {{ 45e6, 43.575e6 }} }};   // Added for Release 17
    
    const double utraBandwidthFDD4g( 5e6 );
    const double utraBandwidthTDD4g( 1.6e6 );
    const double utraChMeasBandwidthFDD4g( 3.84e6 );
    const double utraChMeasBandwidthTDD4g( 1.28e6 );
    const double utraBandwidth5g( 3.84e6 );
    const double utra1Offset5g ( 2.5e6 );
    const double utra2Offset5g ( 7.5e6 );
                                                         

                                                         
    }
}