/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// @cond INTERNAL

//------------------------------------------------------------------------------
// INCLUDES
//------------------------------------------------------------------------------
// unison
#include "dev/PinSupport.h"
#include "UTLRFCommon.h"

//------------------------------------------------------------------------------
// NAMESPACE UTL
//------------------------------------------------------------------------------
namespace UTL
{
    class UTL_RF_SETUP_MANAGER;  // Forward declaration.
    class UTL_RF_SETUP;   
    class UTL_RF_SETUP_PIN;

//------------------------------------------------------------------------------
// CLASS UTL_RF_SETUP_PIN_MAP == RfPin DspAssignments an internal helper class
//  This class should be private part of SetupPin but due to TPRA needs to be public.
//------------------------------------------------------------------------------
	class UTL_RF_SETUP_PIN_MAP { 
		// DSP and Generator assignments for the given site/serialization sequence.
		// Class data layout cannot change due to TPRA and header file access from prior releases.
		RF_GENERATOR m_generator[32][2]; // generators per port and tone
		PinML        m_awg_pins[2][2];  // awg pins for each modulation and tone

		RF_MODULATION_MODE m_mode; // **un-used** only for TPRA sanity to maintain object structure
		RF_TONE            m_tone; // **un-used** only for TPRA sanity to maintain object structure

		PinML        m_dig_pins;        // digitizer pins
		BoolM1D      m_dig_system_coax; // digitizer system/user coax connections
		bool         m_resolved;        // setupResolved flag.
		//---Add new data after this (for U1909_xxx).

		//-----------------------------------------------------------
		friend UTL_RF_SETUP_PIN; // Only the setup_pin can create a pin_map.
		UTL_RF_SETUP_PIN_MAP();
		~UTL_RF_SETUP_PIN_MAP();

		// Only the setup_pin can use the setup interface
		void SetResolved(bool);
		void SetGenerator(RF_PORT, RF_TONE, RF_GENERATOR);
		void SetAWGPins(RF_MODULATION_MODE, RF_TONE, const PinML&);
		void SetDIGPins(const PinML&);
		void SetDIGSystemCoax(const BoolM1D&);
		
	public:
		RF_GENERATOR   GetGenerator(RF_PORT, RF_TONE) const;
		const PinML   &GetAWGPins(RF_MODULATION_MODE, RF_TONE, PinML&) const;
		const PinML   &GetDIGPins() const;
		const BoolM1D &GetDIGSystemCoax() const;
		bool GetResolved() const;

		void Dump() const;

		// TPRA support interfaces --- 
		//  These are non-const and return temporary 
		//  objects which is slower than new SW wants
		PinML GetAWGPins(RF_MODULATION_MODE, RF_TONE);

		UTL_RF_SETUP_PIN_MAP(const UTL_RF_SETUP_PIN_MAP&) = delete; // No copies
		UTL_RF_SETUP_PIN_MAP &operator=(const UTL_RF_SETUP_PIN_MAP&) = delete; // No assignment
	};

//------------------------------------------------------------------------------
// CLASS UTL_RF_SETUP_PIN
//------------------------------------------------------------------------------
    class UTL_RF_SETUP_PIN
    {
		// Class data layout cannot change due to TPRA and header file access from prior releases.
        typedef std::vector<UTL_RF_SETUP_PIN_MAP*> AssignmentTable;
        AssignmentTable m_maps; // assignmentTable = table of serialization map objects

        PinML m_pins;   // RFPins for baseRF instrument.

		RFSetupModeS    m_setup_mode;
		RFResourceModeS m_resource_mode;
		unsigned short  m_resource_option[2]; // For DCV Source(0) / Measure(1) support.

        UTL_RF_SETUP_PIN_MAP *m_map; // curAssignment = pointer to current assignments (null if no current)

        PinML m_ovPins; // Overlay RFPins from overlay instruments.
		mutable PinML m_tmpAwgPins; // tmp PinML for use in GetAwgPin(mode,tone);

		//-----------------------------------------------------------
		friend UTL_RF_SETUP; // Only the setup can create a pin.
        UTL_RF_SETUP_PIN(const PinML&, RF_SETUP_MODE, RF_RESOURCE_MODE, unsigned int);
		~UTL_RF_SETUP_PIN();

        void UpdatePin(RF_SETUP_MODE, RF_RESOURCE_MODE, unsigned int);

		// Basic set/get interface, applies to current Assignment.
        void SetAWGPins(RF_MODULATION_MODE, RF_TONE, const PinML&);
        void SetDIGPins(const PinML&);
        void SetDIGSystemCoax(const BoolM1D&);

    public:
        void AllocMaps(unsigned short);
        void SetMaps(unsigned short); // Set the current map to the map indexed by midx

		// Basic set interfaces, applies to current Assignment.
        void SetAWGPins(const UnsignedM1D (&awg_resources)[2][2]);
        void SetDIGPins(const UnsignedM1D& dig_resources, const BoolM1D& system_coax);
        void SetGenerator(RF_PORT, RF_TONE, RF_GENERATOR);
        void SetResolved(bool);

        bool GetResolved() const;
        void Dump() const;

		// Const get interfaces, applies to current Assignment.
        const PinML &GetPins() const;
        const PinML &GetOverlayPins() const; // UDC or HMM pins.
        unsigned int GetNumPins() const; // always same size for Pins and Overlay(if any).

        RF_GENERATOR GetGenerator(RF_PORT, RF_TONE) const;
        unsigned int GetGeneratorsNeeded() const;
        const PinML &GetAWGPins(RF_MODULATION_MODE, RF_TONE) const;
        unsigned int GetAWGsNeeded() const;
        const PinML &GetDIGPins() const;
        const BoolM1D &GetDIGSystemCoax() const;

        RF_TONE GetLastTone() const;
        RF_RESOURCE_MODE GetResourceMode() const;
        unsigned int GetResourceOption(RF_SETUP_MODE) const;
        RF_SETUP_MODE GetSetupMode() const;
        unsigned int GetTones() const;
        bool IsDistinctBoard() const;
        bool IsMeasureExtended() const;
        bool IsMeasure() const;
        bool IsModulated(RF_TONE tone = RF_TONE_1) const;
        bool IsMultiTone() const;
        bool IsNoise() const;
        bool IsSameBoard() const;
        bool IsShared() const;
        bool IsSource() const;
        bool IsSplit() const;
        bool IsSwept() const;
        bool IsVector() const;
        bool UseDigitizer() const;
        bool UseLogAmp() const;
        bool IsPMESplit() const;

		UTL_RF_SETUP_PIN(const UTL_RF_SETUP_PIN&) = delete;            // No copies.
		UTL_RF_SETUP_PIN &operator=(const UTL_RF_SETUP_PIN&) = delete; // No assignment.
    };

//------------------------------------------------------------------------------
// CLASS UTL_RF_SETUP
//------------------------------------------------------------------------------
    class UTL_RF_SETUP
    {
        typedef std::vector<UTL_RF_SETUP_PIN*> PinTable;
        PinTable m_pins; // Table of pins that are part of this setup.

        const StringS m_setup_name; // setup name
        const int     m_setup_id;   // setup id

        int  m_setup_type;       // setup mode (source and/or measure)
        bool m_resolved;         // flag to setup resolved
        bool m_processed;        // flag to setup resolved
        const bool m_rfv2_setup; // True if RFV2 setup

        const int m_transaction; // bldCount: How many times rebuilt = transactionId.

        UTL_RF_SETUP_PIN* m_pin; // pointer to current pin object

        short m_pins_index;      // current vector index when looping pins
        StringS m_ser_map_name;  // current serial map name
        int m_ser_map_size;      // current serial map size (number of iterations)
        int m_reported_id;       // reported setup id

        utl_HWAttr HWAttr;       // HW Types for the pins in the setup

		//------------------------------------------------------
		friend UTL_RF_SETUP_MANAGER; // Only the setupManager can create UTL_RF_SETUPs
        UTL_RF_SETUP(const StringS&, int id, int bldCount);
        ~UTL_RF_SETUP();

        void AddPin(const PinML&, RF_SETUP_MODE, RF_RESOURCE_MODE, unsigned int);

        // look for pin and set it as current if found
        bool SelectPin(const PinML&, bool buildSets); // Calls FindPin and BuildPinSets

        void SetSetupType(int type);
        void SetReportedID(int reported_id);
        void SetSerialMapName(const StringS&);
        void SetSerialMapSize(int);

        UTL_RF_SETUP_PIN* FindPin(const PinML&, bool chkSerMap) const;
		UTL_RF_SETUP_PIN* BuildPinSets(const PinML&);
        bool FindAndUpdatePin(const PinML&, RF_SETUP_MODE, RF_RESOURCE_MODE, unsigned int);

        bool CurrentPin(bool issue_message = true) const; // returns true if there is a current pin (false otherwise)
        UTL_RF_SETUP_PIN* GetPin() const;

	public:
		// Pin walk interface is public.
        UTL_RF_SETUP_PIN* FirstPin();
        UTL_RF_SETUP_PIN* NextPin();

        void SetResolved(bool); // Let drivers mark setup as resolved.

		// Const access interface is public.
        const StringS &GetSetupName() const;
        bool GetProcessed() const;
        bool GetResolved() const;
        int GetSetupID() const;
        int GetSetupType() const;
        int GetBuildCount() const;
        const StringS &GetSerialMapName() const;
        int GetSerialMapSize() const;
        int GetReportedID() const;
        bool IsHWTypeValid(int hw_type) const;
        bool IsRFV2Setup() const;

        void Dump() const;                                // dump setup

		// TPRA interface for legacy usage.  Remove on next LTS
        bool CurrentPin(bool);
		UTL_RF_SETUP_PIN* FindPin(const PinML&, bool setCurr, bool buildSets, bool chkSerMap=true);

		UTL_RF_SETUP(const UTL_RF_SETUP&) = delete;            // No copies.
		UTL_RF_SETUP &operator=(const UTL_RF_SETUP&) = delete; // No assignment.

		//---------------------------------------------------------------------
		class OVERLAY_HELPER {
			const int  m_hwType; // Our registered IDriver HWType.
		public:
			// Helper self registers upon creation to RFSetup system code.
			OVERLAY_HELPER(int hwtype);
			virtual ~OVERLAY_HELPER();

			int  getHwType() const { return m_hwType; }

			virtual bool adjustPins(PinML &basePins, PinML &overlayPins, utl_HWAttr&, RF_SETUP_MODE, RF_RESOURCE_MODE) = 0;
			
			OVERLAY_HELPER(const OVERLAY_HELPER&) = delete;
			OVERLAY_HELPER &operator=(const OVERLAY_HELPER&) = delete;
		};
        class RFSetupContext { // RFSetup context
        public:
            RFSetupContext();
            ~RFSetupContext();
            RFSetupContext(const RFSetupContext&) = delete; // No copies.
            RFSetupContext &operator=(const RFSetupContext&) = delete; // No assignment.
        };
        class RFV2SetupContext { // RFV2Setup context
        public:
            RFV2SetupContext();
            ~RFV2SetupContext();
            RFV2SetupContext(const RFV2SetupContext&) = delete; // No copies.
            RFV2SetupContext &operator=(const RFV2SetupContext&) = delete; // No assignment.
        };
        class RFGetContext { // Don't care context used for RF gets regardless of RF / RFV2 setup
        public:
            RFGetContext();
            ~RFGetContext();
            RFGetContext(const RFGetContext&) = delete; // No copies.
            RFGetContext &operator=(const RFGetContext&) = delete; // No assignment.
        };
    };

//------------------------------------------------------------------------------
// CLASS UTL_RF_SETUP_MANAGER
//------------------------------------------------------------------------------
    class UTL_RF_SETUP_MANAGER
    {
        typedef std::vector<UTL_RF_SETUP*> SetupTable;
        SetupTable m_setups;           // All known setups

        UTL_RF_SETUP* m_setup[2];      // pointer to current setup objects (source(0) and measure(1))

        UTL_RF_SETUP* m_resolve_setup; // Current setup to be resolved.

		static UTL_RF_SETUP_MANAGER *m_instance; 

        int m_setup_id;   // SetupId counter for created setups, incs for new DefineSetups.
        int m_type;       // pinItrType = FirstPin/NextPin setup type(Src/Meas) being processed.

        bool m_trigger_resolved; // trigger resolved status, Set/Get interface.
        bool m_debug;            // debug

		//-----------------------------------------------------------------------------
        UTL_RF_SETUP_MANAGER(); // Setup Manager only accessable via GetRFSetupManager method.
        ~UTL_RF_SETUP_MANAGER();

        // Internal helper methods.
		SetupTable::iterator FindSetup(const StringS& setup);
        UTL_RF_SETUP* GetSetup(int type, bool errMsg) const; // returns curr setup for Src/Meas type.
        UTL_RF_SETUP_PIN* GetPin(int type, bool errMsg=true) const;
		
    public:
		UTL_RF_SETUP_MANAGER(const UTL_RF_SETUP_MANAGER&) = delete;            // No copies.
		UTL_RF_SETUP_MANAGER &operator=(const UTL_RF_SETUP_MANAGER&) = delete; // No assignment.

        static UTL_RF_SETUP_MANAGER* GetRFSetupManager();
		
		// Primary runtime selection interfaces.
        bool SelectPin(const PinML&, int type, bool issue_message); // selects pins as current, otherwise shows error message
        bool SelectSetup(const StringS& setup); // selects setup as current if found, otherwise shows error message

        // adds pin definition to current setup (if no setup, creates it)
        void DefineSetup(const StringS& setup, const PinML& pins, const RFSetupModeS&, const RFResourceModeS&, const StringS& syncref_start = UTL_VOID,
                         const StringS& syncref_step = UTL_VOID, const UnsignedS& resource_option = 0);

        void DeleteSetup(const StringS& setup); // deletes given setup (if no name-match, no action)

		// Resolve methods.
        bool ResolveSetup(const StringS& setup, const StringS& ser_map_name = UTL_VOID);
        UTL_RF_SETUP* GetSetupToResolve() const;
        void SetResolved(const bool resolved);  // set setup as resolved
        BoolS GetResolved() const; // returns resolve status
        BoolS GetProcessed() const; // returns processed status

        void SetReportedID(int type) const;

		// Primary runtime setup interfaces.
        void FindPin(const PinML&, int type, bool buildSets); 
        UTL_RF_SETUP_PIN* FirstPin(); // returns a reference to the first pin of current setup
        UTL_RF_SETUP_PIN* NextPin();  // returns a reference to the next pin of current setup

        void SetTriggerResolved(bool resolved = true);
        bool GetTriggerResolved() const;

		//-------------------------------------------------------------------------------
		// Const interface with access to all data. 
        StringS1D GetSetups() const;       // returns list of all setups
        void Dump() const;                 // dump setups

        bool IsHWTypeValid(int hw_type) const;   // checks if the given HW type matches a resource in the currentsetup

        bool CurrentSetup(int type, bool errMsg) const; // Verify curr setup is valid for Src/Meas type.
        int GetSetupID() const;            // returns the current setup id
        int GetTransactionCounter() const; // returns the current setup buildCounts

		// TPRA non-const interfaces for legacy linkage.  Remove on next LTS
        bool CurrentSetup(int type, bool errMsg); // Verify curr setup is valid for Src/Meas type.
        StringS1D GetSetups();       // returns list of all setups
        void Dump();                 // dump setups
        int GetTransactionCounter(); // returns the current setup buildCounts
        int GetSetupID();            // returns the current setup id
        bool IsHWTypeValid(int);     // checks if the given HW type matches a resource in the currentsetup

		//-------------------------------------------------------------------------------
		// Const access to current src/measure UTL_RF_SETUP_PIN
        const PinML &GetCurrentPin(int type) const;  // returns the current pin for the type.
        const StringS &GetSetupName(int type) const; // returns the current setup name for the type.
		RFResourceModeS GetResourceMode(int type) const; // returns the resource mode for the current setup/pin
        unsigned short GetResourceOption(int type, RF_SETUP_MODE mode) const; // returns the resource option for the current setup/pin (dcv only)
        RFSetupModeS GetSetupMode(int type) const; // returns the setup mode for the current setup/pin

        const PinML &GetAWGPins(RF_MODULATION_MODE mode, RF_TONE tone = RF_TONE_BOTH) const;
        const PinML &GetDIGPins() const; // returns the DIG pin for the current setup/pin
        const BoolM1D &GetDIGSystemCoax() const; // returns true if system coax
        RF_GENERATOR GetGenerator(RF_PORT port, RF_TONE tone) const;
        RF_TONE GetLastTone() const; // returns the highest tone (RF_TONE_1 or RF_TONE_2)
        unsigned short GetTones() const; // returns the number of tones (1-2)
        bool IsMultiTone() const; // returns true if setup is multi tone
        bool IsModulated(RF_TONE tone = RF_TONE_1) const; // returns true if tone is modulated
        bool IsNoise() const;    // returns true if setup is to source noise
        bool IsSplit() const;  // returns true if currSourcePin generator in split mode
        bool IsShared() const; // returns true if currSourcePin generator is shared
        bool IsSource() const; // returns true if currSourceSetup valid
        bool IsVector() const; // returns true if currSourcePin isvector measurement
        bool IsMeasure() const; // returns true if measure setup
        bool IsMeasureExtended() const; // returns true if measure extended setup
        bool IsDistinctBoard() const;         // returns true if distinct digitizer board required
        bool IsSameBoard() const; // returns true if currMeasurePin same digitizer board required
        bool IsSwept() const; // returns true if currMeasurePin is SweptS measurement
        bool UseDigitizer() const; // returns true if currMeasurePin used digitizer
        bool UseLogAmp() const; // returns true if currMeasurePin used log amp
        bool IsPMESplit() const; //returns true if setup is using Port Mux Expander split

		// FIXME - Method to depreciate.  
		//  Used in vector measurement.  Implies index0/1 are the two pins for the vector.
		//   This is not guarenteed by the definition of a setup.
		//   It requires the setup to only be used by the vector setup.
		const PinML &GetPins(int type, unsigned int index) const;
    };

// returns setup id for sync resolver
    int UTL_GetCurrentRFSetupID();

// returns the setup transaction count for sync resolver
    int UTL_GetCurrentRFSetupTransactionCounter();
}
/// @endcond

