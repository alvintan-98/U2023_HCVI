#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// 
// RF ConfigManager- A singleton manager that builds the RfSystem::HwConfigMap.
//
//  This is part of the RF configuration area.  This is a TesterBus / Config time object.
//   ** Nothing in this library can depend on any Unison header files or types,
//   See: projects/UTL/Worksheets/InstrConfigDriver.pdf -> Configuration Startup Process
//    or: UnisonHelp -> 3pdi Doc -> Overview -> TesterBus and Config Overview -> Configuration Startup Process
//
//  This code will be instantiated by any tester containing an RF instrument object. 
//  Optimally this code should be located at: /vobs/idrivers/config/infrastructures/RfSupport
//
//   PooledStrings are used thoughout to represent both Named data values and Enum type data.
//    PooledStrings turn into doubles which can be tested as fast as any enum.
//
//   Utilizes Core::Resource definitions setup in the Config instrument createSpecialGroups.
//   RF groups are:
//     RF_CONTROL_AWG   = all AWG  resources that could RF controlled (may not be connected).
//     RF_CONTROL_GEN   = all GEN  resources that could RF controlled (may not be connected).
//     RF_CONTROL_LO    = all LO   resources that could RF controlled (may not be connected).
//                            LO's typically are also in the Gen group.
//                        *** By default first LO is designated the SystemLo.
//                        *** Bricks not following this rule must map there Lo's independently.
//     RF_CONTROL_DIG   = all DIG  resources that could RF controlled (may not be connected).
//     RF_CONTROL_PORT  = all PORT resources that could RF controlled (may not be connected).
//     RF_CONTROL_INTERPOSER = all Interposer PORT resources that could RF controlled (may not be connected).
//     RF_CONTROLLABLE  = Sum of all the above.
//     RF_CONFIGURED    = Configured set of everyone. AND(&) with others to see what is configured.
// 
//     RF_OVERLAID_PORT = all Ports that have been overlaid by an Interposer.  
//      ** These ports are not available to the physical AdapterBoard, The interposer channel must be used.
// 

#include "cap/worker/driver/CapFactory.h"
#include "cosmlib/string_util/PooledString.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/resource/Resource.h"

namespace LTXC {

    namespace RFSystem { 
        // Forward declarations.
        class RfConnection;

        // Helper typedefs.
        typedef std::set<Cosmos::PooledString> AttributeValues;
        typedef std::map<Cosmos::PooledString, AttributeValues> AttributeMap;
        typedef std::vector<Cosmos::PooledString> PooledStringList;
        typedef std::vector<const RfConnection*> RfConnectionList;
        typedef std::map<const Core::ResourceItem*, RfConnectionList> RfConnectionMap;

        //-------------------------------------------------------------------------
        // RF connection describes a connection path-way from src to destination.
        //  With associated attributes, 
        class RfConnection {
			friend std::ostream &operator<<(std::ostream&, const RfConnection&);
			bool _isCal;
            const Core::ResourceItem &_src;  // Signal source:      eg. (awg / gen  / lo   / port)
            const Core::ResourceItem &_dest; // Signal destination: eg. (gen / port / port / dig )
        protected:
            AttributeMap _attributes;
        public:
            // Null connection is for non-valid connections.
            static const RfConnection &getNullConnection();
            static const AttributeMap &getNullAttributeMap();
            bool isNull() const;

            RfConnection(const Core::ResourceItem &src, const Core::ResourceItem &dest,
                         const AttributeMap &ats=getNullAttributeMap(), bool isCal=false);
            virtual ~RfConnection();

            bool isDuplicate(const RfConnection&) const;

            const Core::ResourceItem  &getSrc() const { return _src;  }
            const Core::ResourceItem &getDest() const { return _dest; }
            bool                        isCal() const { return _isCal; }
            virtual bool isNest() const { return false; }
            virtual const RfConnectionList &getNest() const;
            virtual const PooledStringList &getConnectionSequence() const;
            virtual const AttributeMap    &getAttributes() const { return _attributes; }
            virtual const AttributeValues &getAttribute(const Cosmos::PooledString&) const;

            RfConnection           (const RfConnection&) = delete; // No assignment allowed.
            RfConnection &operator=(const RfConnection&) = delete; // No copy allowed.
        };
        class RfConnectionSequence : public RfConnection {
            const PooledStringList _connSeq;
        public:
            RfConnectionSequence(const Core::ResourceItem &src, const Core::ResourceItem &dest, const PooledStringList &cSeq, 
								 const AttributeMap &ats=getNullAttributeMap(), bool isCal=false);
            ~RfConnectionSequence();
            const PooledStringList &getConnectionSequence() const { return _connSeq; }

			RfConnectionSequence           (const RfConnectionSequence&) = delete; // No assignment allowed.
			RfConnectionSequence &operator=(const RfConnectionSequence&) = delete; // No copy allowed.
        };
        class RfConnectionNest : public RfConnection {
            const RfConnectionList &_nest;
        public:
            RfConnectionNest(const Core::ResourceItem &src, const Core::ResourceItem &dest,
                             const RfConnectionList &nest, const AttributeMap &ats=getNullAttributeMap(), bool isCal=false);
            ~RfConnectionNest();
            bool isNest() const { return true; }
            const RfConnectionList &getNest() const { return _nest; }

            RfConnectionNest           (const RfConnectionNest&) = delete; // No assignment allowed.
            RfConnectionNest &operator=(const RfConnectionNest&) = delete; // No copy allowed.
        };

        typedef enum { NonRfRsrcType, NonConfigureRfRsrcType, 
                       PortRsrcType, BrickRsrcType, GenRsrcType, AwgRsrcType, DigRsrcType, LoRsrcType, InterposerRsrcType, 
                       GenericRsrcType } RfResourceType;

        class HwConfigTable {
        public:
            //-------------------------------------------------------------------------
            class InstrHelper {  
				friend std::ostream &operator<<(std::ostream&, const InstrHelper&);
				// This is a required object for all RF attachable instruments to register.
				// This needs to be instantiated by each Instrument::createSpecialGroups
				// - Runs as part of TesterBus::Config process Step5 configure ResourceManager.
				//   See 3pdi doc area or UnisonWorkSheets/InstrConfigDriver doc.
                // This assures the InstrHelpers are instantiated in slotOrder 
				//  so that RF object identities can consistently be defined.

                const Core::InstrumentInfo &_iInfo;   // Config objects always map to parent instrument.
                const Cosmos::PooledString  _cfgType; // Config objects always know there configType.
                int                         _cfgId;   // Brick#, Gen#

            protected: 
                // Provides subClass registration access to HwConfigTable.
                bool registerConn(const RfConnection*); // if false, RfConnection is not valid and needs deletion.
                bool replaceConn(const RfConnection *newCon, const RfConnection *oldCon); // Caller needs to delete oldCon.
				RfConnectionList findExisting(const Core::ResourceItem &src, const Core::ResourceItem &dest);

				// Helper method to get the SlotRsrcItem of a given instrument.
				const Core::ResourceItem &getSlotRsrcItem(const Core::InstrumentInfo&) const;
				
				// Caseless parsing helpers. Failure return null pointer.
				//  caselessCompare= Match tag with beginning of sptr string. If match, returns pointer to next char in sptr string.
				const char* caselessCompare(const char* sptr, const char *tag) const; 
				//  caselessFind   = Find tag in sptr string. If found, returns pointer to next char in sptr string.
				const char* caselessFind(const char* sptr, const char *tag) const; 

                virtual ~InstrHelper(); // Object is never deleted once created.

            public: // Self registers to the HwConfigTable on instantiation.
                InstrHelper(const Core::InstrumentInfo&, const Cosmos::PooledString&, int devId=-1);

                const Core::InstrumentInfo   &getInstrInfo() const { return _iInfo; } 
                const Cosmos::PooledString  &getConfigType() const { return _cfgType; } 
                int                        getConfigTypeId() const { return _cfgId; } 

				// Lets InstrumentHelper translate RsrcItem and parse string, and add appropriate AttributeMap attributes.
				//  Default simply returns the given rsrcItem with no attribute embellishment.
				//  The result is used in the RfConnection object.
				virtual const Core::ResourceItem &translateConnectionRsrcItem
					(const Core::ResourceItem& rItm, const std::string&, AttributeMap&) { return rItm; }
				
				// Lets InstrumentHelper translate a RfConnection to the RsrcItem needed by the IDriver.
				virtual const Core::ResourceItem &getIDriverRsrcItem(const RfConnection &rcon, bool isSrc) { 
					return isSrc ? rcon.getSrc() : rcon.getDest(); }

				// Baseclass impl looks at RF_USERCOAX rsrcGroup and returns SYSTEM or USER PooledString, SYSTEM is default.
				virtual const Cosmos::PooledString &getConnectionType(const RfConnection &rcon, bool isSrc);
				
                // System method for subclasses to register RfConnections to HwConfigTable(s).
                // RF Config processing:
                //  - Runs as part of TesterBus::Config process Step7: system initialization
                //    See 3pdi doc area or UnisonWorkSheets/InstrConfigDriver doc.
                //  The HwConfigTable::Manager performs the RF Config sequence:
                //   1. All registered Rf types are recorded:  HwConfigTable::getRegisteredInstrumentTypes becomes valid.
                //   2. InstrHelpers are initialized for the config procees.
                //        InstrHelper.initializeConfig is called.
                //   3. Default Id# based on sorted slot #ing is set.
                //        InstrHelper.setConfigInfo is called.
                //   4. unison_config file is processed, looking for RFConnectionMap section
                //      ** If no RFConnectionMap is found, the old format RF_Connection_Map section is used.
                //      For each valid (non-comment) RFConnectionMap line,
                //        InstrHelper.parseConfig(line)
				//        If no parser processes the line (returns true). 
                //          InstrHelper.isValidConfigString(line) until one says it is a valid string.
				//          If not valid a config Error is triggered.
                //   5. InstrHelpers are instructed to addDependencies.
                //        InstrHelper.addDependencies is called.
                //   6. The config is finalized.
                //        InstrHelper.finalizeConfig is called.
                //   8. The config is validated.
                //        InstrHelper.validateConfig is called for all RfConnected instruments.
                //   7. All configured Rf types are recorded:
                //       HwConfigTable::getRegisteredInstrumentTypes becomes valid.
                //       and Core::Resource("RF_Configured"); ResourceGroup is established.
                virtual void initializeConfig() {} // Runs once before config is parsed.
                virtual void setConfigId(int id); // Manager calls this during parse.
				typedef enum { NotMine, BadParse, MissingHardware, ParseOk } ParseState;
                virtual ParseState parseConfig(const std::string&) { return NotMine; } 
                virtual void addDependencies() {} // Runs once after config is parsed.
                virtual void finalizeConfig(); // Runs once after addDependencies is complete. Base assures cfgIds are set.
                virtual bool validateConfig(std::ostream &ostr) { return false; } // Runs once after finalize.

				// isValidConfigString is called if no-one processes the config line.
			    //  if no-one identifies line as valid an illegal config is triggered.
                virtual bool isValidConfigString(const std::string&) { return false; }

                // Ask the InstrumentHelper for the primary shared resource for this connection
                // To help with parallel test and identifying places where we cannot share a channel across multiple pins/sites
                virtual const Core::ResourceItem &getPrimaryRsrcItem(const Core::ResourceItem &rhs) const
                {
                    return rhs;
                }

                InstrHelper(const InstrHelper&)            = delete; // No copies allowed
                InstrHelper &operator=(const InstrHelper&) = delete; // No assignment allowed.
            };        

        private:
            HwConfigTable();  // The table can only be created by our singleton get interface.
            ~HwConfigTable();

            // Generic Rf Instrument configuration types are maintained by string (for efficiency a Cosmos::PooledString).
            //  This assures no enum include dependency.  
            //  Types are simple generic types for Unison common system support:  
            //   AWG, DSP, LO, GEN, BRICK, INTERPOSER
			//  Interposer may contain brick capabilities in addition to port-redirection.
            //  Config drivers register there associated information and Helpers -- ALWAYS.
            typedef std::map<Cosmos::PooledString, Core::InstrumentList> RfSupportMap;
            RfSupportMap _registeredInstruments;  // All instruments registered by type.
            PooledStringList _registeredTypes; // Simple fast access lists.

            typedef std::map<Core::InstrumentBase*, InstrHelper*> ConfigHelpers;
            ConfigHelpers _configHelpers;  // The config helpers for all registered instruments.

            RfSupportMap _configuredInstruments;  // All configured instruments, empty if no RF config.
            PooledStringList _configuredTypes;

            // Configured src to dest maps and visa-versa.
            //  Brick is slot# resource of the Brick.
            //  Rem: Ports are active ResourceItem on the Brick instrument.
            unsigned int _updCount;
            RfConnectionMap _awgGenMap;   // Awg-src   to Gen-dest
            RfConnectionMap _genBrickMap; // Gen-src   to Brick-dest
            RfConnectionMap _loBrickMap;  // Lo-src    to Brick-dest
            RfConnectionMap _brickDigMap; // Brick-src to Dig-dest

            RfConnectionMap _brickGenMap; // Brick-dest from Gen-src
            RfConnectionMap _genAwgMap;   // Gen-dest   from Awg-src
            RfConnectionMap _brickLoMap;  // Brick-dest from Lo-src
            RfConnectionMap _digBrickMap; // Dig-dest   from Brick-src

            RfConnectionMap _interposerMap; // Interposer map (InterposerPort to mapped BrickPort

            RfConnectionMap _awgCalMap;   // Awg-src   to   xxx = calibration connection.
            RfConnectionMap _digCalMap;   // Dig-dest  from xxx = calibration connection.

            RfConnectionMap _genericMap;  // Non typical mapped connections, both to/from

            //-----------------------------------------------------------------------------
            // Private Construction / build process helper methods used by InstrHelper and Manager.
            bool checkForDup (const RfConnectionMap&, const RfConnection&, bool chkSrc = true);
            bool findAndReplace (RfConnectionMap&, const RfConnection *newCon, const RfConnection *priorCon);
            bool insertConnection  (const RfConnection&);
            void addToConfig(const RfConnection&);
            void addToConfig(const Core::ResourceItem&);
            void registerInstrument(InstrHelper&);

            //------------------------------------------------------------
            // The HWConfigTable::Manager is a private CapFactory so it will see
            //  SystemInitialze after all boards are registered.
            class Manager : public Cosmos::CapFactory {
                const Cosmos::CapImpl::DriverDesc &getDescription() const;
                // Processing occurs first time CAP.Config.Reset, "SystemInitialize" is executed.
                //  For utlrt this occurs in UTLDriverManager, during HwConfig step8.
                void doInit(Cosmos::CapContext&);
                void doReset(Cosmos::CapContext&) {}

            public:
                Manager();  // The manager is created by the HwConfigTable.
                ~Manager();

                Manager(const Manager&)            = delete;
                Manager &operator=(const Manager&) = delete;
            };
            //-----------------------------------------------------------------------------
        public: // Public interface.
            static HwConfigTable &get();  // The ConfigTable is a singleton entity.

            typedef std::vector<const InstrHelper*> HelperList;

			int getUpdCount() const { return _updCount; }

            //----------------------------------------------------------------------
            // Registration information, 
            //  This indicates what instruments are possible to be used with RF.
            //  ** This is not the RF-Runtime valid config, see below.
			//     Passing the nullStr as the type returns info for all types.
            const PooledStringList &getRegisteredInstrumentTypes() const { return _registeredTypes; } // All registered types.
            const Core::InstrumentList getRegisteredInstruments(const Cosmos::PooledString &t=Cosmos::PooledString::nullStr()) const; // All registered instruments of type.
            const HelperList getRegisteredHelpers(const Cosmos::PooledString &t=Cosmos::PooledString::nullStr()) const;

            //----------------------------------------------------------------------
            //----------------------------------------------------------------------
            // RF-Runtime valid Configuration information.
            //  These are all configured based on unison_config::RfConnectionMap definition.
            //  If this is not valid, there is no RF support configured for the system.
			//     Passing the nullStr as the type returns info for all types.
            bool isConfigValid(std::string *errMsgs=0) const; 
            const PooledStringList &getConfiguredInstrumentTypes() const { return _configuredTypes; } // All configured types.
            const Core::InstrumentList getConfiguredInstruments(const Cosmos::PooledString &t=Cosmos::PooledString::nullStr()) const; // All configured instruments of type.
            const HelperList getConfiguredHelpers(const Cosmos::PooledString &t=Cosmos::PooledString::nullStr()) const;

            bool isInConfig(int slotId) const;                  // Returns true if slot-instrument is in RfConfig.
            bool isInConfig(const Core::InstrumentInfo&) const; // Returns true if instrument is in RfConfig.
            bool isInConfig(const Core::ResourceItem&) const;   // Returns true if rsrcItem is in RfConfig.

            RfResourceType getResourceType(const Core::ResourceItem&) const;

			// Get RFSystem::InstrHelper for given resource.
			InstrHelper *getHelper(const Core::Resource&) const;

            //----------------------------------------------------------------------
            // Rem Brick is slot#.  If port is given it is converted to the containing Brick slot# ResourceItem.
            // Configured Brick to X information.
            const RfConnectionMap &getBrickLoMap()  const { return _brickLoMap; }
            const RfConnectionMap &getBrickDigMap() const { return _brickDigMap; }
            const RfConnectionMap &getBrickGenMap() const { return _brickGenMap; }
            const RfConnectionMap &getGenAwgMap()   const { return _genAwgMap; }
            const RfConnectionList &getBrickLoList (const Core::ResourceItem &portOrBrick) const;
            const RfConnectionList &getBrickDigList(const Core::ResourceItem &portOrBrick) const;
            const RfConnectionList &getBrickGenList(const Core::ResourceItem &portOrBrick) const;
            const RfConnectionList &getGenAwgList  (const Core::ResourceItem &gen) const;
            const RfConnection &getBrickLoConn (const Core::ResourceItem &portOrBrick, const Core::ResourceItem &lo) const;
            const RfConnection &getBrickDigConn(const Core::ResourceItem &portOrBrick, const Core::ResourceItem &dig) const;
            const RfConnection &getBrickGenConn(const Core::ResourceItem &portOrBrick, const Core::ResourceItem &gen) const;
            const RfConnection &getGenAwgConn  (const Core::ResourceItem &gen, const Core::ResourceItem &awg) const;

            // Configured X to Brick information.
            const RfConnectionMap &getLoBrickMap()  const { return _loBrickMap; }
            const RfConnectionMap &getDigBrickMap() const { return _digBrickMap; }
            const RfConnectionMap &getGenBrickMap() const { return _genBrickMap; }
            const RfConnectionMap &getAwgGenMap()   const { return _awgGenMap;  }
            const RfConnectionList &getLoBrickList (const Core::ResourceItem &lo)   const;
            const RfConnectionList &getDigBrickList(const Core::ResourceItem &dig)  const;
            const RfConnectionList &getGenBrickList(const Core::ResourceItem &gen)  const;
            const RfConnectionList &getAwgGenList  (const Core::ResourceItem &awg)  const;
            const RfConnection &getLoBrickConn (const Core::ResourceItem &lo,   const Core::ResourceItem &portOrBrick) const;
            const RfConnection &getDigBrickConn(const Core::ResourceItem &dig,  const Core::ResourceItem &portOrBrick) const;
            const RfConnection &getGenBrickConn(const Core::ResourceItem &gen,  const Core::ResourceItem &portOrBrick) const;
            const RfConnection &getAwgGenConn  (const Core::ResourceItem &awg,  const Core::ResourceItem &gen)  const;

			// RF Brick Interposer Port to Port connections: Access is based on DUT-side port lookup.
            const RfConnectionMap  &getInterposerMap() const { return _interposerMap; }
            const RfConnectionList &getInterposerList(const Core::ResourceItem &portOrBrick) const;
            const RfConnection     &getInterposerConn(const Core::ResourceItem &port, const Core::ResourceItem &portOrBrick) const;

			// Calibration connections:
            const RfConnectionMap &getAwgCalMap()   const { return _awgCalMap; }
            const RfConnectionMap &getDigCalMap()   const { return _digCalMap; }
            const RfConnectionList &getAwgCalList  (const Core::ResourceItem &awg)  const;
            const RfConnectionList &getDigCalList  (const Core::ResourceItem &dig)  const;
            const RfConnection &getAwgCalConn(const Core::ResourceItem &awg, const Core::ResourceItem &xxx) const;
            const RfConnection &getDigCalConn(const Core::ResourceItem &dig, const Core::ResourceItem &xxx) const;

            void displayConfig(std::ostream&, bool fullDetail=false) const;

            HwConfigTable(const HwConfigTable&)            = delete; // No copies allowed
            HwConfigTable &operator=(const HwConfigTable&) = delete; // No assignment allowed.
        };

        //----------------------------------------------------------------
        //----------------------------------------------------------------
		// RfBrickConfigHelper- Must be used by and extended all bricks.
		//  This determines Brick IDs 1-4 in system allowing mixed configuration. 
		//  The BrickID is set in the constructor and is dependent on the ConfigHelper 
        class RfBrickConfigHelper : public HwConfigTable::InstrHelper {
		protected:
			virtual ~RfBrickConfigHelper(); // Helpers are never deleted.
			virtual void addSystemLoDependency(); // For system LO.
        public:
            RfBrickConfigHelper(const Core::InstrumentInfo&); // BRICK type
            virtual ParseState parseConfig(const std::string&); // Handle default RFMSB#_J# = DIG#_X parsing
			virtual bool isValidConfigString(const std::string&); // Validate RFMSB#_J# lines.
			virtual void addDependencies() = 0; // Enforce subclass definition.
            RfBrickConfigHelper(const RfBrickConfigHelper&) = delete;
            RfBrickConfigHelper &operator=(const RfBrickConfigHelper&) = delete;
        };
        //----------------------------------------------------------------
		// Default handles RFGEN#_I/Q to Awg rsrcItem lookup for configured Gen#'s and Awg's.
        class RfGenConfigHelper : public HwConfigTable::InstrHelper {
        protected:
            ~RfGenConfigHelper(); // Helpers are never deleted.
        public:
            RfGenConfigHelper(const Core::InstrumentInfo&, int devId); // GEN type and devId.
            virtual ParseState parseConfig(const std::string&); // Handle default GEN#_X = AWG#_X parsing
			virtual bool isValidConfigString(const std::string&); // Validate GEN#_X lines.
            RfGenConfigHelper(const RfGenConfigHelper&) = delete;
            RfGenConfigHelper &operator=(const RfGenConfigHelper&) = delete;
        };
        //----------------------------------------------------------------
		// Default handles Awg to DSP cal connection parsing.
        class RfAwgCalConfigHelper : public HwConfigTable::InstrHelper {
		protected:
            ~RfAwgCalConfigHelper(); // Helpers are never deleted.
			const Cosmos::PooledString _calParseName;
			const Cosmos::PooledString _myName; // includes slot#.
        public:
            RfAwgCalConfigHelper(const Core::InstrumentInfo&, const Cosmos::PooledString &calParseName); 
            virtual ParseState parseConfig(const std::string&); // Handle default parseName#_X = DIG#_X parsing
			virtual bool isValidConfigString(const std::string&); // Validate parseName#_X lines.
            RfAwgCalConfigHelper(const RfAwgCalConfigHelper&) = delete;
            RfAwgCalConfigHelper &operator=(const RfAwgCalConfigHelper&) = delete;
        };
        //----------------------------------------------------------------
    }
}
