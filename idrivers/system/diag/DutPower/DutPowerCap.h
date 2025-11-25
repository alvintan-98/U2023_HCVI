#pragma once
// *************************************************************************
//  (c) Copyright 2017 Xcerra Corporation, unpublished work.
//  This computer program includes Confidential, Proprietary Information
//  and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
//  reproduction is prohibited unless authorized in writing by an officer
//  of Ltx-Credence.  All Rights Reserved.
//
//  Module:  DutPowerCap.h
//
//  Purpose: Definition of a CAP interface to querry an X-series tester
//           regarding the state of DUT power.
//
// *************************************************************************
/*! @file
*
*  CAP drivers for:
*    DUTPWR
*
*/

#include "cap/worker/driver/CapFactory.h"

namespace LTXC {
    namespace DCV {
	namespace DUTPWR {
	    class DutPowerCapDriver;
	    // The DutPower CAP factory handles CAP commands
	    class DutPowerCapFactory : public Cosmos::CapFactory 
	    {
		Cosmos::CapImpl::DriverDesc _myDescription;
		//	    LTXC::DCV::PDB::PersistentDb* m_PersistentDb;
		bool _verbose;	 // If Verbose, print message for each command executed.
		void setVerbose (const Cosmos::Token&, bool val, Cosmos::CapContext&, bool);

	    public:
		DutPowerCapFactory();
		~DutPowerCapFactory();

		const Cosmos::CapImpl::DriverDesc &getDescription() const {return _myDescription; };

		DutPowerCapFactory *factoryTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*) { return this; }
		DutPowerCapDriver  *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

		void doInit (Cosmos::CapContext&);
		void doReset(Cosmos::CapContext&);

		bool getVerbose() { return _verbose; }

	    private: // Disallow any copies.
		DutPowerCapFactory(const DutPowerCapFactory&);
		DutPowerCapFactory &operator=(const DutPowerCapFactory&);
	    };
		
	    class DutPowerCapDriver : public Cosmos::CapDriver 
	    {
	    public:
		DutPowerCapDriver(DutPowerCapFactory& parent);  //, LTXC::DCV::PDB::PersistentDb& pdb);
		~DutPowerCapDriver();

		DutPowerCapFactory &getMyFactory() const { return static_cast<DutPowerCapFactory&>(getParent());}

		void getDutPowerState(const Cosmos::Token& token, bool& bVal, Cosmos::CapContext& cxt);

	    private: // Disallow copies of any kind.
		DutPowerCapDriver(const DutPowerCapDriver&);
		DutPowerCapDriver &operator=(const DutPowerCapDriver&);
	    };
	} // namespace DUTPWR
    } // namespace DCV
} // namespace LTXC
