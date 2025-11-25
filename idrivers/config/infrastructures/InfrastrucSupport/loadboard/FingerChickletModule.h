#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  DCV Modular "Finger&Chicklet" LoadBoard driver for the Phoenix system
 *   A specialized loadboard with plug-in modules for each slot.
 *    The loadboard provides an I2C bus to each slot.
 *     If the Finger / Chicklet is present it will contain a ID/GPIO device.
 *      FingerId   = device 0xB0.
 *      ChickletId = device 0xB1.
 *
*/
#include "instrument_generic/i2c/I2cPca9501.h"                               // for I2C_Pca9501
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"         // for LoadBoard

namespace LTXC {
namespace CommonSys {

	class FingerChickletFactoryItf;  // forward

	// Basic Fingerboard/Chicklet module.

	class FingerChickletModule : public Core::InstrumentModule {
		CommonSys::LoadBoard  &_parent; // Could be Mainstreet or UILB
		Core::I2C_Bus     *_i2c;
		Core::I2C_Pca9501  _pca9501;
		Core::IdEeprom      *_modIep;
		Core::InstrumentId _modId;
	public:
		FingerChickletModule(CommonSys::LoadBoard &par, const std::string& name, Core::I2C_Bus& i2c, int devId);
		virtual ~FingerChickletModule();

		Core::I2C_Bus     *getI2C();
		const Core::InstrumentId &getId() const { return _modId; }
		Core::IdEeprom    *findIdEeprom()       { return _modIep; }
		bool    validId(Core::HWContext&);

		virtual Core::Eeprom *findEeprom(const std::string&, std::string*);
		void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

		// An empty selfReset() is inherited from the InstrumentConfig base class
		// virtual void selfReset(Core::HWContext& ) {};

		// Find a FingerChicklet object by name (without compile-time binding).
		static FingerChickletFactoryItf *findFingerChickletFactory(const Core::InstrumentId &FCId);

	protected:
		// Give derived classes access to the PCA9501 data port:
		void readPort (Core::HWContext &hwc, unsigned char &data) { _pca9501.readPort(hwc, data); };
		void writePort(Core::HWContext &hwc, const unsigned char data) { _pca9501.writePort(hwc, data); };

	private: // Disallow copies of any kind.
		FingerChickletModule(const FingerChickletModule&);
		FingerChickletModule &operator=(const FingerChickletModule&);
	};


// FingerChicklet factory Interface class(es)
class FingerChickletFactoryItf : public Cosmos::SiloFactoryInterface {
	const std::string _strName; 
	std::string _installDir; // the installation directory
public:
	FingerChickletFactoryItf(const Cosmos::PooledString&);
	virtual ~FingerChickletFactoryItf();

	static Cosmos::Silo &getSilo();

	virtual FingerChickletModule *create(
		CommonSys::LoadBoard &par,
		const std::string& name, Core::I2C_Bus& i2c, int devId) =0;

	const std::string &name() const { return _strName; }
	const std::string &findInstallDir(); // Updates _installDir if not set.

private: //< Disallowed copies of any type.
	FingerChickletFactoryItf(const FingerChickletFactoryItf&);
	FingerChickletFactoryItf &operator=(const FingerChickletFactoryItf&);
};  // class FingerChickletFactoryItf

template <class T> class FingerChickletFactory : public FingerChickletFactoryItf {
public:
	FingerChickletFactory(const char *instrName) :
		FingerChickletFactoryItf(Cosmos::PooledString(instrName)) {}
	~FingerChickletFactory() {}

	virtual FingerChickletModule *create(
		CommonSys::LoadBoard &par,
		const std::string& name, Core::I2C_Bus& i2c, int devId)
	{
		return new T(par, name, i2c, devId);
	}

private: //< Disallowed copies of any type.
	FingerChickletFactory(const FingerChickletFactory&);
	FingerChickletFactory &operator=(const FingerChickletFactory&);
};  // class FingerChickletFactory

}; // end namespace CommonSys
}; // end namespace LTXC
