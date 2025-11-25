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
//  HMM Brick and Module specialization from: 
//    RFCommonBrick - RFSystem::Brick and RFSystem::Module
//
//-------------------------------------------------------------------------------------
#include "support_lib/rf_core/hwarea_brick/RFCommonBrick.h"
#include "hmm_module.h"

namespace LTXC
{
	namespace RFSystem
	{
		class MsbModule;
	}

	namespace Core
	{
		class HwContext;
	}
}


namespace mmWave_HMM
{
	class HMM_MODULE;
	//----------------------------------------------------------------------------------
	class HMM_BRICK : public LTXC::RFSystem::MsbBrick {
		std::vector<int> _portIds;
	public:
		HMM_BRICK(LTXC::Xseries::RF_ModuleSupportBoard&, int);
		~HMM_BRICK();
		void finalizeConfig(); // Put all the modules

		virtual LTXC::RFSystem::MsbModule *getMuxModule(int muxId) const;
		virtual HMM_MODULE *getPortModule(int portId) const;
		virtual int getPortId(int portId) const; // Reverse lookup from ModId
		virtual int getMuxId(int modId)  const; // No muxs on hmm
		virtual int getNumPortModules() const { return _portIds.size(); }

		virtual void initialize(LTXC::Core::HWContext&); // For program startup.
		virtual void shutdown(LTXC::Core::HWContext&); // For program shutdown.
		virtual void reset(LTXC::Core::HWContext&, bool full=false);

		virtual double readMonitor(LTXC::Core::HWContext&, int, double wait=1e-3);

		virtual void dump(LTXC::Core::HWContext&, std::ostream&, const std::string &offs="");

		bool ProbeModules();

		const unsigned short GetRevision() const;

		HMM_BRICK(const HMM_BRICK&) = delete;  // No copies
		HMM_BRICK &operator=(const HMM_BRICK&) = delete; // No assignment
	
	private:
		unsigned short ReadReg16(const unsigned short address, const unsigned short sim_value);
		void WriteReg16(const unsigned short address, const unsigned short value);
		double ReadADC(LTXC::Core::HWContext &hwc, const unsigned short input);
	};
	//----------------------------------------------------------------------------------
}
