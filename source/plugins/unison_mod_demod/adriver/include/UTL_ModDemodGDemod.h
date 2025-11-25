/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodGDemod.h
//Purpose:       Generic Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2014
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Sep 5, 2014   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_GDEMOD_H_
#define _MOD_DEMOD_GDEMOD_H_

#include "Unison.h"
#include "UTL_ModDemodLib.h"

namespace UTL {
    namespace APPS {
 

        /**
         * Structure of data returned by the EVM function
         */
         /// @brief Structure of results returned by the EVM calculation
        class GDemodEvmData
        {
        public:
            FloatM      evm;        /// <RMS Error Vector Magnitude specified in percent
            FloatM      originOffset;   /// <Origin offset or constellation I/Q Offset specified in dB
            FloatM1D    constellation;  /// <Demodulated constellation array
        };
        
           
        
        class ModDemodGDemod  
        {
        public:
            ModDemodGDemod(); 
            ~ModDemodGDemod();
        
            IntS Evm(FloatM1D &measure_array, FloatM1D &i_ideal,FloatM1D &q_ideal,FloatM1D &spectrum, FloatM1D &filter, const FloatS &sample_rate, const FloatS &f_if, const IntS &osr , GDemodEvmData &evmResults, const BoolS &enablePlots = false, const StringS &plotTag = "");
        
        private:
  
            ModDemodLib m_pluginAccess;
            void PlotDemod(const GDemodEvmData &data, const FloatM1D &timeDomain, const FloatS &sampleRate,  const StringS &optionalPlotID = "");
        };
    }; // namespace APPS
};     // namespace UTL

#endif
