///////////////////////////////////////////////////////////////////
//Name:          IQModulatorCalData.h
//Purpose:       IQ Modulator Cal Data Structures
//Author:        Bill COrley
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Nov 4, 2013   Created
//1.2           Oct 3, 2011    Added the deshuffle calls
///////////////////////////////////////////////////////////////////
//$Header: /u/wcorley/Modulation/IQModulatorCal/RCS/IQModulatorCalData.h,v 1.3 2014/10/29 18:17:31 wcorley Exp wcorley $
//$RCSfile: IQModulatorCalData.h,v $
//$Log: IQModulatorCalData.h,v $
//Revision 1.3  2014/10/29 18:17:31  wcorley
//Single port cal working, procedures for calfile generation, waveform correctinon and combo defined
//hummingbird detection added
//calfile e[3~generated according to rf freaq filter freq rf and awg cal dates
//
//Revision 1.2  2014/09/30 15:39:55  wcorley
//Digitizer frequency changes to accomodate hummingbird when present DIGHSB 102.4MHz, Hummingbird 204.8MHz.
//
//Revision 1.1  2014/08/06 18:25:33  wcorley
//Initial revision
//
///////////////////////////////////////////////////////////////////
#pragma once

#include "Unison.h"
#include "Source/IDrivers/Multipliers.h"  // should be last

namespace LTXC { 

typedef struct
    {
    double srcFourierFreq;
    double msrFourierFreq;
    int maxBin;
    int minBin;
    int carrierOffsetBin;
    int binSpacing;
    int binSpacingCplx;
    double digitizerFreq;
    double sourceFreq;
    int srcSz;
    int msrSz;
    double angleScalar;
    int msrBinOffset;
    int msrBinSpacing;
    double msrOffsetFreq;   
    double srcFilterFreq;
    } chirpDataStructx;


    
#define IQC_100MHz_SRC_F_FREQ           250000.0
#define IQC_100MHz_MSR_F_FREQ           50000.0
#define IQC_100MHz_MAX_BIN              396
#define IQC_100MHz_MIN_BIN              1
#define IQC_100MHz_CARRIER_OFFSET       0
#define IQC_100MHz_MOD_BIN_SPACING      1
#define IQC_100MHz_MOD_BIN_SPACING_CPLX IQC_100MHz_MOD_BIN_SPACING * 2
#define IQC_100MHz_DIG_FREQ             400000000.0
#define IQC_100MHz_SRC_FREQ             240000000.0
#define IQC_100MHz_SRC_SZ               int ( IQC_100MHz_SRC_FREQ / IQC_100MHz_SRC_F_FREQ ) * IQC_100MHz_MOD_BIN_SPACING
#define IQC_100MHz_MSR_SZ               int ( IQC_100MHz_DIG_FREQ / IQC_100MHz_MSR_F_FREQ )
#define IQC_100MHz_ANGLE_SCALAR         4.2
#define IQC_100MHz_IF_FREQ              100000000
#define IQC_100MHz_MSR_BIN_OFFSET       1 +  IQC_100MHz_IF_FREQ / IQC_100MHz_MSR_F_FREQ 
#define IQC_100MHz_MSR_OFFSET_FREQ      double ( IQC_100MHz_MSR_BIN_OFFSET ) * double ( IQC_100MHz_MSR_F_FREQ )
#define IQC_100MHz_MSR_BIN_SPACING      int ( IQC_100MHz_SRC_F_FREQ / IQC_100MHz_MSR_F_FREQ )
#define IQC_100MHz_SRC_FILTER_FREQ      100.0 MHz

#define IQC_RVN_TT_SRC_F_FREQ           250000.0
#define IQC_RVN_TT_MSR_F_FREQ           50000.0
#define IQC_RVN_TT_MAX_BIN              400
#define IQC_RVN_TT_MIN_BIN              1
#define IQC_RVN_TT_CARRIER_OFFSET       0
#define IQC_RVN_TT_MOD_BIN_SPACING      1
#define IQC_RVN_TT_MOD_BIN_SPACING_CPLX IQC_RVN_TT_MOD_BIN_SPACING * 2
#define IQC_RVN_TT_DIG_FREQ             400000000.0
#define IQC_RVN_TT_SRC_FREQ             250000000.0
#define IQC_RVN_TT_SRC_SZ               int ( IQC_RVN_TT_SRC_FREQ / IQC_RVN_TT_SRC_F_FREQ ) * IQC_RVN_TT_MOD_BIN_SPACING
#define IQC_RVN_TT_MSR_SZ               int ( IQC_RVN_TT_DIG_FREQ / IQC_RVN_TT_MSR_F_FREQ )
#define IQC_RVN_TT_ANGLE_SCALAR         4.2
#define IQC_RVN_TT_IF_FREQ              300000000
#define IQC_RVN_TT_MSR_BIN_OFFSET       1 + IQC_RVN_TT_IF_FREQ / IQC_RVN_TT_MSR_F_FREQ 
#define IQC_RVN_TT_MSR_OFFSET_FREQ      double ( IQC_RVN_TT_MSR_BIN_OFFSET ) * double ( IQC_RVN_TT_MSR_F_FREQ )
#define IQC_RVN_TT_MSR_BIN_SPACING      int ( IQC_RVN_TT_SRC_F_FREQ / IQC_RVN_TT_MSR_F_FREQ )
#define IQC_RVN_TT_SRC_FILTER_FREQ      100.0 MHz

#define IQC_AC160_SRC_F_FREQ            250000.0
#define IQC_AC160_MSR_F_FREQ            50000.0
#define IQC_AC160_MAX_BIN               396
#define IQC_AC160_MIN_BIN               1
#define IQC_AC160_CARRIER_OFFSET        0
#define IQC_AC160_MOD_BIN_SPACING       1
#define IQC_AC160_MOD_BIN_SPACING_CPLX  IQC_AC160_MOD_BIN_SPACING * 2
#define IQC_AC160_DIG_FREQ              400000000.0
#define IQC_AC160_SRC_FREQ              240000000.0
#define IQC_AC160_SRC_SZ                int ( IQC_AC160_SRC_FREQ / IQC_AC160_SRC_F_FREQ ) * IQC_AC160_MOD_BIN_SPACING
#define IQC_AC160_MSR_SZ                int ( IQC_AC160_DIG_FREQ / IQC_AC160_MSR_F_FREQ )
#define IQC_AC160_ANGLE_SCALAR          4.5
#define IQC_AC160_IF_FREQ               100000000
#define IQC_AC160_MSR_BIN_OFFSET        1 + IQC_AC160_IF_FREQ / IQC_AC160_MSR_F_FREQ //0001
#define IQC_AC160_MSR_OFFSET_FREQ       double ( IQC_AC160_MSR_BIN_OFFSET ) * double ( IQC_AC160_MSR_F_FREQ )
#define IQC_AC160_MSR_BIN_SPACING       int ( IQC_AC160_SRC_F_FREQ / IQC_AC160_MSR_F_FREQ )
#define IQC_AC160_SRC_FILTER_FREQ       100.0 MHz

#define IQC_AC80_SRC_F_FREQ             25000.0
#define IQC_AC80_MSR_F_FREQ             5000.0
#define IQC_AC80_MAX_BIN                2380
#define IQC_AC80_MIN_BIN                1
#define IQC_AC80_CARRIER_OFFSET         0
#define IQC_AC80_MOD_BIN_SPACING        1
#define IQC_AC80_MOD_BIN_SPACING_CPLX   IQC_AC80_MOD_BIN_SPACING * 2
#define IQC_AC80_DIG_FREQ               200000000.0
#define IQC_AC80_SRC_FREQ               240000000.0
#define IQC_AC80_SRC_SZ                 int ( IQC_AC80_SRC_FREQ / IQC_AC80_SRC_F_FREQ ) * IQC_AC80_MOD_BIN_SPACING
#define IQC_AC80_MSR_SZ                 int ( IQC_AC80_DIG_FREQ / IQC_AC80_MSR_F_FREQ )
#define IQC_AC80_ANGLE_SCALAR           4.5
#define IQC_AC80_IF_FREQ                150000000
#define IQC_AC80_MSR_BIN_OFFSET         1 + IQC_AC80_IF_FREQ / IQC_AC80_MSR_F_FREQ //0001
#define IQC_AC80_MSR_OFFSET_FREQ        double ( IQC_AC80_MSR_BIN_OFFSET ) * double ( IQC_AC80_MSR_F_FREQ )
#define IQC_AC80_MSR_BIN_SPACING        int ( IQC_AC80_SRC_F_FREQ / IQC_AC80_MSR_F_FREQ )
#define IQC_AC80_SRC_FILTER_FREQ        50.0 MHz

#define IQC_AC40_SRC_F_FREQ             62500.0
#define IQC_AC40_MSR_F_FREQ             2500.0
#define IQC_AC40_MAX_BIN                396
#define IQC_AC40_MIN_BIN                1
#define IQC_AC40_CARRIER_OFFSET         0
#define IQC_AC40_MOD_BIN_SPACING        1
#define IQC_AC40_MOD_BIN_SPACING_CPLX   IQC_AC40_MOD_BIN_SPACING * 2
#define IQC_AC40_DIG_FREQ               200000000.0
#define IQC_AC40_SRC_FREQ               240000000.0
#define IQC_AC40_SRC_SZ                 int ( IQC_AC40_SRC_FREQ / IQC_AC40_SRC_F_FREQ ) * IQC_AC40_MOD_BIN_SPACING
#define IQC_AC40_MSR_SZ                 int ( IQC_AC40_DIG_FREQ / IQC_AC40_MSR_F_FREQ )
#define IQC_AC40_ANGLE_SCALAR           4.5
#define IQC_AC40_IF_FREQ                150000000
#define IQC_AC40_MSR_BIN_OFFSET         1 + IQC_AC40_IF_FREQ / IQC_AC40_MSR_F_FREQ //0001
#define IQC_AC40_MSR_OFFSET_FREQ        double ( IQC_AC40_MSR_BIN_OFFSET ) * double ( IQC_AC40_MSR_F_FREQ )
#define IQC_AC40_MSR_BIN_SPACING        int ( IQC_AC40_SRC_F_FREQ / IQC_AC40_MSR_F_FREQ )
#define IQC_AC40_SRC_FILTER_FREQ        50.0 MHz

#define IQC_AC20_SRC_F_FREQ             125000.0
#define IQC_AC20_MSR_F_FREQ             5000.0
#define IQC_AC20_MAX_BIN                99
#define IQC_AC20_MIN_BIN                1
#define IQC_AC20_CARRIER_OFFSET         0
#define IQC_AC20_MOD_BIN_SPACING        1
#define IQC_AC20_MOD_BIN_SPACING_CPLX   IQC_AC20_MOD_BIN_SPACING * 2
#define IQC_AC20_DIG_FREQ               200000000.0
#define IQC_AC20_SRC_FREQ               120000000.0
#define IQC_AC20_SRC_SZ                 int ( IQC_AC20_SRC_FREQ / IQC_AC20_SRC_F_FREQ ) * IQC_AC20_MOD_BIN_SPACING
#define IQC_AC20_MSR_SZ                 int ( IQC_AC20_DIG_FREQ / IQC_AC20_MSR_F_FREQ )
#define IQC_AC20_ANGLE_SCALAR           4.5
#define IQC_AC20_IF_FREQ                150000000
#define IQC_AC20_MSR_BIN_OFFSET         1 + IQC_AC20_IF_FREQ / IQC_AC20_MSR_F_FREQ //0001
#define IQC_AC20_MSR_OFFSET_FREQ        double ( IQC_AC20_MSR_BIN_OFFSET ) * double ( IQC_AC20_MSR_F_FREQ )
#define IQC_AC20_MSR_BIN_SPACING        int ( IQC_AC20_SRC_F_FREQ / IQC_AC20_MSR_F_FREQ )
#define IQC_AC20_SRC_FILTER_FREQ        50.0 MHz

#define IQC_50MHz_SRC_F_FREQ            25000.0
#define IQC_50MHz_MSR_F_FREQ            5000.0
#define IQC_50MHz_MAX_BIN               1996
#define IQC_50MHz_MIN_BIN               1
#define IQC_50MHz_CARRIER_OFFSET        0
#define IQC_50MHz_MOD_BIN_SPACING       1
#define IQC_50MHz_MOD_BIN_SPACING_CPLX  IQC_50MHz_MOD_BIN_SPACING * 2
#define IQC_50MHz_DIG_FREQ              200000000.0
#define IQC_50MHz_SRC_FREQ              160000000.0
#define IQC_50MHz_SRC_SZ                int ( IQC_50MHz_SRC_FREQ / IQC_50MHz_SRC_F_FREQ ) * IQC_50MHz_MOD_BIN_SPACING
#define IQC_50MHz_MSR_SZ                int ( IQC_50MHz_DIG_FREQ / IQC_50MHz_MSR_F_FREQ )
#define IQC_50MHz_ANGLE_SCALAR          4.2
#define IQC_50MHz_IF_FREQ               150000000
#define IQC_50MHz_MSR_BIN_OFFSET        1 + IQC_50MHz_IF_FREQ / IQC_50MHz_MSR_F_FREQ
#define IQC_50MHz_MSR_OFFSET_FREQ       double ( IQC_50MHz_MSR_BIN_OFFSET ) * double ( IQC_50MHz_MSR_F_FREQ )
#define IQC_50MHz_MSR_BIN_SPACING       int ( IQC_50MHz_SRC_F_FREQ / IQC_50MHz_MSR_F_FREQ )
#define IQC_50MHz_SRC_FILTER_FREQ       50.0 MHz

#define IQC_10MHz_SRC_F_FREQ            10000.0
#define IQC_10MHz_MSR_F_FREQ            2000.0
#define IQC_10MHz_MAX_BIN               996
#define IQC_10MHz_MIN_BIN               1
#define IQC_10MHz_CARRIER_OFFSET        0
#define IQC_10MHz_MOD_BIN_SPACING       1
#define IQC_10MHz_MOD_BIN_SPACING_CPLX  IQC_10MHz_MOD_BIN_SPACING * 2
#define IQC_10MHz_DIG_FREQ              200000000.0
#define IQC_10MHz_SRC_FREQ              40000000.0
#define IQC_10MHz_SRC_SZ                int ( IQC_10MHz_SRC_FREQ / IQC_10MHz_SRC_F_FREQ ) * IQC_10MHz_MOD_BIN_SPACING
#define IQC_10MHz_MSR_SZ                int ( IQC_10MHz_DIG_FREQ / IQC_10MHz_MSR_F_FREQ )
#define IQC_10MHz_ANGLE_SCALAR          5.0
#define IQC_10MHz_IF_FREQ               150000000
#define IQC_10MHz_MSR_BIN_OFFSET        int ( IQC_10MHz_DIG_FREQ / IQC_10MHz_MSR_F_FREQ / 4.0 )
#define IQC_10MHz_MSR_OFFSET_FREQ       double ( IQC_10MHz_MSR_BIN_OFFSET ) * IQC_10MHz_MSR_F_FREQ
#define IQC_10MHz_MSR_BIN_SPACING       int ( IQC_10MHz_SRC_F_FREQ / IQC_10MHz_MSR_F_FREQ )
#define IQC_10MHz_SRC_FILTER_FREQ       10.0 MHz

#define IQC_HSB_TT_SRC_F_FREQ           12500.0
#define IQC_HSB_TT_MSR_F_FREQ           2500.0
#define IQC_HSB_TT_MAX_BIN              3998
#define IQC_HSB_TT_MIN_BIN              1
#define IQC_HSB_TT_CARRIER_OFFSET       0
#define IQC_HSB_TT_MOD_BIN_SPACING      1
#define IQC_HSB_TT_MOD_BIN_SPACING_CPLX IQC_HSB_TT_MOD_BIN_SPACING * 2
#define IQC_HSB_TT_DIG_FREQ             102400000.0
#define IQC_HSB_TT_SRC_FREQ             250000000.0
#define IQC_HSB_TT_SRC_SZ               int ( IQC_HSB_TT_SRC_FREQ / IQC_HSB_TT_SRC_F_FREQ ) * IQC_HSB_TT_MOD_BIN_SPACING
#define IQC_HSB_TT_MSR_SZ               int ( IQC_HSB_TT_DIG_FREQ / IQC_HSB_TT_MSR_F_FREQ )
#define IQC_HSB_TT_ANGLE_SCALAR         5.0
#define IQC_HSB_TT_MSR_BIN_OFFSET       int ( IQC_HSB_TT_DIG_FREQ / IQC_HSB_TT_MSR_F_FREQ / 4.0 )
#define IQC_HSB_TT_MSR_OFFSET_FREQ      double ( IQC_HSB_TT_MSR_BIN_OFFSET ) * IQC_HSB_TT_MSR_F_FREQ
#define IQC_HSB_TT_MSR_BIN_SPACING      int ( IQC_HSB_TT_SRC_F_FREQ / IQC_HSB_TT_MSR_F_FREQ )
#define IQC_HSB_TT_SRC_FILTER_FREQ      100.0 MHz

#define IQC_TT_SRC_F_FREQ               12500.0
#define IQC_TT_MSR_F_FREQ               2500.0
#define IQC_TT_MAX_BIN                  7998
#define IQC_TT_MIN_BIN                  1
#define IQC_TT_CARRIER_OFFSET           0
#define IQC_TT_MOD_BIN_SPACING          1
#define IQC_TT_MOD_BIN_SPACING_CPLX     IQC_TT_MOD_BIN_SPACING * 2
#define IQC_TT_DIG_FREQ                 400000000.0
#define IQC_TT_SRC_FREQ                 250000000.0
#define IQC_TT_SRC_SZ                   int ( IQC_TT_SRC_FREQ / IQC_TT_SRC_F_FREQ ) * IQC_TT_MOD_BIN_SPACING
#define IQC_TT_MSR_SZ                   int ( IQC_TT_DIG_FREQ / IQC_TT_MSR_F_FREQ )
#define IQC_TT_ANGLE_SCALAR             5.0
#define IQC_TT_MSR_BIN_OFFSET           int ( IQC_TT_DIG_FREQ / IQC_TT_MSR_F_FREQ / 4.0 )
#define IQC_TT_MSR_OFFSET_FREQ          double ( IQC_TT_MSR_BIN_OFFSET ) * IQC_TT_MSR_F_FREQ
#define IQC_TT_MSR_BIN_SPACING          int ( IQC_TT_SRC_F_FREQ / IQC_TT_MSR_F_FREQ )
#define IQC_TT_SRC_FILTER_FREQ          100.0 MHz

#define IQC_TT_250_SRC_F_FREQ               12500.0
#define IQC_TT_250_MSR_F_FREQ               2500.0
#define IQC_TT_250_MAX_BIN                  7998
#define IQC_TT_250_MIN_BIN                  1
#define IQC_TT_250_CARRIER_OFFSET           0
#define IQC_TT_250_MOD_BIN_SPACING          1
#define IQC_TT_250_MOD_BIN_SPACING_CPLX     IQC_TT_250_MOD_BIN_SPACING * 2
#define IQC_TT_250_DIG_FREQ                 250000000.0
#define IQC_TT_250_SRC_FREQ                 250000000.0
#define IQC_TT_250_SRC_SZ                   int ( IQC_TT_250_SRC_FREQ / IQC_TT_250_SRC_F_FREQ ) * IQC_TT_250_MOD_BIN_SPACING
#define IQC_TT_250_MSR_SZ                   int ( IQC_TT_250_DIG_FREQ / IQC_TT_250_MSR_F_FREQ )
#define IQC_TT_250_ANGLE_SCALAR             5.0
#define IQC_TT_250_MSR_BIN_OFFSET           int ( IQC_TT_250_DIG_FREQ / IQC_TT_250_MSR_F_FREQ / 4.0 )
#define IQC_TT_250_MSR_OFFSET_FREQ          double ( IQC_TT_250_MSR_BIN_OFFSET ) * IQC_TT_250_MSR_F_FREQ
#define IQC_TT_250_MSR_BIN_SPACING          int ( IQC_TT_250_SRC_F_FREQ / IQC_TT_250_MSR_F_FREQ )
#define IQC_TT_250_SRC_FILTER_FREQ          100.0 MHz

#define IQC_CT_SRC_F_FREQ           800000.0
#define IQC_CT_MSR_F_FREQ           10000.0
#define IQC_CT_MAX_BIN              127
#define IQC_CT_MIN_BIN              1
#define IQC_CT_CARRIER_OFFSET       0
#define IQC_CT_MOD_BIN_SPACING      1
#define IQC_CT_MOD_BIN_SPACING_CPLX IQC_CT_MOD_BIN_SPACING * 2
#define IQC_CT_DIG_FREQ             102400000.0
#define IQC_CT_SRC_FREQ             204800000.0
#define IQC_CT_SRC_SZ               int ( IQC_CT_SRC_FREQ / IQC_CT_SRC_F_FREQ ) * IQC_CT_MOD_BIN_SPACING
#define IQC_CT_MSR_SZ               int ( IQC_CT_DIG_FREQ / IQC_CT_MSR_F_FREQ )
#define IQC_CT_ANGLE_SCALAR         0.8
#define IQC_CT_MSR_BIN_OFFSET       int ( IQC_CT_DIG_FREQ / IQC_CT_MSR_F_FREQ / 4.0 )
#define IQC_CT_MSR_OFFSET_FREQ      double ( IQC_CT_MSR_BIN_OFFSET ) * IQC_CT_MSR_F_FREQ
#define IQC_CT_MSR_BIN_SPACING      int ( IQC_CT_SRC_F_FREQ / IQC_CT_MSR_F_FREQ )
#define IQC_CT_SRC_FILTER_FREQ      100.0 MHz

#define IQC_LTE245_SRC_F_FREQ           240000.0
#define IQC_LTE245_MSR_F_FREQ           48000.0
#define IQC_LTE245_MAX_BIN              417
#define IQC_LTE245_MIN_BIN              1
#define IQC_LTE245_CARRIER_OFFSET       0
#define IQC_LTE245_MOD_BIN_SPACING      1
#define IQC_LTE245_MOD_BIN_SPACING_CPLX IQC_LTE245_MOD_BIN_SPACING * 2
#define IQC_LTE245_SRC_FREQ             245760000.0
#define IQC_LTE245_DIG_FREQ             IQC_LTE245_SRC_FREQ * 8 / 5
#define IQC_LTE245_SRC_SZ               int ( IQC_LTE245_SRC_FREQ / IQC_LTE245_SRC_F_FREQ ) * IQC_LTE245_MOD_BIN_SPACING
#define IQC_LTE245_MSR_SZ               int ( IQC_LTE245_DIG_FREQ / IQC_LTE245_MSR_F_FREQ )
#define IQC_LTE245_ANGLE_SCALAR         5.0
#define IQC_LTE245_MSR_BIN_OFFSET       int ( IQC_LTE245_DIG_FREQ / IQC_LTE245_MSR_F_FREQ / 4.0 )
#define IQC_LTE245_MSR_OFFSET_FREQ      double ( IQC_LTE245_MSR_BIN_OFFSET ) * IQC_LTE245_MSR_F_FREQ
#define IQC_LTE245_MSR_BIN_SPACING      int ( IQC_LTE245_SRC_F_FREQ / IQC_LTE245_MSR_F_FREQ )
#define IQC_LTE245_SRC_FILTER_FREQ      100.0 MHz


#define IQC_CHIRP_LO                    0
#define IQC_CHIRP_MD                    1 + IQC_CHIRP_LO
#define IQC_CHIRP_HI                    1 + IQC_CHIRP_MD
#define IQC_CHIRP_AC160                 1 + IQC_CHIRP_HI
#define IQC_CHIRP_AC80                  1 + IQC_CHIRP_AC160
#define IQC_CHIRP_AC40                  1 + IQC_CHIRP_AC80
#define IQC_CHIRP_AC20                  1 + IQC_CHIRP_AC40
#define IQC_HSB_TT                      1 + IQC_CHIRP_AC20
#define IQC_CHIRP_CT                    1 + IQC_HSB_TT
#define IQC_CHIRP_TT                    1 + IQC_CHIRP_CT
#define IQC_CHIRP_TT_250                1 + IQC_CHIRP_TT
#define IQC_CHIRP_LTE245                1 + IQC_CHIRP_TT_250
#define IQC_RVN_TT                      1 + IQC_CHIRP_LTE245
#define IQC_SETUPS_MAX                  1 + IQC_RVN_TT

#define HB_DIGITIZER                    2
#define HSB_DIGITIZER                   1


};     // namespace LTXC
