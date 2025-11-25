#ifndef _GENERIC_ACCESS_CAP_H_
#define _GENERIC_ACCESS_CAP_H_ 
/*************************************************************************\    
 * (c) Copyright 2002-2012 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *    
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *    
 *   reproduction is prohibited unless authorized in writing by an officer *    
 *   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CAP drivers for:
 *    generic_access
 *
 */
#pragma once

#include <vector>
#include <string>
#include "BlockServant.h"
#include "worker/driver/CapFactory.h"


namespace LTXC
{
  namespace GenericAccess
  {
    namespace Cap {

      class GenericAccessCapDriver;    
      
      // The CAP factory handles CAP commands for the generic access of sh objects facility
      class GenericAccessCapFactory : public Cosmos::CapFactory 
      {
      private: // Disallow any copies.
	GenericAccessCapFactory (const  GenericAccessCapFactory&);
	GenericAccessCapFactory &operator=(const GenericAccessCapFactory&);

	Cosmos::CapImpl::DriverDesc _myDescription;
	bool _verbose;	 // If Verbose, print message for each command executed.
	bool _execbusy;	 // simulate exec busy
	
	void setVerbose (const Cosmos::Token&, bool val, Cosmos::CapContext&, bool);
	void setExecBusy (const Cosmos::Token&, bool val, Cosmos::CapContext&, bool);
	
      public:
	GenericAccessCapFactory();
	~GenericAccessCapFactory();
	
	const Cosmos::CapImpl::DriverDesc &getDescription() const { return _myDescription; };
	
	GenericAccessCapFactory *factoryTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*) { return this; }
	GenericAccessCapDriver  *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
	
	void doInit (Cosmos::CapContext&);
	void doReset(Cosmos::CapContext&);
	
	bool getVerbose() { return _verbose; }
	bool getExecBusy() { return _execbusy; }
      };


      // create unison blocks
      class UnisonBlockFactory
      {
      private: // Disallow copies of any kind.
	UnisonBlockFactory(const UnisonBlockFactory&);
	UnisonBlockFactory &operator=(const UnisonBlockFactory &);
      public :
	UnisonBlockFactory();
	~UnisonBlockFactory();
	UnisonBlockBase* CreateUnisonBlock ( const std::string &objtype, const std::string &objname );
      };
      
      
      // server part of the CAP implementation
      class GenericAccessCapDriver : public Cosmos::CapDriver 
      {
      private: // Disallow copies of any kind.

	GenericAccessCapDriver(const GenericAccessCapDriver&);
	GenericAccessCapDriver &operator=(const GenericAccessCapDriver&);
	
      protected:

	std::string m_objfinder; 	
	std::string m_pinfinder;	
	UnisonBlockBase* m_block; // array of instance models

	void SetUnisonBlock ( UnisonBlockBase *foo );
	UnisonBlockBase *GetUnisonBlock();
	void RemoveUnisonBlock();

      public:

	GenericAccessCapDriver( GenericAccessCapFactory& parent );
	~GenericAccessCapDriver();
	
	GenericAccessCapFactory &getMyFactory() const { return static_cast<GenericAccessCapFactory&>(getParent()); }

	// set/get item, list, table data as a string
	void setServant(const Cosmos::Token &token, const std::string& sVal, Cosmos::CapContext &cxt, bool);
	void getServant(const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &cxt);
  
 	// pattern to access
	void setPattern(const Cosmos::Token &token, const std::string& sVal, Cosmos::CapContext &cxt, bool);
	void getPattern(const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &cxt);

	// general object finder
	void setObjectFinder(const Cosmos::Token &token, const std::string& sVal, Cosmos::CapContext &cxt, bool);
	void getObjectFinder(const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &cxt);

	// general pin finder
	void setPinFinder(const Cosmos::Token &token, const std::string& sVal, Cosmos::CapContext &cxt, bool);
	void getPinFinder(const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &cxt);

	void invokeAction(const Cosmos::Token&, Cosmos::CapContext&); // do we need this?

	// pull notification
	void regNotification(const Cosmos::Token&, const Cosmos::ConstArrayOfLongLong&, int, int, Cosmos::CapContext&, bool );
	void numNotification(const Cosmos::Token &token, int& sVal, Cosmos::CapContext &cxt);
	void getNotification(const Cosmos::Token &token, std::string& sVal, Cosmos::CapContext &cxt);
 	
 
	//----------------------------------------------------
	// All access is thru registered cap interface which is
	//  managed by our Factory which is only object with access.
	friend class GenericAccessCapFactory;
      };


    } // namespace Cap
  } // namespace GenericAccess
} // namespace LTXC

#endif // _GENERIC_ACCESS_CAP_H_

