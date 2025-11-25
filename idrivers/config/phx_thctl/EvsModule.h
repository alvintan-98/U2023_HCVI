#ifndef _PHOENIX_THCTL_EVS_MODULE_H_
#define _PHOENIX_THCTL_EVS_MODULE_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix THCTL::EVS_Module
 *    The config object for the EVS fpga on the THCTL.
 *     This object provides the standard FPGA support needs.
 *
 *   ImaFabric handles the function aspects (event/status) support.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"

namespace LTXC
{
	namespace Phoenix {
		class ThctlImaFabric;

		class EvsModule : public Core::InstrumentModule {
			Core::JTagFpga     _myFpga;
			Core::RegisterBus& _myBus;
			ThctlImaFabric *_imaFabric;

		public:
			EvsModule(Core::InstrumentInfo&, Core::RegisterBus&);
			~EvsModule();

			void establishImaFabric(ThctlImaFabric&);

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			virtual void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			virtual void addTestHydrants(Core::TestSupport::HydrantSet&) const;

			void setJTagDev(Core::JTagDevice*);
			static const Core::JTagDevice::DevControl &getJTagDevControl();

			void updateAttribute(const std::string &tok, const std::string &val) {
				setAttribute(tok, val); } // Allow ThctlImaFabric to update tokens.

            void displayExtra(Core::HWContext& context, std::ostream &str, 
                              Core::ConfigDisplay::Flags flgs, const std::string &offsIn) const;

		private:
			// Called prior to FPGA loading.
			void configInitialize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			// Disallow copies of any kind.
			EvsModule(const EvsModule&);
			EvsModule &operator=(const EvsModule&);
		};
	}
}

#endif //_PHOENIX_THCTL_EVS_MODULE_H_
