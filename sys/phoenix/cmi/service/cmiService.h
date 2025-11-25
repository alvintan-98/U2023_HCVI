#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  system "configuration management interface" (cmi) Server Library.
 *    runs from executables: cmiService / cmiServer 
 *     cmiService= is expected to be an individual temporary runtime process
 *     cmiServer=  runs as the new HW system manager supporting unison instancing.
 *      from a configuration standpoint both processes run the same config code.
 *
 *   This is the top-level mechanism for stuffing the 
 *    TesterBus::InstrumentTable FPGA revision information. 
 *    By default the FPGA images are loaded where needed.
 *
 *   "-noload" option triggers passive startup without FPGA loading.
 *
 *   A standalone "bootTP" sequence is used to determine system inventory.
 *
 *	    Step1: BusDetect                = System HW type determined.
 *      Step2: Instantiate instruments  = Instrument identified and created.
 *      Step3: InstrumentTable config   = Databus access established.
 * load= Step3B: PowerOnReset           =  Issues hard-reset to instrument
 *      Step4: Probe instruments        = Instruments determine available pieces.
 *      Step5: Configure ResourceManager= System resourceTable established.
 *      Step6: Configure instruments    = Determine instrument / fpga status.
 * load= Step6B: Load Needed FPGA's     =  Loads fpgas as needed.
 *      Step7:  Initialize Instruments  = Initialize instrument state.
 *
*/
#include "cosmlib/xml/XmlParser.h"
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/InfrastrucSupport/configuration/ConfigParser.h"

namespace LTXC {
    namespace Cosmos {
        class CapFactory;
    }

	namespace CmiCdb { // CmiService is global to all systems now, Xseries, Diamond, Dmdx.
        
		class InstrRevisionInfo;

		// Top level class for the CMI service
		class CmiService {
		public:
			class tcCoutBuffer : public std::streambuf {
			protected:
				tcCoutBuffer() {}
				virtual ~tcCoutBuffer() {}
			public:
				virtual std::ostream &getLogFile() =0;
				virtual void getBuffer(std::string *, std::string &) =0; // Get the accumulated contents of the buffer and clear it out
				virtual void addBuffer(std::string *) =0; // Add a string buffer for accumulating std::cout
				virtual void delBuffer(std::string *) =0; // Remove a string buffer
			private: // Disallow copies of any kind.
				tcCoutBuffer(const tcCoutBuffer&);
				tcCoutBuffer &operator=(const tcCoutBuffer&);
			};
            static const std::string &getCmiLogPath();
            static tcCoutBuffer *getTeeLog(const std::string&);
            static bool doUserQuery(const std::string &query, const std::string &title, bool ok_YesNo, bool doWait);
                
			CmiService(int argc, char *argv[], tcCoutBuffer&);
			~CmiService();

            void parseConfigFile(int argc, char *argv[]);
			void bootTP(); // Must call parseConfigFile prior to calling bootTP.
			bool isServerMode() const { return serverMode; }

		private:
			typedef std::vector<Cosmos::PooledString> NameList;
            Cosmos::CapFactory *_myFactory;

			bool displayAll;
			bool loadFpgas;
			bool serverMode;
			bool regDrivers;
			bool forceReload;
			bool noHwProbe; // For cmiService startup with minimal HW setup (instrument top-level valid but not lower modules).
			bool busInit;

			bool doFpgaLoad()      const { return loadFpgas; }
			bool registerDrivers() const { return regDrivers; }

			// cout Buffer manager to tee FPGA loading output for return to CAP interface.
			tcCoutBuffer &_teeLog;

			bool _disableFpgaDlg;
			bool _overrideFpgaDlg;

            CommonSys::ConfigParser _hintConfig; // fill in hint / simulated instruments from unison_config

			bool processInput(int argc, char *argv[]);
			void printHelp();

			//-----------------------------------------------------
			// Xml extraction methods.
			void processTagList(const Cosmos::XmlParser::TagList&);
			void processInstrDepends(Cosmos::XmlParser::TagSection*);
			void processInstrVariation(Cosmos::XmlParser::TagSection*, InstrRevisionInfo*);
            void processInstrFwRef(Cosmos::XmlParser::TagSection*, InstrRevisionInfo*, const std::string&, const std::string&);
			void processInstrFwRev(Cosmos::XmlParser::TagSection*, InstrRevisionInfo*, const std::string&, const std::string&);
			typedef std::vector<std::pair<std::string,std::string> > FpgaRevs;
			void processInstrFwInstall(Cosmos::XmlParser::TagSection*, InstrRevisionInfo*, const std::string&, 
									   const std::string&, const std::string&, const std::string&, 
									   const std::string&, FpgaRevs&);
            void resolveInstrName(InstrRevisionInfo *typeInfo);
			void scanInstalledInstrumentXmls(const Core::Resource&);
			//--------------------------------
			// XML definition files to scan.  
			//  A sequential list of files, processed in order. "First-one-wins" order: cmdline, env, 3rd-party, release. 
			NameList _xmlFileList; 
			bool _insertXmlFile(const Cosmos::PooledString&);
            std::vector<std::string> getCommonCdbDepends(std::string root);
			void updateFpgaImageInfo(Core::HWContext&, Core::Instrument&);
			bool systemNeedsUpdate(Core::HWContext&, std::string&);
			void loadSystemFpgas(Core::HWContext&);

		private: // Disallow copies of any kind.
			CmiService(const CmiService&);
			CmiService &operator=(const CmiService&);
		};
	}
}
