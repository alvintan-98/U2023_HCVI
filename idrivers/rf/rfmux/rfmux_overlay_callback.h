/*
 * @file rfmux_overlay_callback.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          06/21/2023           Added TranslateCalFactorNumber() method.
 *@author Venkat Kandasamy          05/17/2023           Created.
 *
 */

#pragma once
#include <memory>
#include "support_lib/rf/rf_overlay_callback.h" // for insertion loss
#include "UTLPropertyS.h"

namespace RFMUX
{
  class RFMUXInsertionLossLookup : public LTXC::RFSystem::OverlayInsertionLossLookup 
  { 
    public:
        class OverlayResourceMapping
        {
          public:
            void CacheActiveResources(const utl_IPinML& pins, bool skipClear = true);
            void CacheActiveResources(std::map<int, int>& activeRes);
            
            void ClearActiveResources();          
            int GetOverlayPortNumber(int baseResNum);
            int TranslateCalFactorNumber(int baseCalFactorNum);            

          private:
            std::map<int, int> activeResources;
        };

        static OverlayResourceMapping &GetOverlayMapping()
        {
            static OverlayResourceMapping *self(new OverlayResourceMapping);
            return *self;  
        }           

        RFMUXInsertionLossLookup(const int rfmuxHwType, const int brickHwType) : OverlayInsertionLossLookup(rfmuxHwType, brickHwType) {};
        const double getInsertionLoss(const int portUtlResourceNum, const double msrFrequency);
        double getOverlayCalFactorDelta(const int factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, const double frequency);
        std::unique_ptr<double[]> getOverlayCalFactor(const int factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, const double frequency);
        double getOverlaySourceCalFactorDelta(const int instance , const double userLevel, const double frequency, const bool linearity, const bool isNominalCal,  const bool isSplitMode, unsigned int sourcePath, unsigned genOpt);
        const double getOverlayLossNominal(const int resourceNum, const double frequency, int mode, bool refModeOnly);

        const int getOverlayPortNumberFromPinResource (int pinResource);

        //map ref port to overlay pgids in Base system Prepare() so correct waveform obj is fetched based on overlay pin pgid
        bool supportsOverlayPgidMap () { return true; };
        bool supportsOverlayPortExp () { return true; };
        
        void ClearOverlayCaches();
    };
}
