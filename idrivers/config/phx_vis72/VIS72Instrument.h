/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#pragma once
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "VIS72DpsInstrumentModule.h"
#include "VIS72PvmInstrumentModule.h"
#include "VIS72CalRelay.h"
#include "vis72.h"
#include "VIS72BusSM.h"

namespace LTXC 
{
    namespace PHX_VIS72 
    {
        class PMVIInstrument : public Core::Instrument 
        {
        public:
            PMVIInstrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci);
            ~PMVIInstrument();

            static void identifyUnisonIDrivers();
            virtual const std::string &getInstallDir() const = 0;
            virtual const std::string &getFactoryName() const = 0;

            virtual int getResourceSpaceSize() const;
            virtual void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

            virtual bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

            // Instrument runtime init/reset.
            //  Must iterate for Resource(in HWContext) across all selected slots.
            virtual void initialize(Core::HWContext&);
            virtual void fullReset (Core::HWContext&);

            // Instrument one-time configuration per-slot:
            //       (as referenced by Resource(in HWContext).
            //  createSpecialGroups, create special ResourceGroups for the instrument
            // moved to public since it is declared as such in the base class
            virtual void createSpecialGroups();

        protected:
            // Instrument one-time configuration per-type:
            virtual void instantiateDrivers();

            // Instrument one-time configuration per-slot: 
            //       (as referenced by Resource(in HWContext).
            //  powerOnReset, reset handling to recover from clk resyncing, prior to config.
            //  hwProbe,     find modules and create resources
            //  configFinal, post FPGA loading cleanup
            // void powerOnReset(Core::HWContext &hwc) { base-class provides: getBus.powerOnReset(hwc); }
            virtual void hwProbe(Core::HWContext&);
            virtual void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

            // Initialize / reset any top-level instrument SW items.e
            //  Associated modules should take care of the hardware.
            virtual void selfInit(Core::HWContext &);
            virtual void selfReset(Core::HWContext &);
            
            virtual void displayExtra(Core::HWContext&, std::ostream &str, 
									  Core::ConfigDisplay::Flags flags, const std::string &offs) const;

        private:
            Phoenix::PMVIxBusSM _myBus;   // DataBus-SystemMonitor HW module.
            VIS72DpsInstrumentModule _vis72DpsLo;  // DPS Module for HW Channels  0-39
            VIS72DpsInstrumentModule _vis72DpsHi;  // DPS Module for HW Channels 40-71
            VIS72PvmInstrumentModule _PvmModule0; // PVM for channels 0-23
            VIS72PvmInstrumentModule _PvmModule1; // PVM for channels 24-47
            VIS72PvmInstrumentModule _PvmModule2; // PVM for channels 48-71
            VIS72CalRelay            _CalRelay;
            
            bool                     _Err_FW_Mismatch;
            unsigned int             _PMVI_LO_rev;
            unsigned int             _PMVI_LO_dat;
            unsigned int             _PMVI_HI_rev;
            unsigned int             _PMVI_HI_dat;
                        
            // Disallow copies of any kind.
            //lint -e(1704) private on purpose
            PMVIInstrument(const PMVIInstrument&);
            PMVIInstrument &operator=(const PMVIInstrument&);
        };

        //--------------------------------------------------------------------------
        class PMVIxInstrument : public PMVIInstrument {
        public:
            PMVIxInstrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci);
            ~PMVIxInstrument();
            std::string const &getInstallDir() const;
            const std::string &getFactoryName() const;
            // Instrument one-time configuration per-type:
            //void instantiateDrivers();

        private: // Disallow copies of any kind.
            PMVIxInstrument(const PMVIxInstrument&);
            PMVIxInstrument &operator=(const PMVIxInstrument&);
        };
    }
}

