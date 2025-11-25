#pragma once
/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    


#include <string>

namespace LTXC
{
    namespace Core {
        class InstrumentId;
    }
	namespace Phoenix {
		class InstrFactoryItf;
    }
	namespace Tailor {
        class TailorHwInterface;
        class TailorInstrModule;

		//-------------------------------------------------------------------
		class TailorFactoryItf {
		public:

            enum ModuleType { BowTie_V1, TopHat_V1 };
            
            //Tailor Tuxedo derived types
			TailorFactoryItf(const char *factoryName, enum ModuleType);
            
            // Supports various TopHat support boards, such as the RF32_Adapter(Viper)
			TailorFactoryItf(const char *factoryName, const std::string &parInstrName); 
			virtual ~TailorFactoryItf();

			static TailorFactoryItf *findFactory(const Core::InstrumentId&);
			static TailorInstrModule *createModule(const Core::InstrumentId&,
                                                   Tailor::TailorHwInterface&);

			virtual TailorInstrModule *create(const Core::InstrumentId&,
                                              Tailor::TailorHwInterface&) =0;

            // TailorModules must identify there provided drivers.
			virtual void identifyUnisonIDrivers() =0;

			const std::string &name();
			const std::string &findInstallDir();
			enum ModuleType moduleType() const { return _modType; }

			virtual bool isTopHat() const { return _modType == TopHat_V1; }

		private:
            // The Top-level Phoenix<Tailor> instrument factory we are implemented by.
            Phoenix::InstrFactoryItf *_instrFac; // This allows sim support.
            enum ModuleType _modType; // Helps sim/verify Tailor config

            //< Disallowed copies of any type.
			TailorFactoryItf(const TailorFactoryItf&);
			TailorFactoryItf &operator=(const TailorFactoryItf&);
		};
		//-------------------------------------------------------------------
	}
}
