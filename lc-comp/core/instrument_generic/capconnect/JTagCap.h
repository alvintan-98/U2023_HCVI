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
 *    InstrGeneric.JTag
 *
*/

#pragma once

#include "instrument_generic/jtag/JTagDevChain.h"
#include "cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace Core {
		namespace InstrGeneric { namespace Cap {

			class JTagPortCap : public Cosmos::CapDriver {
				JTagPort     &_jtag;

				// Used for Device / LoadSvf / IStatus interface.
				JTagDevBase  *_selectedDev;
				std::string   _svfFile;
				std::string   _loadStatus;

				bool _active;
				Cosmos::Mutex::Lock *_lock;

				int _hiPad; // Pad info.
				int _hdPad;
				int _tiPad;
				int _tdPad;

				int _reqSpeed;
				int _scanLen;
				int _portFlgs;

				int _currState;

				Cosmos::ArrayOfOctet _hir; // Pad data
				Cosmos::ArrayOfOctet _hdr;
				Cosmos::ArrayOfOctet _tir;
				Cosmos::ArrayOfOctet _tdr;

				Cosmos::ArrayOfOctet _rdRslt; // Read result of last transaction

				~JTagPortCap(); // Only deletable by baseClass destroy method.

				JTagPortCap(JTagPort&);
				//----------------------------------------------------

				void getName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getPath(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void doesExist(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void hasErr   (const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void errStr   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void setSpeed(const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
				void getSpeed(const Cosmos::Token&, int&, Cosmos::CapContext&);

				void _setPad(int, Cosmos::ArrayOfOctet&, const Cosmos::ConstArrayOfOctet&);
				void padLen (const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
				void getPad (const Cosmos::Token&, int&,  Cosmos::CapContext&);
				void padData(const Cosmos::Token&, const Cosmos::ConstArrayOfOctet&, int,int, Cosmos::CapContext&, bool);

				void _accessPort(Core::HWContext&, bool);
				void portCmds(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void setState(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getState(const Cosmos::Token&, std::string&,       Cosmos::CapContext&);
				void scanLen (const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
				void doScan  (const Cosmos::Token&, const Cosmos::ConstArrayOfOctet&, int,int, Cosmos::CapContext&, bool);
				void rdRslts (const Cosmos::Token&,            Cosmos::ArrayOfOctet&, int,int, Cosmos::CapContext&);

				void selDev  (const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void selDev  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getDev  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getDev  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getDevs (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void devValid(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void getIStat(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getILen (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getICDId(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getICUCd(const Cosmos::Token&, int&, Cosmos::CapContext&);

				void setSvf  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getSvf  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void loadStat(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void loadSvf (const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void loadSvf (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

                bool _doLoad(Cosmos::CapContext&, bool);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					JTagPortCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, JTagPort&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				JTagPortCap(const JTagPortCap&);
				JTagPortCap &operator=(const JTagPortCap&);
			};
		}}
	}
}
