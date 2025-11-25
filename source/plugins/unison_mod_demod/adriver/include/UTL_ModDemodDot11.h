/// @file UTL_ModDemodDot11.h
/// @brief Container for 802.11 measurement classes
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodDot11.h
//Purpose:       802.11 Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Aug 30, 2011   Created
//1.2           Oct 3, 2011    Added the deshuffle calls
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_DOT11_H_
#define _MOD_DEMOD_DOT11_H_

#include "UTL_ModDemodDot11AX.h"
#include "UTL_ModDemodDot11AG.h"
#include "UTL_ModDemodDot11AC.h"
#include "UTL_ModDemodDot11N.h"
#include "UTL_ModDemodDot11B.h"

namespace UTL {
    namespace APPS {

        /// @brief 802.11 measurement class
        class ModDemodDot11
        {
         public:
            ModDemodDot11();
           ~ModDemodDot11();

            ModDemodDot11AG     A;    /// <Subclass containing 802.11a measurement functions
            ModDemodDot11B      B;    /// <Subclass containing 802.11b measurement functions
            ModDemodDot11AG     G;    /// <Subclass containing 802.11g measurement functions
            ModDemodDot11N      N;    /// <Subclass containing 802.11n measurement functions
            ModDemodDot11AC     AC;   /// <Subclass containing 802.11ac measurement functions
            ModDemodDot11AX     AX;   /// <Subclass containing 802.11ax measurement functions
        };
    }; // namespace APPS
};     // namespace UTL

#endif
