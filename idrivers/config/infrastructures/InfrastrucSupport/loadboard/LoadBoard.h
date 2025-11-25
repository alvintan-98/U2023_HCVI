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
 *  Base class for LoadBoards of all system types
 *
 *  This class exists to support the rule that concrete instruments in the 
 *  plugins/hw/optional directory cannot depend on one another.
 *  This lets us create a concrete LoadBoardHandler that persists in the 
 *  instrument table for the life of the program as well as concrete 
 *  LoadBoards (or classes derived from LoadBoard) that may come 
 *  and go during the life of a program.
 * 
 *  Includes the LoadBoard Factory Silo used to register 
 *   and create the identified loadboard on the system.
 *
*/
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "cosmlib/silo/SiloFactoryInterface.h"
#include "instrument_generic/spi/SpiBus.h"

namespace LTXC {
namespace CommonSys { // Common to all system types

class LoadBoard : public Core::Instrument {
public:

	enum { VP3p3=0x0001, VP5p0 =0x0002, VP12p0=0x0004, VP15p0=0x0008,
		   VN3p3=0x0010, VN5p0 =0x0020, VN12p0=0x0040, VN15p0=0x0080,
		   V5Rly=0x0100, V15Rly=0x0200, Bulk48=0x0400, VP24p0=0x0800,
           NotAlive=0x80000000
	} PowerMask;

	// This is the base class for the SDUModule::LbrdIf
	// It will also be used for the SSBA and DIBU
	class HwInterface {
	public:
		HwInterface() {}
		virtual ~HwInterface() {}

		// Provider is the bottom level instrument implementing the LbrdInterface.
		virtual const Core::InstrumentInfo &getProvider() const =0;
		// Parent is the top level instrument implementing the LbrdInterface.
		virtual const Core::InstrumentInfo &getParent() const {
			return getProvider(); }

		// LbrdHandler manages the loadboard instrument supporting redetection.
		virtual Core::Instrument &getHandler() =0;

		virtual bool isLbrdPresent(Core::HWContext&)  =0;
		virtual bool isHvAuthorized(Core::HWContext&) =0;
		virtual bool isLbrdPowerOk(Core::HWContext&)  =0;
		virtual bool isLbrdPowerEnable(Core::HWContext&) =0;

        // Common backplane enable used to control whether instruments can connect to DUT.
		virtual bool isDutSiteEnableOn(Core::HWContext&) { return true; }
        //  In DCV/Apps debug, the system enable may be over-ridden by SW.  Returns prior state.
        //    For DMDx it is SW.  Xseries is HW switch.  DMD does not use (yet).
        typedef enum { DutSiteQuery =-1, DutSiteDefault = 0, DutSiteForceOFF =2, DutSiteForceON = 3 } DutSiteForce; 
		virtual DutSiteForce setDutSiteEnable(Core::HWContext&, DutSiteForce) { return DutSiteDefault; }

		virtual bool isCalBusBusy(Core::HWContext&)   =0;

		virtual int  lbrdPowerAvailable() const =0; // returns available power mask.
		// Turning non-available power is an exception.
		virtual bool lbrdPowerEnable(Core::HWContext&, int pwrMask) =0;
		virtual bool lbrdPowerCheck (Core::HWContext&, int pwrMask) =0;

		// Master Link CBit access.
		virtual void cBitControl(Core::HWContext&, const Cosmos::BitMask &msk, 
								 const Cosmos::BitMask &data) =0;
		virtual void cBitStatus (Core::HWContext&, const Cosmos::BitMask &msk, 
								 Cosmos::BitMask &data) =0; 

		// All loadboards (PHX, DMD, and Xseries) contain
		// an ID-I2C bus (self powered) exclusively for the 
		// loadboard IDeeprom (Id/History/CalData).
		virtual Core::I2C_Bus &idI2c() =0;

		// Optional GeneralPurpose I2C-Bus.
		virtual Core::I2C_Bus &i2cBus() =0;

		// Optional GeneralPurpose SPI-Bus.
		virtual Core::SPI_Bus &spiBus() =0;

		// Optional GeneralPurpose RegisterBus(8bit address / 16bit data);
		virtual Core::RegisterBus &regBus() =0;

	private: // Disallow copies of any kind;
		HwInterface(const HwInterface&);
		HwInterface &operator=(const HwInterface&);
	};
	//-------------------------------------------------

	LoadBoard(const Core::InstrumentId&, HwInterface&);
	LoadBoard(const Core::InstrumentId&, const std::string &hwIfName);
	virtual ~LoadBoard();

	static const Core::InstrumentId &adapterWithNoLbrd();
	static const Core::InstrumentId &notPresentLbrd();
	static const Core::InstrumentId &nonEepromLbrd();

	virtual const std::string &getInstallDir() const;

	virtual HwInterface &getHwInterface();
	virtual void addLbrdIf(HwInterface&) {};
	virtual Core::Eeprom &getUserData();

	void print(std::ostream&) const;
	const std::string &xmlTagName() const;

	// Methods to be subclassed.
	virtual bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }
	virtual void instantiateDrivers() {}
	virtual void hwProbe (Core::HWContext &) {};
	virtual bool applyPowerAndReset(Core::HWContext&, bool forceReset) {return true;};

private: // A loadboard has no direct resources so interfaces are private to disallow extension.
	int  getResourceSpaceSize() const { return 0; }
	void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs) {};
	bool validateResources(const Cosmos::BitMask&, const std::string&) { return false; }
	// The following MUST use the default resource Items must be consistent for the Instrument.
	std::string getPogoId(const Core::ResourceItem &rItem) { return Instrument::getPogoId(rItem); }
	const Core::ResourceItemList &getResourceItemList() { return Instrument::getResourceItemList(); }
	const Core::ResourceItem &getResourceItem(const std::string &pid) const { return Instrument::getResourceItem(pid); }
	
	// LoadBoard Bus module, registers the HwInterface Ports(I2c,Spi,RegBus).
	class LoadBoardBusSM : public Core::InstrumentBusSM {
		Core::EventLink _eLink;
		HwInterface *_hwIf;
		std::vector<Core::Eeprom*> _lbrdEeps; // For direct (raw) access mode. (diags/debug).
	public:
		LoadBoardBusSM(const Core::InstrumentInfo&, const std::string&);
		~LoadBoardBusSM();
		void finalizeConstruction(HwInterface&); // cage 0 interface
		HwInterface &getHwInterface();
		void print(std::ostream &str) const;

		void registerEeprom(Core::Eeprom&);
		Core::Eeprom *findEeprom(const std::string&, std::string *nameList=0);

		// The default (non active loadboad) is always alive and has no errors.
		Core::RegisterBus &getAssignedRegBus(int);
		Core::EventLink &getEventLink() { return _eLink; }
		bool isAlive(Core::HWContext&, std::ostream*) const     { return true; } 
		bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }
		void busInit () {}

	private: // Disallow copies of any kind.
		LoadBoardBusSM(const LoadBoardBusSM&);
		LoadBoardBusSM &operator=(const LoadBoardBusSM&);
	};
protected:
	LoadBoardBusSM   _myBus;

private: // Disallow copies of any kind.
	LoadBoard(const LoadBoard&);
	LoadBoard &operator=(const LoadBoard&);

}; // end class LoadBoard

//-----------------------------------------------------------------------------
class LoadBoardFactoryItf : public Cosmos::SiloFactoryInterface {
	const std::string _strName; 
	std::string _installDir; // the installation directory
public:
	LoadBoardFactoryItf(const Cosmos::PooledString&);
	virtual ~LoadBoardFactoryItf();

	static Cosmos::Silo &getSilo();

	virtual LoadBoard *create(const Core::InstrumentId&, LoadBoard::HwInterface&) =0;

	virtual void identifyUnisonIDrivers() =0;

	const std::string &name() const { return _strName; }
	const std::string &findInstallDir(); // Updates _installDir if not set.

private: //< Disallowed copies of any type.
	LoadBoardFactoryItf(const LoadBoardFactoryItf&);
	LoadBoardFactoryItf &operator=(const LoadBoardFactoryItf&);
};

//-----------------------------------------------------------------------------
template <class T> class LoadBoardFactory : public LoadBoardFactoryItf {
public:
	LoadBoardFactory(const char *instrName): LoadBoardFactoryItf(Cosmos::PooledString(instrName)) {}
	~LoadBoardFactory() {}

	LoadBoard *create(const Core::InstrumentId &brdId, LoadBoard::HwInterface &fabric) {
		return new T(brdId, fabric); 
	}

	void identifyUnisonIDrivers() {
		T::identifyUnisonIDrivers(); // Registered Loadboards must provide a static identifyUnisonIDrivers method.
	}

private: //< Disallowed copies of any type.
	LoadBoardFactory(const LoadBoardFactory&);
	LoadBoardFactory &operator=(const LoadBoardFactory&);
};
//-----------------------------------------------------------------------------

} // end namespace CommonSys
} // end namespace LTXC 
