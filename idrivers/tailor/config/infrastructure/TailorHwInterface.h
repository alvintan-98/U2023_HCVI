#pragma once
/*************************************************************************\    
* (c) Copyright 2015-2015 XCerra Inc, unpublished work.                   *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of XCerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of XCerra.  All Rights Reserved.                                      *
\*************************************************************************/    
/*! @file
 *
 *   TailorModuleHwInterface object for the Tailor instrument infrastructure.
 *    This defines the available HW interfaces provided to a BowTie/ClipOn instrument module.
 *    This object is passed to the BowTie/ClipOn instrument at construction time.
 *
 *    For the BowTie, the interface is provided by the Tuxedo module.
 *    For the TopHat, the interface is provided by the ClipOn module.
 *
*/
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/i2c/I2cBus.h"
#include "instrument_generic/spi/SpiBus.h"
#include "instrument_generic/usb/USB_Port.h"
#include <map>

namespace LTXC {
	namespace Tailor {

        class TailorHwInterface {
		public:
            TailorHwInterface() {}
			virtual ~TailorHwInterface() { }

            // Obtain interface from instrument if valid.
            static TailorHwInterface *getInterface(Core::Instrument*);

            // Interface given to next layer in stackup.
			virtual void registerLayeredInterface(TailorHwInterface&) { }
			virtual TailorHwInterface &getLayeredInterface() { return *this; }
            // Interface to parent (lower) level interface in stack-up.
			virtual TailorHwInterface &getParentInterface() { return *this; }

            virtual double measTemp(Core::HWContext&, int tmpId=0) { return 0; }
            virtual double adcPowerMeas(Core::HWContext&, const std::string&) { return 0; }

            virtual const Core::InstrumentInfo &parentInstrInfo() =0;
            virtual Core::RegisterBus &getRegisterBus() =0;
            virtual Core::I2C_Bus    &getI2cBus(int idx=0) =0;
            virtual Core::SPI_Bus    &getSpiBus(int idx=0) =0;
            virtual Core::JTagPort &getJTagPort(int idx=0) =0;
            virtual Core::USB_Port  &getUsbPort(int idx=0) =0;
            virtual int numI2cBuses()  const { return 0; }
            virtual int numSpiBuses()  const { return 0; }
            virtual int numJTagPorts() const { return 0; }
            virtual int numUsbPorts()  const { return 0; }

            // CalBus connect. controlMask allows independent CPI support of HLSG bits as defined by CPInativeModule::setCalBusState.
            //  default is that Force/Sense/Guard all switch together, on(1) / off(0)
            virtual void connectToCalBus(Core::HWContext &hwc, bool onOff, unsigned int explicitControl=0) {
                if (this != &getParentInterface()) // Default = pass thru / do nothing.
                    getParentInterface().connectToCalBus(hwc, onOff, explicitControl);
            }

	    // If a TopHat instrument uses the segbus interface from the ClipOn, then this must be called with an arg of true
	    // (Overridden in the TopHatInterface class)
	    virtual void enableRegBusInterface(Core::HWContext&, bool) {};

        // NOTE: Event extender capability is within the TailorInstrModule::registerEventExtender.

		private: // Disallow copies of any kind.
            TailorHwInterface(const TailorHwInterface&);
            TailorHwInterface &operator=(const TailorHwInterface&);
		};

        //----------------------------------------------------------------
        // Tailor parent support instrument provides a TailorHwInterface.
        class TailorSupportInstrument : public Core::Instrument {
        public:
            TailorSupportInstrument(const Core::InstrumentId &id);
            virtual ~TailorSupportInstrument();

            // Returns top-most interface for the instrument.
            virtual TailorHwInterface &getTailorHwInterface() = 0;

        private: // Disallow copies of any kind.
            TailorSupportInstrument(const TailorSupportInstrument&);
            TailorSupportInstrument &operator=(const TailorSupportInstrument&);
        };
	}
}
