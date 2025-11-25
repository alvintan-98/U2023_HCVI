/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CAP drivers for:
 *    InstrGeneric.Fpga
 *
*/

#pragma once

#include "instrument_generic/fpga/Fpga.h"
#include "cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace Core {
		class Instrument;

		namespace InstrGeneric { namespace Cap {

			class FpgaCap : public Cosmos::CapDriver {
				Instrument       *_inst;
				InstrumentModule *_mod;
				Fpga             *_fpga;
				FpgaLoader       *_imgUpd;
				int              _fpgaIdx;
				std::string      _lastFpgaName;
				~FpgaCap(); // Only deletable by baseClass destroy method.

				FpgaCap(Fpga*);
				//----------------------------------------------------

				void getSlot   (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getMod    (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getName   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getPath   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getImgPath(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getImgName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getImgFeat(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getBuildId(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getDevId  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getUCode  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getDesRev (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getPurDRev(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getExpDRev(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getExpUCod(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void isProged  (const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void isLoaded  (const Cosmos::Token&, bool&, Cosmos::CapContext&);

				//-----------------------------------------------------------------------
				// Set methods used to push loaded image info into session leader config structure.
				void setImgPath(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void setImgName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void setImgFeat(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void setImgBldI(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void setExpUCod(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void setExpDRev(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				// Update triggers move of Image info into FPGA object.
				void updLoadImg(const Cosmos::Token&, bool refOnly, Cosmos::CapContext&, bool);
				// Update triggers move of new Image info into FPGA object.
				void updNewImg(const Cosmos::Token&, int, Cosmos::CapContext&, bool);

				//-----------------------------------------------------------------------
				// Index methods used to access to the FPGA to update.
				void selSlot(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void selMod (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void selFpga(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					FpgaCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, Fpga&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				FpgaCap(const FpgaCap&);
				FpgaCap &operator=(const FpgaCap&);
			};
		}}
	}
}
