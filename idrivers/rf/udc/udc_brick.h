#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//
//  UDC Brick and Module specialization from: 
//    RFCommonBrick - RFSystem::Brick and RFSystem::Module
//
//-------------------------------------------------------------------------------------
#include "support_lib/rf_core/hwarea_brick/RFCommonBrick.h"

namespace mmWave_UpDownConverter
{
	//----------------------------------------------------------------------------------
	class UD_RSModule {
		const int _modId;
		LTXC::Core::InstrumentModule &_configMod; // Config module object.
		virtual ~UD_RSModule();  // Should never be deleted, lives till process dies.
	public:
		UD_RSModule(LTXC::Core::InstrumentModule&, int);

		int                                getModuleId() const { return _modId; }
		const LTXC::Core::InstrumentId          &getId() const { return _configMod.getId(); }
		const LTXC::Core::InstrumentInfo &getInstrInfo() const { return _configMod.getInstrInfo(); }
		LTXC::Core::InstrumentModule     &getConfigMod() const { return _configMod; }
			
		virtual void sendCommand(LTXC::Core::HWContext&, int, double, double);
		virtual void sendCommand(LTXC::Core::HWContext&, const std::string&);
		virtual std::string readResponse(LTXC::Core::HWContext&);

		virtual void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");

		UD_RSModule(const UD_RSModule&) = delete; // No copies.
		UD_RSModule &operator=(const UD_RSModule&) = delete; // No assignment
	};

	class UDC_BRICK : public LTXC::RFSystem::MsbBrick {
		typedef std::map<int, UD_RSModule*> RSModMap;
		RSModMap _rsMods;
		std::vector<int> _portIds;
		std::vector<int> _muxIds;

		virtual ~UDC_BRICK();  // Should never be deleted, lives till process dies.
	public:
		UDC_BRICK(LTXC::Xseries::RF_ModuleSupportBoard&, int);
		void finalizeConfig(); // Put all the modules

		virtual LTXC::RFSystem::MsbModule  *getMuxModule(int portId) const;
		virtual LTXC::RFSystem::MsbModule *getPortModule(int muxId) const;
		virtual int getPortId(int modId) const; // Reverse lookup from ModId
		virtual int getMuxId(int modId)  const;

		virtual int         getNumUdModules() const { return _rsMods.size(); }
		virtual UD_RSModule *getUdModule(int) const;

		virtual void initialize(LTXC::Core::HWContext&); // For program startup.
		virtual void shutdown(LTXC::Core::HWContext&); // For program shutdown.
		virtual void reset(LTXC::Core::HWContext&, bool full=false);

		virtual void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");

		UDC_BRICK(const UDC_BRICK&) = delete;  // No copies
		UDC_BRICK &operator=(const UDC_BRICK&) = delete; // No assignment
	};
	//----------------------------------------------------------------------------------
}


