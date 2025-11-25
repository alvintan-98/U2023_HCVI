/*
 * @file RFMUX_HardwareDefines.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          12/13/2022           Created skeleton config driver based on HMM.
 *
 */

#pragma once
namespace LTXC
{
    namespace Xseries
    {
        class RFMUX_HARDWARE_DEFINES
        {
        public:
            // static const int instanceToPort(const int instance) { return (instance / 2) + 8; }
            //  following are for indexing into the PORT MUX port module (1-4) whether it is channel (A,B)
            static const int instanceToHwModIdx(const int instance) { return (instance / 2) + 1; }
            static const int instanceToHwModChan(const int instance) { return (instance % 2) + 1; }
            RFMUX_HARDWARE_DEFINES() = delete;
            RFMUX_HARDWARE_DEFINES(const RFMUX_HARDWARE_DEFINES &) = delete;
        };
    }
}