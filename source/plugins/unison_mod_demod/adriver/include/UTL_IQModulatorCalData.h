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

#ifndef _IQ_MODULATOR_CAL_DATA_
#define _IQ_MODULATOR_CAL_DATA_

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
        } chirpDataStruct;
    
        #define IQC_HI_SRC_F_FREQ               250000.0
        #define IQC_HI_MSR_F_FREQ               10000.0
        #define IQC_HI_MAX_BIN                  324
        #define IQC_HI_MIN_BIN                  1
        #define IQC_HI_CARRIER_OFFSET           0
        #define IQC_HI_MOD_BIN_SPACING          1
        #define IQC_HI_MOD_BIN_SPACING_CPLX     IQC_HI_MOD_BIN_SPACING * 2
        #define IQC_HI_DIG_FREQ                 102400000.0
        #define IQC_HI_SRC_FREQ                 240000000.0
        #define IQC_HI_SRC_SZ                   int ( IQC_HI_SRC_FREQ / IQC_HI_SRC_F_FREQ ) * IQC_HI_MOD_BIN_SPACING
        #define IQC_HI_MSR_SZ                   int ( IQC_HI_DIG_FREQ / IQC_HI_MSR_F_FREQ )
        #define IQC_HI_ANGLE_SCALAR             4.2
        #define IQC_HI_MSR_BIN_OFFSET           1
        #define IQC_HI_MSR_OFFSET_FREQ          double ( IQC_HI_MSR_BIN_OFFSET ) * double ( IQC_HI_MSR_F_FREQ )
        #define IQM_HI_MSR_BIN_SPACING          int ( IQC_HI_SRC_F_FREQ / IQC_HI_MSR_F_FREQ )
        #define IQM_HI_SRC_FILTER_FREQ          100.0e6
        
        #define IQC_MD_SRC_F_FREQ               125000.0
        #define IQC_MD_MSR_F_FREQ               5000.0
        #define IQC_MD_MAX_BIN                  400
        #define IQC_MD_MIN_BIN                  1
        #define IQC_MD_CARRIER_OFFSET           0
        #define IQC_MD_MOD_BIN_SPACING          1
        #define IQC_MD_MOD_BIN_SPACING_CPLX     IQC_MD_MOD_BIN_SPACING * 2
        #define IQC_MD_DIG_FREQ                 102400000.0
        #define IQC_MD_SRC_FREQ                 160000000.0
        #define IQC_MD_SRC_SZ                   int ( IQC_MD_SRC_FREQ / IQC_MD_SRC_F_FREQ ) * IQC_MD_MOD_BIN_SPACING
        #define IQC_MD_MSR_SZ                   int ( IQC_MD_DIG_FREQ / IQC_MD_MSR_F_FREQ )
        #define IQC_MD_ANGLE_SCALAR             4.2
        #define IQC_MD_MSR_BIN_OFFSET           1
        #define IQC_MD_MSR_OFFSET_FREQ          double ( IQC_MD_MSR_BIN_OFFSET ) * double ( IQC_MD_MSR_F_FREQ )
        #define IQM_MD_MSR_BIN_SPACING          int ( IQC_MD_SRC_F_FREQ / IQC_MD_MSR_F_FREQ )
        #define IQM_MD_SRC_FILTER_FREQ          50.0e6
        
        #define IQC_LO_SRC_F_FREQ               10000.0
        #define IQC_LO_MSR_F_FREQ               500.0
        #define IQC_LO_MAX_BIN                  2000
        #define IQC_LO_MIN_BIN                  1
        #define IQC_LO_CARRIER_OFFSET           0
        #define IQC_LO_MOD_BIN_SPACING          1
        #define IQC_LO_MOD_BIN_SPACING_CPLX     IQC_LO_MOD_BIN_SPACING * 2
        #define IQC_LO_DIG_FREQ                 96000000.0
        #define IQC_LO_SRC_FREQ                 40000000.0
        #define IQC_LO_SRC_SZ                   int ( IQC_LO_SRC_FREQ / IQC_LO_SRC_F_FREQ ) * IQC_LO_MOD_BIN_SPACING
        #define IQC_LO_MSR_SZ                   int ( IQC_LO_DIG_FREQ / IQC_LO_MSR_F_FREQ )
        #define IQC_LO_ANGLE_SCALAR             5.0
        #define IQC_LO_MSR_BIN_OFFSET           int ( IQC_LO_DIG_FREQ / IQC_LO_MSR_F_FREQ / 4.0 )
        #define IQC_LO_MSR_OFFSET_FREQ          double ( IQC_LO_MSR_BIN_OFFSET ) * IQC_LO_MSR_F_FREQ
        #define IQM_LO_MSR_BIN_SPACING          int ( IQC_LO_SRC_F_FREQ / IQC_LO_MSR_F_FREQ )
        #define IQM_LO_SRC_FILTER_FREQ          10.0e6

        #define IQC_CHIRP_LO                    0
        #define IQC_CHIRP_MD                    1 + IQC_CHIRP_LO
        #define IQC_CHIRP_HI                    1 + IQC_CHIRP_MD
        
        #define IQC_10MHZ_AWG_FILTER            IQC_CHIRP_LO
        #define IQC_50MHZ_AWG_FILTER            IQC_CHIRP_MD
        #define IQC_100MHZ_AWG_FILTER           IQC_CHIRP_HI

    }; // namespace APPS
};     // namespace UTL

#endif
