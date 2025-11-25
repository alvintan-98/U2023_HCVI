#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  Driver for Phoenix Diamond to Phoenix Loadboard converter. (D2P)
 *   Derived from phx_system/loadboard/LoadBoardHandler
 *
*/
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoard.h"

namespace LTXC {
	namespace Phoenix {

		class D2P_LbrdConverter : public Phoenix::LoadBoard {
		public:
			D2P_LbrdConverter(const Core::InstrumentId&, CommonSys::LoadBoard::HwInterface&);
			~D2P_LbrdConverter();

			HwInterface &getHwInterface();

			// The following methods do not shadow _userLbrd
			void hwProbe(Core::HWContext &);
			void configFinalize(Core::HWContext&, ConfigMode cmode);
			void instantiateDrivers();
			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void displayConfig(Core::HWContext&, std::ostream &str, 
							   Core::ConfigDisplay::Flags flags = Core::ConfigDisplay::Normal,
							   const std::string &offs = "") const;
			void print(std::ostream &str) const;

			//----------------------------------------------------
			// The following methods directly shadow _userLbrd
			const Core::InstrumentInfo &getInstrInfo() const;
			const Core::InstrumentId          &getId() const;

			Core::Instrument   &getInstrument();
			const std::string &getFactoryName() const;

			Core::Eeprom             &getCalStorage() const;
			Core::Eeprom             &getUserData();
			Core::IdEeprom           &getIdEeprom() const;
			Core::InstrumentHistory  &getInstrHistory() const;
			Core::InstrumentBusSM    &getBus() const;

			const InstrModList &getModules() const;
			const EepromList &getEeproms() const;

			void gatherFpgas(Core::HWContext&, Core::FpgaList &fpgaList, std::string const &name);
			void gatherModuleFpgas(Core::HWContext&, Core::FpgaList &fpgaList, std::string const &name);
			void loadFpga(Core::HWContext&, std::string const &fpgaName, 
						  bool force = false, std::string const &fpgaFile = "");

			void initialize(Core::HWContext&);
			void fullReset(Core::HWContext&);
			void fastReset(Core::HWContext&);	

		private:

			Core::InstrumentId     _d2pId;
			Core::I2C_EepromT1     _lbrdEep;
			Core::IdEeprom         _lbrdIep;
			Core::InstrumentId     _lbrdId;

			class LbrdIf : public CommonSys::LoadBoard::HwInterface {
				const Core::InstrumentInfo &_iInfo;
				Core::I2C_Bus &_idI2c;
				Core::I2C_Bus &_usrI2c;
				CommonSys::LoadBoard::HwInterface &_sduIf;

				// Assure underlying handler is passed thru, incase everything is swapped.
				Core::Instrument &getHandler() { return _sduIf.getHandler(); }

				const Core::InstrumentInfo &getProvider() const { return _sduIf.getProvider(); }

				// Use the d2p converter info.
				const Core::InstrumentInfo &getParent() const { return _iInfo; }
				Core::I2C_Bus &idI2c()      { return _idI2c; }
				Core::I2C_Bus &i2cBus()     { return _usrI2c; }

				// remap others to the parent sduHwInterface.
				Core::SPI_Bus &spiBus()                      { return _sduIf.spiBus(); }
				Core::RegisterBus &regBus()                  { return _sduIf.regBus(); }
				bool isLbrdPresent(Core::HWContext &hwc)     { return _sduIf.isLbrdPresent(hwc); }
				bool isHvAuthorized(Core::HWContext &hwc)    { return _sduIf.isHvAuthorized(hwc); }
				bool isLbrdPowerOk(Core::HWContext &hwc)     { return _sduIf.isLbrdPowerOk(hwc); }
				bool isLbrdPowerEnable(Core::HWContext &hwc) { return _sduIf.isLbrdPowerEnable(hwc); }
				bool isCalBusBusy(Core::HWContext &hwc)      { return _sduIf.isCalBusBusy(hwc); }
				int  lbrdPowerAvailable() const              { return _sduIf.lbrdPowerAvailable(); }
				bool lbrdPowerEnable(Core::HWContext &hwc, int pMsk) { return _sduIf.lbrdPowerEnable(hwc, pMsk); }
				bool lbrdPowerCheck (Core::HWContext &hwc, int pMsk) { return _sduIf.lbrdPowerCheck(hwc, pMsk); }

				void cBitControl(Core::HWContext &hwc, const Cosmos::BitMask &msk, const Cosmos::BitMask &dat) {
					_sduIf.cBitControl(hwc, msk, dat); }
				void cBitStatus (Core::HWContext &hwc, const Cosmos::BitMask &msk, Cosmos::BitMask &dat) {
					_sduIf.cBitControl(hwc, msk, dat); }

			public:
				LbrdIf(const Core::InstrumentInfo &iInfo,
					   Core::I2C_Bus &id, Core::I2C_Bus &usr, CommonSys::LoadBoard::HwInterface &sdu):
					_iInfo(iInfo), _idI2c(id), _usrI2c(usr), _sduIf(sdu) {
				}
				~LbrdIf() {}

			private: // Disallow copies of any kind;
				LbrdIf(const LbrdIf &);
				LbrdIf &operator=(const LbrdIf &);
			};
			LbrdIf _lbrdHwIf;

			CommonSys::LoadBoard *_userLbrd;

			// Disallow copies of any kind.
			D2P_LbrdConverter(const D2P_LbrdConverter&);
			D2P_LbrdConverter &operator=(const D2P_LbrdConverter&);
		};

	} // end namespace Phoenix
} // end namespace LTXC
