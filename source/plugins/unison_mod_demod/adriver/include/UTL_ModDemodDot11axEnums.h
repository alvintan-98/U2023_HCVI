#pragma once

namespace UTL {
    namespace APPS {


        enum DOT11AX_SIGNAL_TIME_US
        {
            ST_3p2, 
            ST_12p8
        };

        /// @brief Cyclic Prefix length as a function of the FFT size
        enum DOT11AX_CYCLIC_PREFIX_INTERVAL
        {
            CP_1_16TH,  ///<  For HE PPDU format: CP_1_16TH = 800ns, for all other formats: CP_1_16TH = 200ns
            CP_1_8TH,   ///<  For HE PPDU format: CP_1_8TH = 1.6us, for all other formats: CP_1_8TH = 400ns
            CP_1_4TH    ///<  For HE PPDU format: CP_1_4TH = 3.2us, for all other formats: CP_1_4TH = 800ns
        };
  
        /// @brief PPDU format of WLAN signal
        enum DOT11AX_PPDU_FORMAT
        {
            NON_HT,     ///< Legacy PPDU format part of the 802.11a/g
            HT_MM,      ///< Mixed Mode HT PPDU that is part of 802.11n. 
            HT_GF,      ///< Greenfield HT PPDU that is part of 802.11n.     
            VHT,        ///< VHT PPDU format part of 802.11ac
            HE_SU,      ///< Single User HE PPDU format part of 802.11ax
            HE_MU,      ///< Multi User HE PPDU format part of 802.11ax
            HE_EXT_SU,  ///< extended range HE PPDU format part of the 802.11ax
            HE_TRIG,    ///< 
            EHT_BETA,   ///< EHT PPDU format part of the 802.11be
            EHT_BETA2,  ///< 
            EHT_BETA3   ///< 
        };
        
        /// @brief 802.11 signal bandwidths
        enum DOT11AX_SIGNAL_BANDWIDTH
        {
            BW_20,          ///< signal bandwidth of 20MHz
            BW_40,          ///< signal bandwidth of 40MHz 
            BW_80,          ///< signal bandwidth of 80MHz
            BW_160,          ///< signal bandwidth of 160MHz
            BW_320          ///< signal bandwidth of 320MHz, early support for 802.11be EHT frames
        };
        
        /// @brief 802.11ax HE-LTF field lengths
        enum DOT11AX_HE_LTF_LENGTH
        {
            HE_LTF_1X,      ///< 1x length =  3.2us
            HE_LTF_2X,      ///< 2x length =  6.4us
            HE_LTF_4X       ///< 4x length = 12.8us
        };
    }; // namespace APPS
};     // namespace UTL
