#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.               All Rights Reserved.  *
\*************************************************************************/

/*! @file 
  This file contains: The FftPlugin definition.

  Implements loadable library:  libltxcmath.so.

  Layout:

     Math.h         == Userlevel Api : Global Static
     FftHandle.h    == Userlevel Api : OO interface.

     FftPlugin.h    == Internal Plugin API.
     FftHandler.cpp == Implements Global static user methods.
                       Implements FftPlugin manager.
     V215Fft.cpp    == Implements default FFV2.1.5 implementation.

*/
#include "FftHandle.h"  // First include to assure can compile standalone.
#include "cosmlib/silo/SiloFactoryInterface.h"

namespace LTXC
{
	namespace Cosmos {

        namespace FftManager {
            class PluginItf : public SiloFactoryInterface {
                const FftHandle *_drvr;
            protected:
                PluginItf(const char *driverName);
                void install(FftHandle *);  // Where registration happpens.
            public:
                virtual ~PluginItf();
                const FftHandle *getFftHandle() { return _drvr; }

                static const FftHandle &defaultFftHandle(); // Returns default handle.
                static const FftHandle *installFftHandle(const FftHandle*); // Installs new handle, returns prior handle.
                static const FftHandle *installPluginLibrary(const std::string &fftLib, bool fullPath=true); 
                static LTXC::Cosmos::Silo &getSilo();

                PluginItf           (const PluginItf&) = delete; // No Copies
                PluginItf &operator=(const PluginItf&) = delete; // No assignment.
            };
        }
        template <class T> class FftPluginFactory : public FftManager::PluginItf {
        public:
            FftPluginFactory(const char *driverName): PluginItf(driverName) {
                install(new T);
            }
            ~FftPluginFactory() {}
        
            FftPluginFactory           (const FftPluginFactory&) = delete; // No copies.
            FftPluginFactory &operator=(const FftPluginFactory&) = delete; // No assignment
        };
    }
}
