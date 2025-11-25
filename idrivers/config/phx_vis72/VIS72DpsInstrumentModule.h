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
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "testerbus/hwaccess/HwStatus.h"

//lint -esym(1704, SALLAND::PHX_VIS72::VIS72DpsInstrumentModule::VIS72DpsInstrumentModule)
//lint -e{1712}

namespace LTXC 
{
    namespace PHX_VIS72 
    {
        class VIS72DpsInstrumentModule : public Core::InstrumentModule 
        {
            Core::JTagFpga     _myFpga;
            // disable lint error 1725: class member 'Symbol' is a reference
            Core::RegisterBus /*lint -e(1725) */ &_myBus;

            // registered mirrored status used in checkStatus interface.
            Core::HwStatus::ItemPtr _iMainErr;
            Core::HwStatus::ItemPtr _iMainBusy;
            Core::HwStatus::ItemPtr _iDPSBusy;
            Core::HwStatus::ItemPtr _iTMUBusy;
            Core::HwStatus::ItemPtr _iDDR2Busy;
            Core::HwStatus::ItemPtr _iPwrOverl;
            Core::HwStatus::ItemPtr _iDPSAlarm;
            Core::HwStatus::ItemPtr _iPCLAlarm;
            Core::HwStatus::ItemPtr _iEventOverloadAlarm;
            Core::HwStatus::ItemPtr _iDPSWaveBusy;
            Core::HwStatus::ItemPtr _iDPSMultiMeasBusy;

        public:
            VIS72DpsInstrumentModule(const Core::InstrumentInfo&, 
                                        Core::RegisterBus&, 
                                        Core::JTagPort&);
            ~VIS72DpsInstrumentModule();

            virtual bool isAlive(Core::HWContext &, std::ostream *str=NULL) const;

            virtual bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

            // Databus integrity check support (BusSmash items).
            virtual void addTestRegisters(Core::TestSupport::RegisterSet &) const;
            virtual void addTestHydrants(Core::TestSupport::HydrantSet &) const;
            
            unsigned int getFPGARev() const;
            unsigned int getFPGADate() const;
            
            void setStateNeedsFPGA() {  _state = NeedsFpga; };

        protected:
            // One time call after FPGA loading to finalize the config.
            virtual void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);

            // Initialize / reset our hw.
            virtual void selfInit(Core::HWContext&);
            virtual void selfReset(Core::HWContext&);
        private:
            // Disallow copies of any kind.
            VIS72DpsInstrumentModule(const VIS72DpsInstrumentModule&);
            VIS72DpsInstrumentModule &operator=(const VIS72DpsInstrumentModule&);
        };
    }
}
