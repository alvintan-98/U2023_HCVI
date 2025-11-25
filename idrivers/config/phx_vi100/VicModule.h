#pragma once
/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VicModule.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cEepromT1.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "testerbus/hwaccess/HwStatus.h"
#include "VI100Globals.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VicModule class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
    namespace PHX_VI100
    {
        class VicModule : public Core::InstrumentModule
        {
        public:
            VicModule(const Core::InstrumentInfo&,
                      const std::string&, // module name
                            Core::RegisterBus&,
                            Core::JTagPort&,
                            Core::I2C_Bus&);

            ~VicModule();

            virtual bool isProgrammed() const;
            virtual bool isAlive(Core::HWContext&, std::ostream *str=NULL) const;

            virtual bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

            // Databus integrity check support (BusSmash items).
            void addTestHydrants(Core::TestSupport::HydrantSet &) const;

            void setRailsToHWSafeState(Core::HWContext &hwc);

            void setRailsToMinSpan(Core::HWContext&);

            const LTXC::Core::InstrumentId &getId() const { return _modId; }

            LTXC::Core::IdEeprom *findIdEeprom() {
                // FIXME: to hide the "Baseboard" module which is duplicate to "Instr" module
                if (getName() == "Baseboard") {
                    // NOTE: this will return nullptr so that ewrite will ignore this module
                    return InstrumentModule::findIdEeprom();
                }

                return &_idEp;
            }

            // bool validId(Core::HWContext& hwc) { return _eep.isAvailable(hwc); }

            LTXC::Core::Eeprom *findEeprom(const std::string&, std::string*);

        protected:
            virtual void configInitialize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            virtual void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

        private:
            enum eeDefines {
                EepRawSize = 8192, // AT24C64, 8192 words of 8 bits each, that is 8192 bytes.
                IdSize=512, ScratchStart=0, ScratchSize=256,
                IdStart=ScratchSize, SpareStart=IdStart+IdSize };

            Core::I2C_EepromT1 _eep; // Our ID sitting directly on parent Bus, dev0.
            Core::IdEeprom     _idEp;
            Core::InstrumentId _modId;

            Core::JTagFpga _vi100Fpga;
            Core::RegisterBus &_regBus;
            Core::JTagFpga _seFpga1; // handle ch1-4
            Core::JTagFpga _seFpga2; // handle ch5-8
            Core::JTagFpga _seFpga3; // handle ch9-12
            Core::JTagFpga _seFpga4; // handle ch13-16
            Core::JTagFpga _seFpga5; // CALRelays
            Core::JTagFpga _seFpga6; // CALRelays

            // VIC_STAT
            Core::HwStatus::ItemPtr _iPrimeBsy;    // PRIME_BSY: or of all AWG_CSR.PRIME bits
            Core::HwStatus::ItemPtr _iHotSwitchErr;// HOTSWITCH_ERR: or of all HOTSWITCH_CHK bits
            Core::HwStatus::ItemPtr _iSettleCapBsy;// SETTLE_CAP_BSY: Active Settle capture is busy
            Core::HwStatus::ItemPtr _iHvAuthzdErr; // HVAUTHZD_ERR: OR of RAIL_CSR.HVAUTHZD_ERR1/2/3/4
            Core::HwStatus::ItemPtr _iLbPresent;   // LB_PRESENT:   Current status of LB_PRESENT signal
            Core::HwStatus::ItemPtr _iLbPresentErr;// LB_PRESENT_ERR: OR of all channel VIC_SAFETY.LB_PRESENT_ERR
            Core::HwStatus::ItemPtr _iIclAlm;      // ICL_ALM:      OR of all channel VIC_ICL_ALM bits
            Core::HwStatus::ItemPtr _iVclAlm;      // VCL_ALM:      OR of all channel VIC_VCL_ALM bits
            Core::HwStatus::ItemPtr _iFastClp;     // FASTCLP:      OR of all channel VIC_FASTCLP_FCM_ERR.FASTCLP
            Core::HwStatus::ItemPtr _iFcmPgErr;    // FCM_PAGE_ERR: OR of all channel VIC_FASTCLP_FCM_ERR.FCM_PAGE_ERR
            Core::HwStatus::ItemPtr _iAwgTrErr;    // AWG_TR_ERR:   OR of all channel AWG_CSR.TR_ERR
            Core::HwStatus::ItemPtr _iAwgBusy;     // AWG_BUSY:     OR of all channel AWG_CSR.BUSY
            Core::HwStatus::ItemPtr _iDigTrErr;    // DIG_TR_ERR:   OR of all channel DIG_TR_ERR.
            Core::HwStatus::ItemPtr _iUpdInv;      // UPD_INV:      DUT_CONNECT register content may not match actual switch states
            Core::HwStatus::ItemPtr _iTimeout;     // TIMEOUT:      OR of all ACT_SETTLE.TIMEOUT.
            Core::HwStatus::ItemPtr _iRailOvfUnf;  // RAIL_OVF_UNF: Rail correction overflowed/underflowed.
            Core::HwStatus::ItemPtr _iRailBsy;     // RAIL_BSY:     Rails are ramping (TMR_BSY will be set for settling time).
            Core::HwStatus::ItemPtr _iPllLock;     // PLL_LOCK:     Primary PLL locked on fixed 100Mhz input clock.
            Core::HwStatus::ItemPtr _iOverPower;   // OVERPOWER:    Overpower error OR of all channel overpower fields.
            Core::HwStatus::ItemPtr _iOvfUnf;      // OVF_UNF:      Overflow/Underflow of ADC value (from VIC_OVF_STAT).
            Core::HwStatus::ItemPtr _iHvauthzd;    // HVAUTHZD:     This provides the state of the HVAUTHZD signal from backplane/CPIn for use by the status poller.
            Core::HwStatus::ItemPtr _iConBsy;      // CON_BSY:      Mirror of CONNECT_CSR.CON_BSY.
            Core::HwStatus::ItemPtr _iCaptureBsy;  // CAPTURE_BSY:  OR of all channel capture busy.
            Core::HwStatus::ItemPtr _DdrInit;      // DDR_INIT:     DDR initialization is complete and the DDR memory is available for storage operations.
                                                   //               0: DDR initialization NOT complete.
                                                   //               1: DDR initialization complete.
            Core::HwStatus::ItemPtr _iBistErr;     // BIST_ERR:     Set to 1 to indicate that the DDR3 BIST engine detected an error when running DDR3 BIST tests.
                                                   //               This is a mirror of the ERR bit in the DDR_BIST_CSR register.
            Core::HwStatus::ItemPtr _iTdTransient; // TD_TRANSIENT: Transient detected on one of channels.
            Core::HwStatus::ItemPtr _iTmrBsy;      // TMR_BSY:      OR of all FCM_CSR.TMR_BSY
            Core::HwStatus::ItemPtr _iFrwErr;      // FRW_ERR:      OR of all *_ERR fields of FRW_CSR.
            Core::HwStatus::ItemPtr _iBusy;        // BUSY:         Or of all status busy bits except CONVERT_BSY (e.g. TMR_BSY).

            virtual void selfInit(Core::HWContext &);
            virtual void selfReset(Core::HWContext &);

            // Disallow copies of any kind.
            VicModule(const VicModule&);
            VicModule &operator=(const VicModule&);
        };
    }
}
