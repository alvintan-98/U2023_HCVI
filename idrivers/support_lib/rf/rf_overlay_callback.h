#pragma once
/*************************************************************************\
* (c) Copyright 2020, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include <memory>

namespace LTXC {
    namespace RFSystem {
        class OverlayInsertionLossLookup {
        public:
            // returns 0 if not available
            static OverlayInsertionLossLookup *getLookup(const int brickHwType);
            virtual const double getInsertionLoss(const int portUTLResourceNum, const double msrFrequency) = 0;
            
            virtual const double getOverlayLossNominal(const int resourceNum, const double frequency, int mode, bool refModeOnly)
            {
                return 0.0;
            }
            
            virtual bool supportsOverlayPortExp() { return false; }; 
            
	    
            virtual bool supportsOverlayPgidMap () { return false; }; //map ref port to overlay pgids in base system Prepare()?

            //specialized version of getInsertionLoss function that takes more inputs to get the overlay instrument cal factors.
            //this is required for the PortEXP driver and other RF instrument driver simply return 0.0
            virtual double getOverlayCalFactorDelta(const int factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, const double frequency)
            {
                return 0.0;
            }
            
            virtual std::unique_ptr<double[]> getOverlayCalFactor(const int factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, const int key7, const int key8, const double frequency)
            {
                return nullptr;
            }
            
            virtual double getOverlaySourceCalFactorDelta(const int instance , const double userLevel, const double frequency, const bool linearity, const bool isNominalCal,  const bool isSplitMode, unsigned int sourcePath,
	    unsigned genOpt)
            {
                return 0.0;
            }
           
            const int getOverlayHWtype() const { return _overlayHwType; }
            const int getBrickHWtype() const { return _brickHwType; }
            
            virtual const int getOverlayPortNumberFromPinResource (int pinResource) { return -1; }
            
            OverlayInsertionLossLookup(const OverlayInsertionLossLookup&) = delete; // no copies
            OverlayInsertionLossLookup &operator=(const OverlayInsertionLossLookup&) = delete; // no assignment

        protected:
            OverlayInsertionLossLookup(const int overHWType, const int brickHWType);
            virtual ~OverlayInsertionLossLookup();

        private:
            const int _brickHwType; // RF32, RedDragon, Raven, etc.
            const int _overlayHwType; // HMM, Thor, UDC, etc.
            
        };
    }
}
