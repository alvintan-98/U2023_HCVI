#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "testerbus/instrument/InstrConfigurator.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "cap/worker/driver/CapFactory.h"
#include "cmiService.h"

namespace LTXC
{
	namespace CmiCdb {

		class CmiDriver : public Cosmos::CapDriver {
			class ThreadFpgaLoader : public Cosmos::BasicThread {
				Cosmos::AtomicCounter _refCnt;
				const std::string &_swRev;
				std::vector<Core::Instrument*> _instrList;
				Core::FpgaList _busList;
				int _slot;
				Cosmos::BitMask &_slotsToLoad;
				int _loadStatus;
				bool _reboot;
				bool _phxMode;

				~ThreadFpgaLoader(); // Only deletable by managedObject interface.
			public:
				// Allow to be used in a ManagedPointer.
				void incRefCount() { _refCnt.inc(); }
				void destroy() { if (_refCnt.dec()) delete this; }
				//--------------------------------------------------
				ThreadFpgaLoader(std::vector<Core::Instrument*>&, const std::string &swRev, Cosmos::BitMask&, bool phxMode);
				ThreadFpgaLoader(Core::FpgaList&, const std::string &swRev, Cosmos::BitMask&, bool phxMode);

				void Exec();
				unsigned int getSlot() const { return _slot; }
				int    getLoadStatus() const { return _loadStatus; }
				bool       getReboot() const { return _reboot; }

			private: // Disallow any copies.
				ThreadFpgaLoader(const ThreadFpgaLoader&);
				ThreadFpgaLoader &operator=(const ThreadFpgaLoader&);
			};

	        enum loadQuesType {loadUnknown = 0, loadYes = 1, loadNo = 2};
	        Cosmos::ManagedObjectVector<ThreadFpgaLoader> _loadThreadList;
	        std::string _coutBuffer;
	        Cosmos::BitMask _slotsToReLoad;
	        Cosmos::BitMask _forceCpi;
            std::map<int, std::string> _cpiSlotMap;
			enum loadQuesType _loadQues;
			bool _reboot;
			typedef std::pair<Core::InstrumentModule*, Core::TesterBus::InstrConfigurator*> UcfgModule;
			typedef std::map<int, UcfgModule > UnconfigMap;
			UnconfigMap _unconfigMods;

		public:
            // The CMI factory handles the top level CMI CAP commands
            class Factory : public Cosmos::CapFactory {

                CmiService::tcCoutBuffer &_teeLog;
                std::string _swRev;	 // Current loaded SW revision
                bool _isServer;
		bool _disableDialog;

                std::vector<Cosmos::CapImpl::CallbackToken*> _genCpiToks;

            public:
                Factory(bool isServer, CmiService::tcCoutBuffer&, bool disableDialog);
                ~Factory();

                const Cosmos::CapImpl::DriverDesc &getDescription() const;

                Factory   *factoryTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*) { return this; }
                CmiDriver *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

                void doInit (Cosmos::CapContext&);
                void doReset(Cosmos::CapContext&);

                CmiService::tcCoutBuffer &teeLog() const { return _teeLog; }
                bool isServer() const { return _isServer; }

                void setSwRev(const std::string &swRev) { _swRev = swRev; }
                const std::string &getSwRev() const { return _swRev; }

		bool isDlgDisabled() const { return _disableDialog; }

            private: // Disallow any copies.
                Factory(const Factory&);
                Factory &operator=(const Factory&);
            };
			Factory &getMyFactory() const;

        private:
			CmiDriver(Factory &parent);
	        ~CmiDriver(); // Only deleteable by baseClass delete method.

	        // Invoke method
			void simReset  (const Cosmos::Token&, Cosmos::CapContext&);
	        void loadFpga  (const Cosmos::Token&, Cosmos::CapContext&);

			// Set/Gets for internal data.
			void getFpgaLoadStatus(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void getFpgaDone  (const Cosmos::Token&, bool &val, Cosmos::CapContext&);

			void setSwRev     (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void getSwRev     (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			void loadCpi      (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void triggerCpiLoad (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

			void getMessages  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
			void setMessages  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

	        void setFpgaReload(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
	        void setSlotCpiType(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

			void loadFpgaSlots(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void loadInstrCpi (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

			void waitFpgaDone (const Cosmos::Token&, bool&, Cosmos::CapContext&);
			void getReboot (const Cosmos::Token&, bool&, Cosmos::CapContext&);
			void getDisDlg (const Cosmos::Token&, bool&, Cosmos::CapContext&);

	        void loadPlugin   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
			void forceCfg(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

			void loadBusModules(const UnconfigMap&, Cosmos::BitMask&);
	        void chkThreadStatus();

		private: // Disallow copies of any kind.
			CmiDriver(const CmiDriver&);
			CmiDriver &operator=(const CmiDriver&);
		};
	}
}
