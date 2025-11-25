/*
 * @file RFMUX_Msb.h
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
#include "RFMUX_Module.h"

namespace LTXC
{
    namespace Xseries
    {
        class RFMUX_Msb : public RF_ModuleSupportBoard
        {
            Core::InstrumentId _msbId; // RFMUX maintains 2 id's, FRU and MSB. This is the MSB piece
            Core::IdEeprom &_idEep;    // This is idEeprom from the BusSM, pointing to the MSB idSpace(0-255).
            RFMUX_Module _module1;
            RFMUX_Module _module2;
            RFMUX_Module _module3;
            RFMUX_Module _module4;
            RFMUX_Module _module5;
            RFMUX_Module _module6;
            RFMUX_Module _module7;
            RFMUX_Module _module8;
            // TODO - add msb ufm version 2 eeprom for instrument cal storage
        public:
            RFMUX_Msb(const Core::InstrumentInfo &, Core::RegisterBus &, Core::IdEeprom &);
            ~RFMUX_Msb();
            const Core::InstrumentId &getId() const { return _msbId; }
            Core::IdEeprom *findIdEeprom() { return &_idEep; }

            RFMUX_Module &getMsbModule(int idx);
            const RFMUX_Module &getMsbModule(int idx) const;
            void hwProbe(Core::HWContext&);

            void finalizeConstruction();

            RFMUX_Msb(const RFMUX_Msb &) = delete;            // Nocopies.
            RFMUX_Msb &operator=(const RFMUX_Msb &) = delete; // Nocopies.
        };
    }
}