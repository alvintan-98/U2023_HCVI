/*
 * @file RFMUX_Module.h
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
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "instrument_generic/generic/Instrument.h"

namespace LTXC
{
    namespace Xseries
    {
        class RFMUX_Msb;
        class RFMUX_Module : public RF_BrickModule
        {
            RFMUX_Msb &_parent;
            RF_64K_UFM _cpldUFM;

        public:
            RFMUX_Module(RFMUX_Msb &, const NameSimId &, int);
            virtual ~RFMUX_Module();

            RFMUX_Msb &getMsbBoard() const { return _parent; }
            virtual Core::Eeprom &getFlashMem() { return _cpldUFM; }
            Core::Eeprom *findEeprom(const std::string &, std::string *);
            virtual double readMonitor(Core::HWContext &, int monId) const;
            RFMUX_Module(const RFMUX_Module &) = delete; // Disallow copies of any kind.
            RFMUX_Module &operator=(const RFMUX_Module &) = delete;

			double getTemp(Core::HWContext&, bool hot=true) const;
			bool hasTemp(bool hot=true) const { return true; }
			void hwProbe(Core::HWContext&);
        };
    }
}