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

#ifndef _IQ_MODULATOR_CAL_DATAX_
#define _IQ_MODULATOR_CAL_DATAX_

#include "Unison.h"
 
namespace UTL {
    namespace APPS {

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
        #define IQC_100MHz_DIG_FREQ             102400000.0
        #define IQC_100MHz_SRC_FREQ             240000000.0
        #define IQC_100MHz_SRC_SZ               int ( IQC_100MHz_SRC_FREQ / IQC_100MHz_SRC_F_FREQ ) * IQC_100MHz_MOD_BIN_SPACING
        #define IQC_100MHz_MSR_SZ               int ( IQC_100MHz_DIG_FREQ / IQC_100MHz_MSR_F_FREQ )
        #define IQC_100MHz_ANGLE_SCALAR         4.2
        #define IQC_100MHz_IF_FREQ              100000000
        #define IQC_100MHz_MSR_BIN_OFFSET       1 +  IQC_100MHz_IF_FREQ / IQC_100MHz_MSR_F_FREQ 
        #define IQC_100MHz_MSR_OFFSET_FREQ      double ( IQC_100MHz_MSR_BIN_OFFSET ) * double ( IQC_100MHz_MSR_F_FREQ )
        #define IQM_100MHz_MSR_BIN_SPACING      int ( IQC_100MHz_SRC_F_FREQ / IQC_100MHz_MSR_F_FREQ )
        #define IQM_100MHz_SRC_FILTER_FREQ      100.0e6
        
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
        #define IQM_AC160_MSR_BIN_SPACING       int ( IQC_AC160_SRC_F_FREQ / IQC_AC160_MSR_F_FREQ )
        #define IQM_AC160_SRC_FILTER_FREQ       100.0e6
        
        #define IQC_AC80_SRC_F_FREQ             25000.0
        #define IQC_AC80_MSR_F_FREQ             25000.0
        #define IQC_AC80_MAX_BIN                1980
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
        #define IQM_AC80_MSR_BIN_SPACING        int ( IQC_AC80_SRC_F_FREQ / IQC_AC80_MSR_F_FREQ )
        #define IQM_AC80_SRC_FILTER_FREQ        50.0e6
        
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
        #define IQM_AC40_MSR_BIN_SPACING        int ( IQC_AC40_SRC_F_FREQ / IQC_AC40_MSR_F_FREQ )
        #define IQM_AC40_SRC_FILTER_FREQ        50.0e6
        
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
        #define IQM_AC20_MSR_BIN_SPACING        int ( IQC_AC20_SRC_F_FREQ / IQC_AC20_MSR_F_FREQ )
        #define IQM_AC20_SRC_FILTER_FREQ        50.0e6
        
        #define IQC_LTE20_SRC_F_FREQ            125000.0
        #define IQC_LTE20_MSR_F_FREQ            5000.0
        #define IQC_LTE20_MAX_BIN               240
        #define IQC_LTE20_MIN_BIN               1
        #define IQC_LTE20_CARRIER_OFFSET        0
        #define IQC_LTE20_MOD_BIN_SPACING       1
        #define IQC_LTE20_MOD_BIN_SPACING_CPLX  IQC_LTE20_MOD_BIN_SPACING * 2
        #define IQC_LTE20_DIG_FREQ              200000000.0
        #define IQC_LTE20_SRC_FREQ              120000000.0
        #define IQC_LTE20_SRC_SZ                int ( IQC_LTE20_SRC_FREQ / IQC_LTE20_SRC_F_FREQ ) * IQC_LTE20_MOD_BIN_SPACING
        #define IQC_LTE20_MSR_SZ                int ( IQC_LTE20_DIG_FREQ / IQC_LTE20_MSR_F_FREQ )
        #define IQC_LTE20_ANGLE_SCALAR          4.5
        #define IQC_LTE20_IF_FREQ               150000000
        #define IQC_LTE20_MSR_BIN_OFFSET        1 + IQC_LTE20_IF_FREQ / IQC_LTE20_MSR_F_FREQ //0001
        #define IQC_LTE20_MSR_OFFSET_FREQ       double ( IQC_LTE20_MSR_BIN_OFFSET ) * double ( IQC_LTE20_MSR_F_FREQ )
        #define IQM_LTE20_MSR_BIN_SPACING       int ( IQC_LTE20_SRC_F_FREQ / IQC_LTE20_MSR_F_FREQ )
        #define IQM_LTE20_SRC_FILTER_FREQ       50.0e6
        
        #define IQC_LTE5_SRC_F_FREQ            31250.0
        #define IQC_LTE5_MSR_F_FREQ            1250.0
        #define IQC_LTE5_MAX_BIN               240
        #define IQC_LTE5_MIN_BIN               1
        #define IQC_LTE5_CARRIER_OFFSET        0
        #define IQC_LTE5_MOD_BIN_SPACING       1
        #define IQC_LTE5_MOD_BIN_SPACING_CPLX  IQC_LTE5_MOD_BIN_SPACING * 2
        #define IQC_LTE5_DIG_FREQ              200000000.0
        #define IQC_LTE5_SRC_FREQ              120000000.0
        #define IQC_LTE5_SRC_SZ                int ( IQC_LTE5_SRC_FREQ / IQC_LTE5_SRC_F_FREQ ) * IQC_LTE5_MOD_BIN_SPACING
        #define IQC_LTE5_MSR_SZ                int ( IQC_LTE5_DIG_FREQ / IQC_LTE5_MSR_F_FREQ )
        #define IQC_LTE5_ANGLE_SCALAR          4.5
        #define IQC_LTE5_IF_FREQ               150000000
        #define IQC_LTE5_MSR_BIN_OFFSET        1 + IQC_LTE5_IF_FREQ / IQC_LTE5_MSR_F_FREQ //0001
        #define IQC_LTE5_MSR_OFFSET_FREQ       double ( IQC_LTE5_MSR_BIN_OFFSET ) * double ( IQC_LTE5_MSR_F_FREQ )
        #define IQM_LTE5_MSR_BIN_SPACING       int ( IQC_LTE5_SRC_F_FREQ / IQC_LTE5_MSR_F_FREQ )
        #define IQM_LTE5_SRC_FILTER_FREQ       50.0e6
        
        #define IQC_LTE5_2_SRC_F_FREQ            15625.0
        #define IQC_LTE5_2_MSR_F_FREQ            625.0
        #define IQC_LTE5_2_MAX_BIN               240
        #define IQC_LTE5_2_MIN_BIN               1
        #define IQC_LTE5_2_CARRIER_OFFSET        0
        #define IQC_LTE5_2_MOD_BIN_SPACING       1
        #define IQC_LTE5_2_MOD_BIN_SPACING_CPLX  IQC_LTE5_2_MOD_BIN_SPACING * 2
        #define IQC_LTE5_2_DIG_FREQ              200000000.0
        #define IQC_LTE5_2_SRC_FREQ              120000000.0
        #define IQC_LTE5_2_SRC_SZ                int ( IQC_LTE5_2_SRC_FREQ / IQC_LTE5_2_SRC_F_FREQ ) * IQC_LTE5_2_MOD_BIN_SPACING
        #define IQC_LTE5_2_MSR_SZ                int ( IQC_LTE5_2_DIG_FREQ / IQC_LTE5_2_MSR_F_FREQ )
        #define IQC_LTE5_2_ANGLE_SCALAR          4.5
        #define IQC_LTE5_2_IF_FREQ               150000000
        #define IQC_LTE5_2_MSR_BIN_OFFSET        1 + IQC_LTE5_2_IF_FREQ / IQC_LTE5_2_MSR_F_FREQ //0001
        #define IQC_LTE5_2_MSR_OFFSET_FREQ       double ( IQC_LTE5_2_MSR_BIN_OFFSET ) * double ( IQC_LTE5_2_MSR_F_FREQ )
        #define IQM_LTE5_2_MSR_BIN_SPACING       int ( IQC_LTE5_2_SRC_F_FREQ / IQC_LTE5_2_MSR_F_FREQ )
        #define IQM_LTE5_2_SRC_FILTER_FREQ       50.0e6
        
        #define IQC_LTE10_SRC_F_FREQ            62500.0
        #define IQC_LTE10_MSR_F_FREQ            2500.0
        #define IQC_LTE10_MAX_BIN               240
        #define IQC_LTE10_MIN_BIN               1
        #define IQC_LTE10_CARRIER_OFFSET        0
        #define IQC_LTE10_MOD_BIN_SPACING       1
        #define IQC_LTE10_MOD_BIN_SPACING_CPLX  IQC_LTE10_MOD_BIN_SPACING * 2
        #define IQC_LTE10_DIG_FREQ              200000000.0
        #define IQC_LTE10_SRC_FREQ              120000000.0
        #define IQC_LTE10_SRC_SZ                int ( IQC_LTE10_SRC_FREQ / IQC_LTE10_SRC_F_FREQ ) * IQC_LTE10_MOD_BIN_SPACING
        #define IQC_LTE10_MSR_SZ                int ( IQC_LTE10_DIG_FREQ / IQC_LTE10_MSR_F_FREQ )
        #define IQC_LTE10_ANGLE_SCALAR          4.5
        #define IQC_LTE10_IF_FREQ               150000000
        #define IQC_LTE10_MSR_BIN_OFFSET        1 + IQC_LTE10_IF_FREQ / IQC_LTE10_MSR_F_FREQ //0001
        #define IQC_LTE10_MSR_OFFSET_FREQ       double ( IQC_LTE10_MSR_BIN_OFFSET ) * double ( IQC_LTE10_MSR_F_FREQ )
        #define IQM_LTE10_MSR_BIN_SPACING       int ( IQC_LTE10_SRC_F_FREQ / IQC_LTE10_MSR_F_FREQ )
        #define IQM_LTE10_SRC_FILTER_FREQ       50.0e6
        
        #define IQC_LTE15_SRC_F_FREQ            125000.0
        #define IQC_LTE15_MSR_F_FREQ            5000.0
        #define IQC_LTE15_MAX_BIN               240
        #define IQC_LTE15_MIN_BIN               1
        #define IQC_LTE15_CARRIER_OFFSET        0
        #define IQC_LTE15_MOD_BIN_SPACING       1
        #define IQC_LTE15_MOD_BIN_SPACING_CPLX  IQC_LTE15_MOD_BIN_SPACING * 2
        #define IQC_LTE15_DIG_FREQ              200000000.0
        #define IQC_LTE15_SRC_FREQ              120000000.0
        #define IQC_LTE15_SRC_SZ                int ( IQC_LTE15_SRC_FREQ / IQC_LTE15_SRC_F_FREQ ) * IQC_LTE15_MOD_BIN_SPACING
        #define IQC_LTE15_MSR_SZ                int ( IQC_LTE15_DIG_FREQ / IQC_LTE15_MSR_F_FREQ )
        #define IQC_LTE15_ANGLE_SCALAR          4.5
        #define IQC_LTE15_IF_FREQ               150000000
        #define IQC_LTE15_MSR_BIN_OFFSET        1 + IQC_LTE15_IF_FREQ / IQC_LTE15_MSR_F_FREQ //0001
        #define IQC_LTE15_MSR_OFFSET_FREQ       double ( IQC_LTE15_MSR_BIN_OFFSET ) * double ( IQC_LTE15_MSR_F_FREQ )
        #define IQM_LTE15_MSR_BIN_SPACING       int ( IQC_LTE15_SRC_F_FREQ / IQC_LTE15_MSR_F_FREQ )
        #define IQM_LTE15_SRC_FILTER_FREQ       50.0e6
        
        #define IQC_CDMA2K_SRC_F_FREQ           12500.0
        #define IQC_CDMA2K_MSR_F_FREQ           500.0
        #define IQC_CDMA2K_MAX_BIN              408
        #define IQC_CDMA2K_MIN_BIN              1
        #define IQC_CDMA2K_CARRIER_OFFSET       0
        #define IQC_CDMA2K_MOD_BIN_SPACING      1
        #define IQC_CDMA2K_MOD_BIN_SPACING_CPLX IQC_CDMA2K_MOD_BIN_SPACING * 2
        #define IQC_CDMA2K_DIG_FREQ             200000000.0
        #define IQC_CDMA2K_SRC_FREQ             16000000.0
        #define IQC_CDMA2K_SRC_SZ               int ( IQC_CDMA2K_SRC_FREQ / IQC_CDMA2K_SRC_F_FREQ ) * IQC_CDMA2K_MOD_BIN_SPACING
        #define IQC_CDMA2K_MSR_SZ               int ( IQC_CDMA2K_DIG_FREQ / IQC_CDMA2K_MSR_F_FREQ )
        #define IQC_CDMA2K_ANGLE_SCALAR         4.5
        #define IQC_CDMA2K_IF_FREQ              150000000
        #define IQC_CDMA2K_MSR_BIN_OFFSET       1 + IQC_CDMA2K_IF_FREQ / IQC_CDMA2K_MSR_F_FREQ //0001
        #define IQC_CDMA2K_MSR_OFFSET_FREQ      double ( IQC_CDMA2K_MSR_BIN_OFFSET ) * double ( IQC_CDMA2K_MSR_F_FREQ )
        #define IQM_CDMA2K_MSR_BIN_SPACING      int ( IQC_CDMA2K_SRC_F_FREQ / IQC_CDMA2K_MSR_F_FREQ )
        #define IQM_CDMA2K_SRC_FILTER_FREQ      10.0e6
        
        #define IQC_50MHz_SRC_F_FREQ            25000.0
        #define IQC_50MHz_MSR_F_FREQ            25000.0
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
        #define IQM_50MHz_MSR_BIN_SPACING       int ( IQC_50MHz_SRC_F_FREQ / IQC_50MHz_MSR_F_FREQ )
        #define IQM_50MHz_SRC_FILTER_FREQ       50.0e6
        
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
        #define IQM_10MHz_MSR_BIN_SPACING       int ( IQC_10MHz_SRC_F_FREQ / IQC_10MHz_MSR_F_FREQ )
        #define IQM_10MHz_SRC_FILTER_FREQ       10.0e6
        
        #define IQC_CHIRP_LO                    0
        #define IQC_CHIRP_MD                    1 + IQC_CHIRP_LO
        #define IQC_CHIRP_HI                    1 + IQC_CHIRP_MD
        #define IQC_CHIRP_AC160                 1 + IQC_CHIRP_HI
        #define IQC_CHIRP_AC80                  1 + IQC_CHIRP_AC160
        #define IQC_CHIRP_AC40                  1 + IQC_CHIRP_AC80
        #define IQC_CHIRP_AC20                  1 + IQC_CHIRP_AC40
        #define IQC_CHIRP_CDMA2K                1 + IQC_CHIRP_AC20
        #define IQC_CHIRP_LTE20                 1 + IQC_CHIRP_CDMA2K
        #define IQC_CHIRP_LTE15                 1 + IQC_CHIRP_LTE20
        #define IQC_CHIRP_LTE10                 1 + IQC_CHIRP_LTE15
        #define IQC_CHIRP_LTE5                  1 + IQC_CHIRP_LTE10
        #define IQC_CHIRP_LTE5_2                1 + IQC_CHIRP_LTE5
        #define IQC_CHIRP_LTE3P2                1 + IQC_CHIRP_LTE5_2
        #define IQC_CHIRP_LTE3                  1 + IQC_CHIRP_LTE3P2
        #define IQC_CHIRP_LTE1P6                1 + IQC_CHIRP_LTE3
        #define IQC_CHIRP_LTE1P4                1 + IQC_CHIRP_LTE1P6
        
        #define IQC_10MHZ_AWG_FILTER            IQC_CHIRP_LO
        #define IQC_50MHZ_AWG_FILTER            IQC_CHIRP_MD
        #define IQC_100MHZ_AWG_FILTER           IQC_CHIRP_HI
        #define IQC_100MHZ_AWG_FILTER_AC160     IQC_CHIRP_AC160
        #define IQC_100MHZ_AWG_FILTER_AC80      IQC_CHIRP_AC80
        
    }; // namespace APPS
};     // namespace UTL

#endif
