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
 *  RF Monitor support class specializing the TokenCode object to add
 *   register / channel info for the ADC/Mux monitor that is standard for all RF Modules.
*/

#include "cosmlib/token/TokenCodeSet.h"

namespace LTXC
{
    namespace Xseries {

        // -------------------------------------------------------------------------------------------------------
        // RFMonitorCode
        // -------------------------------------------------------------------------------------------------------
        // Helper class to retrieve Mux (A/B/C) and Channel (1-8) for reading monitors
        // Used by both Port module and Mux module ReadMonitor
        // Helps map monitor enum (RF_MUX_MONITOR) to name, description, mux, channel, scale, offset, and detector
        // -------------------------------------------------------------------------------------------------------
        class RF_MonitorCode : public Cosmos::TokenCode {
            int    _mux;
            int    _channel;
            double _scale;
            double _offset;
            int    _detector;
        public:
            RF_MonitorCode(const char *name, int code, Cosmos::TokenCodeSet &set, const char *description, 
                           int mux, int channel, double scale, double offset, int detector) :
                Cosmos::TokenCode(name, code, set, description),
                _mux(mux), _channel(channel), _scale(scale), _offset(offset), _detector(detector) {
            }
            ~RF_MonitorCode() {
            }

            int         getMux() const { return _mux; }
            int     getChannel() const { return _channel; }
            double    getScale() const { return _scale; }
            double   getOffset() const { return _offset; }
            int getDetectorBit() const { return _detector; }

            RF_MonitorCode(const RF_MonitorCode&) = delete; // No copies
            RF_MonitorCode &operator=(const RF_MonitorCode&) = delete; // No assignment
        };
    }
}
