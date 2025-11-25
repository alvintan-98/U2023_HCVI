#pragma once
/*************************************************************************\
* (c) Copyright 2019-2021 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Reddragon Monitor support board.
  
*/

#include "cosmlib/token/TokenCodeSet.h"

namespace LTXC
{
    namespace Xseries {

        // -------------------------------------------------------------------------------------------------------
        // RDMonitorCode
        // -------------------------------------------------------------------------------------------------------
        // Helper class to retrieve Mux (A/B/C) and Channel (1-8) for reading monitors
        // Used by both Port module and Mux module ReadMonitor
        // Helps map monitor enum (RF_MUX_MONITOR) to name, description, mux, channel, scale, offset, and detector
        // -------------------------------------------------------------------------------------------------------
        class RDMonitorCode : public Cosmos::TokenCode {
        public:
            enum ANA_MUX_SEL {
                ANA_ADC,
                ANA_MUX_B,
                ANA_MUX_C,
                INVENTORY
            };

            ANA_MUX_SEL getMux() const { return mux; }
            unsigned short getChannel() const { return channel; }
            double getScale() const { return scale; }
            double getOffset() const { return offset; }
            unsigned short getDetectorBit() const { return detector; }

            RDMonitorCode(const char *name, int code, Cosmos::TokenCodeSet &set, const char *description, 
                                ANA_MUX_SEL mux, unsigned short channel, double scale, double offset, unsigned short detector) :
                Cosmos::TokenCode(name, code, set, description), mux(mux), channel(channel), scale(scale), offset(offset), detector(detector)
            {}

        private:
            ANA_MUX_SEL mux;
            unsigned short channel;
            double scale;
            double offset;
            unsigned short detector;
        };
    }
}
