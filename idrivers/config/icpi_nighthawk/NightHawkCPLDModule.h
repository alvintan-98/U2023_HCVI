#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *   Sample instrument plug on module with an IdEeprom.
 *    This module presence is determined by the validId method,
 *    which used the I2c device detect method.
 *
*/
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/generic/InstrumentModule.h"

namespace LTXC
{
	namespace ICpiSupport
	{
		class NightHawkUFM : public Core::HwEeprom
		{
			public:
			   NightHawkUFM(const Core::InstrumentInfo& iInfo, const std::string &name, int size, 
                             const unsigned int cpldAddress,
                             const unsigned int setupAddress,
                             const unsigned int wdatAddress,
                             const unsigned int rdatAddress,
                             const unsigned int nibbleFormat):
                  _cpld(cpldAddress), 
                  _setup(setupAddress), 
                  _wdat(wdatAddress),
                  _rdat(rdatAddress), 
                  _nfmt(nibbleFormat), 
                  Core::HwEeprom(iInfo, name, size) {}
              
				int eRead(Core::HWContext& hc, int addr, unsigned char data[], int size);
				int eWrite(Core::HWContext& hc, int addr, const unsigned char data[], int size, bool preClear, bool byPage);
                bool isAvailable(Core::HWContext& hc);

			private:
				NightHawkUFM(const NightHawkUFM&);
				NightHawkUFM &operator=(const NightHawkUFM&);

                void WriteNHRegister(Core::HWContext& hc, unsigned addr, unsigned value, bool delay);
                void WriteNHCpld(Core::HWContext& hc, unsigned cpldReg, unsigned data);
                unsigned ReadNHRegister(Core::HWContext& hc, unsigned addr);
                unsigned ReadNHCpld(Core::HWContext& hc, unsigned cpldReg);
                void nanoWait(unsigned nsec);
                void usecWait(unsigned usec);
                bool WaitUFMNotBusy(Core::HWContext& hc);
               
				unsigned int _setup;
				unsigned int _wdat;
				unsigned int _rdat;
                unsigned int _cpld;
                unsigned int _nfmt;
		};


		class NightHawkIDUFM : public Core::IdEeprom
		{
			public:
				NightHawkIDUFM(Core::Eeprom* eeprom) : Core::IdEeprom(eeprom) {}

              bool updateInstrId(Core::HWContext& hc);
			  void updateEepromInfo(Core::HWContext& hc, const Core::InstrumentId& instrId);

			private:
				NightHawkIDUFM(const NightHawkIDUFM&);
				NightHawkIDUFM &operator=(const NightHawkIDUFM&);
		};

		class NightHawkCPLDModule : public Core::InstrumentModule
		{
			public:
				NightHawkCPLDModule(Core::InstrumentInfo& iInfo, const std::string &name,
                                                        const unsigned int &cpldAddress,
                                                        const unsigned int &setupAddress,
                                                        const unsigned int &wdatAddress,
                                                        const unsigned int &rdatAddress,
                                                        const unsigned int &nibbleFormat);
				~NightHawkCPLDModule();
				bool validId(Core::HWContext&);
				void hwProbe(Core::HWContext&);
				void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
				const Core::InstrumentId& getId() const { return _modId; }
				Core::Eeprom* findEeprom(const std::string&, std::string *);
				Core::IdEeprom* findIdEeprom() { return &_idEeprom; }

			private:
				Core::InstrumentId	_modId;
				NightHawkUFM	    _hwEeprom;
				Core::IdEeprom      _idEeprom;
//				NightHawkIDUFM      _idEeprom;
                
				NightHawkCPLDModule(const NightHawkCPLDModule&);
				NightHawkCPLDModule&operator = (const NightHawkCPLDModule&);
		};
	} // namespace ICpiSupport
} //namespace LTXC

