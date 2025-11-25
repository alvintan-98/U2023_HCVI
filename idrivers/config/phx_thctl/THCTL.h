#pragma once
/*************************************************************************\
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix THCTL CPI Instrument
 *   This represents the CPIn section of the overall THCTL instrument.
 *    This is separated from the PCIe fabric portion of the THCTL to allow
 *    it to Rev separately.  Matching all other slot based instruments.
 *
*/
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/i2c/I2cBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "ClockModule.h"
#include "EvsModule.h"
#include "ThcModule.h"
#include "ThctlImaFabric.h"

namespace LTXC
{
	namespace Phoenix {
		class PciFabric;

		class THCTL3_Instrument : public Core::Instrument {

			class THCTL_BusSm : public CPInModule {
				ThctlImaFabric *_imaFabric;
				// When THCTL CPIn is touched, ima eventLink to system must be disabled.
				void configInitialize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
                                // TI HDC3022 temperature/humidity sensor. If this ends up getting used on more
                                // instruments, consider moving to /vobs/lc-comp/core/instrument_generic/i2c
                                class I2C_HDC302xRhSensor {
                                    Core::I2C_Bus   &_i2c;
                                    const int _chipId;
                                    double _lsb;
                                    Core::I2C_Bus::Speed _speed;

                                  public:
                                    I2C_HDC302xRhSensor(Core::I2C_Bus&, int chipId, double lsb=1.0/65536,
                                                        Core::I2C_Bus::Speed speed= Core::I2C_Bus::S400k);
                                    ~I2C_HDC302xRhSensor();

                                    int getI2cBaseAddr() const;
                                    int     getId()  const { return _chipId; }
                                    double getLsb() const { return _lsb; }
                                    void setLsb(double v) { _lsb = v; }
                                    Core::I2C_Bus::Speed getSpeed()  const { return _speed; }
                                    void setSpeed(Core::I2C_Bus::Speed s) { _speed=s; }

                                    bool isAvailable(Core::HWContext&) const; // True if available, false otherwise (no responce).
                                    double readSensor(Core::HWContext&, bool readTemp = false) const;
                                    void   initOS(Core::HWContext&, int mode = 0, double tOS=80.0, double tHys=75.0);

                                  private: // Disallow copies of any kind.
                                    I2C_HDC302xRhSensor(const I2C_HDC302xRhSensor&) = delete;
                                    I2C_HDC302xRhSensor &operator=(const I2C_HDC302xRhSensor&) = delete;
                                };
                                I2C_HDC302xRhSensor *_rhSensor; // Only instantiate on THCTL3

			public:
				THCTL_BusSm(const Core::InstrumentInfo&, InstrumentPciFabric&);
				~THCTL_BusSm();
				void establishImaFabric(ThctlImaFabric &ima) { _imaFabric = &ima; }
                                double getTemp(Core::HWContext&, unsigned id =0) const;
                                void displayExtra(Core::HWContext&, std::ostream &str,
							  Core::ConfigDisplay::Flags, const std::string&) const;
			private:
				THCTL_BusSm(const THCTL_BusSm&) = delete;
				THCTL_BusSm &operator=(const THCTL_BusSm&) = delete;
			};

                  protected:
			THCTL_BusSm      _myBus;
			EvsModule        _evsMod;
			ThcModule        _thcMod;
			ThctlImaFabric   _imaFabric;
                        Core::Fpga    *_cmiCpld;
                        bool _isThctl3;

		public:
			THCTL3_Instrument(const Core::InstrumentId&, InstrumentPciFabric&, bool isThctl3 = true);
			virtual ~THCTL3_Instrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			int  getResourceSpaceSize() const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// Instrument runtime init/reset.
			void initialize(Core::HWContext&); // Init (clear all persistents).
			void fullReset (Core::HWContext&); // Recover from all HW conditions.
			void fastReset (Core::HWContext&); // Set base-state from good condition.

			void registerModule(Core::InstrumentModule&);	// Used by PciFabric.

		protected:
			// Instrument one-time configuration per-type:
			void instantiateDrivers();
			void instantiateDependencies(Core::InstrumentConfig::ConfigMode, Core::InstrumentIDMap const &simInstrIDs);

			// Handle powerOn reset special to perform DDS / clock reset.
			void powerOnReset(Core::HWContext&);

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources.
			//   createSpecialGroups, create special Resource Groups for the instrument.
			//  configFinal, post FPGA loading cleanup.
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			// These deal with instrument level only.
			//  init/reset, occur after FPGA configuration.
			//   Modules have there own methods called by the system.
			//   On Phoenix: each segBus section is handled serially
			//   - Serial operates individually on each instance.
			void selfInit (Core::HWContext&);
			void selfReset(Core::HWContext&);

		private:
			// Disallow copies of any kind.
			THCTL3_Instrument(const THCTL3_Instrument&) = delete;
			THCTL3_Instrument &operator=(const THCTL3_Instrument&) = delete;
		};

		class THCTL_Instrument : public THCTL3_Instrument {
			ThctlClockModule _clkMod;

		public:
			THCTL_Instrument(const Core::InstrumentId&, InstrumentPciFabric&);

                  protected:
			void instantiateDrivers();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

		private:
			// Disallow copies of any kind.
			THCTL_Instrument(const THCTL_Instrument&) = delete;
			THCTL_Instrument &operator=(const THCTL_Instrument&) = delete;
                };
	}
}
