#pragma once
/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  UILB is a DCV Modular "Chicklet-style" LoadBoard driver for Xseries
 *   A specialized loadboard with plug-in modules for each slot.
 *   The loadboard provides 1 to 4 DutBuses, one per cage.
 *   A CPLD on one of the DutBus registers creates an I2C bus
 *   with a chicklet at each cage-relative address.
 *   If the Chicklet is present it will contain an ID/GPIO device (PCA9501)
 *
 *   The UILB also contains muxes and relays for measuring DUT power supplies
 *   and testing continuity.  These are controlled by another a PCA9501
 *   on the loadboard itself (not an actual chicklet).
*/
#include "DutBusI2c.h"

#include "config/infrastructures/XseriesInfrastruc/loadboard/XseriesLoadBoard.h"

namespace LTXC {
namespace Xseries {

		class UILB_Lbrd : public Xseries::LoadBoard {
		protected:
			// Constructor/destructor
			UILB_Lbrd(const Core::InstrumentId&, CommonSys::LoadBoard::HwInterface&);
			~UILB_Lbrd();

		public:
			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const = 0;
			const std::string &getName() const;

			// Determine what Fingers/Chicklets are present.
			void hwProbe   (Core::HWContext&);
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);
			void fastReset(Core::HWContext&) {} 

		protected:
			void selfReset(Core::HWContext&);
			bool applyPowerAndReset(Core::HWContext&, bool forceReset=true);

			// Core::I2C_Gpio _chickletZero;

			Core::I2C_Bus &_getI2cBus(int);

		private:
			// UILB has one I2C per crate for communicating with the chicklets.  The
			// I2C master is a CPLD, which talks to the SSBA via the DutBus
			// interface.
			Xseries::DutBusI2c _i2c0;
			Xseries::DutBusI2c _i2c1;
			Xseries::DutBusI2c _i2c2;
			Xseries::DutBusI2c _i2c3;
			Cosmos::Mutex  _mut;

			// Disallow copies of any kind.
			UILB_Lbrd(const UILB_Lbrd&);
			UILB_Lbrd &operator=(const UILB_Lbrd&);
		}; // end UILB_Lbrd

	class CX_UILB_Lbrd : public UILB_Lbrd
	{
	public:
		CX_UILB_Lbrd(const Core::InstrumentId&, CommonSys::LoadBoard::HwInterface&);
		~CX_UILB_Lbrd();
		const std::string &getFactoryName() const;
	private:
		CX_UILB_Lbrd(const CX_UILB_Lbrd&);
		CX_UILB_Lbrd &operator=(const CX_UILB_Lbrd&);
	}; // end CX_UILB_Lbrd

	class EX_UILB_Lbrd : public UILB_Lbrd
	{
	public:
		EX_UILB_Lbrd(const Core::InstrumentId&, CommonSys::LoadBoard::HwInterface&);
		~EX_UILB_Lbrd();
		const std::string &getFactoryName() const;
	private:
		EX_UILB_Lbrd(const EX_UILB_Lbrd&);
		EX_UILB_Lbrd &operator=(const EX_UILB_Lbrd&);
	}; // end EX_UILB_Lbrd

	class EX_UILBII_Lbrd : public UILB_Lbrd
	{
	public:
		EX_UILBII_Lbrd(const Core::InstrumentId&, CommonSys::LoadBoard::HwInterface&);
		~EX_UILBII_Lbrd();
		const std::string &getFactoryName() const;
		const std::string &getName() const;
		const std::string &getInstallDir() const;
	private:
		EX_UILBII_Lbrd(const EX_UILBII_Lbrd&);
		EX_UILBII_Lbrd &operator=(const EX_UILBII_Lbrd&);
	}; // end EX_UILBII_Lbrd

} // end namespace Xseries
} // end namespace LTXC
