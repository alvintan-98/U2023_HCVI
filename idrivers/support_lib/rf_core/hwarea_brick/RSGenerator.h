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
// RFSystem::Generator specialization for R&S generators.

#include "RFCommonBrick.h"
//#include "RssGenWrapper.h"

namespace LTXC
{
	namespace RFSystem {

		struct RSGenLimits : public Generator::BasicLimits {
			enum RSOptions { IsStacked = 0x100 }; // Added to genOptions flag.
			double minMod;
			double dfltDelay;
			double attnDelay;
			RSGenLimits(double minDbm, double maxDbm, double minHz, double maxHz, double minMod, double dly, double atnDly=0, bool stacked=false);
			RSGenLimits();
		};

		class RSGenerator : public Generator {
			RSGenLimits   _limits;
			//RssGenWrapper _rsGen; 
		protected:
			virtual ~RSGenerator(); // Should never be deleted, lives till process dies.
		public:
			RSGenerator(const Core::InstrumentInfo&, int, const std::string &s="");
			void finalizeConfig();

			static void registerDefaultLimits(const std::string &genName, const RSGenLimits&);
			static const RSGenLimits &getDefaultLimits(const std::string &genName);

			virtual const RSGenLimits &getLimits() const { return _limits; }

			virtual void sendCommand(Core::HWContext&, int, double d1=-1e-20, double d2=-1e-20);
			virtual void sendCommand(Core::HWContext&, const std::string&);
			virtual std::string readResponse(Core::HWContext&);

			RSGenerator(const RSGenerator&) = delete; // No copies
			RSGenerator &operator=(const RSGenerator&) = delete; // No assignment
		};
	}
}
