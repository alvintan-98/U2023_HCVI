/*************************************************************************\
 * (c) Copyright 2002-2013, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "dev/UTLWaveformSupport.h"
#include "dev/UTLPatSetupSupport.h"
#include "UnisonDriver.h"
#include <set>

namespace LTXC {
    namespace MP {
        class WFCompiler;                       // Forward reference
        class WFCompilerManager;                // Forward reference
        class WFCompilerSlice;                  // Forward reference

	const double MP_PHASE_0D    =  0.0;     //    0 degrees phase between clock-compare and data-compare
	const double MP_PHASE_P180D =  1.0;     // +180 degrees phase between clock-compare and data-compare

	const int    MP_NUM_PORTS_PER_BRD  = 7;    // number of ports on a board
	const int    MP_NUM_CH_PER_PORT    = 12;   // number of channels on a port

        enum MP_Marker {
            DRV,
            CMP,
            IOE,
            NUM_MARKERS
        };

        enum MP_PinFunction {
            MP_PF_DATA,
            MP_PF_CLOCK,
            MP_PF_UNDEF
        };
        
        enum MP_ExprType {
            DRV_DATA,
	    DRV_CLOCK,
	    CMP_DATA_CLOCK,
	    CMP_PHASE,
            NUM_PORT_EXPR
        };

        enum MP_XORModes {
            XOR_DISABLED,
            XOR_EN_MAP_A,
            XOR_EN_MAP_B,
	    NUM_XORMODES
        };

        // xlation table array
        typedef std::vector< UTL_WaveformLib * > TranslationTableArray;

        class LowSpeedAttr {
        private:
            UTL::PINMODE_DIFF Diff;
            UTL::PINMODE_DRIVE Drv;
            UTL::PINMODE_COMPARE Cmp;
            UTL::PINMODE_LOAD Ld;
            MP_PinFunction PinFunction;
	    MP_XORModes InstrMode;

            LowSpeedAttr (const LowSpeedAttr &); // not allowed
        public:
            // constructor / destructor
            LowSpeedAttr () {
                // defaults
                Diff = UTL::PMDIF_NOT_DEFINED;
                Drv = UTL::PMDRV_NOT_DEFINED;
                Cmp = UTL::PMCMP_NOT_DEFINED;
                Ld = UTL::PMLD_NOT_DEFINED;
                PinFunction = MP_PF_UNDEF;
		InstrMode = XOR_DISABLED;
            }
            ~LowSpeedAttr () {}
            bool operator ==(const LowSpeedAttr &attr) {
                if ((Diff == attr.Diff) && (Drv == attr.Drv) && (Cmp == attr.Cmp) && (Ld == attr.Ld) && (PinFunction == attr.PinFunction) && (InstrMode == attr.InstrMode))
                    return true;
                else
                    return false;
            }

            // setX()
            void SetPinModeDiff(UTL::PINMODE_DIFF diff) { Diff = diff; }
            void SetPinModeDrive(UTL::PINMODE_DRIVE drv) { Drv = drv; }
            void SetPinModeCompare(UTL::PINMODE_COMPARE cmp) { Cmp = cmp; }
            void SetPinModeLoad(UTL::PINMODE_LOAD ld) { Ld = ld; }
            void SetPinModeFunction(MP_PinFunction function) { PinFunction = function; }
            void SetPinModeInstrument(MP_XORModes instrmode) { InstrMode = instrmode; }
	    
            // getX()
            UTL::PINMODE_DIFF GetPinModeDiff() const { return Diff; }
            UTL::PINMODE_DRIVE GetPinModeDrive() const { return Drv; }
            UTL::PINMODE_COMPARE GetPinModeCompare() const { return Cmp; }
            UTL::PINMODE_LOAD GetPinModeLoad() const { return Ld; }
            MP_PinFunction GetPinModeFunction() const { return PinFunction; }
            MP_XORModes GetPinModeInstrument() const { return InstrMode; }	    
        };
        // pinmodes indexed by parent's pin index
        typedef std::vector<LowSpeedAttr *> PinModeArray;

        // needs to be unique addresses
        typedef std::set<unsigned int> LTSASet;

        // ---------------------------------------------------------------------------
        // Class : AliasGroup
        // Notes : Support class for the WFCompilerSlice class. Contains MP specific
        //         data related to the WaveformCells
        // ---------------------------------------------------------------------------
        class AliasGroup { 
        public: 
            AliasGroup(int alias_group_id, int pin, WFCompilerSlice &parent);
            ~AliasGroup();
            
            // Validate and Resolve waveform usage and find choices
            bool Resolve();
            // Validates that the referenced AliasGroup is timing compatible with this AliasGroup
            bool CompatibleTiming (AliasGroup *ref_alias_group);
            // Validates that the other AliasGroup is master pin compatible with this AliasGroup
            bool MasterPinCompatible (AliasGroup *other);
            // Return the Pin this object represents
            int GetPin() const;
            // Return the WFTNameId this object represents
            int GetWFTNameId() const;
            // Return the user expression associated with this AliasGroup / Event
            const UTL::Expression &GetExpression (MP_Marker marker) const;
            
            // Set the Composite Cells for the group
            void AddCompositeCell(unsigned int id);
            // Get the set of Composite Cells for the group
            const std::set<unsigned int> &GetCompositeCells() const;
            // Get the composite cellid from the resolved ccell list given a type
            int GetResolvedCompositeCellId(MP_Marker type) const;
            void DebugDump(FILE *file, int indent = 0) const; 

        private:
            // Reference back to parent Slice object 
            WFCompilerSlice &Parent; 
            // Pin index for me
            int Pin;
            // The WFTNameId this class represents; the id can be used to construct a UTLWFTNameSupport
            int WFTNameId;
            // Array of CompositeCells (ID for UTLCCellSupport IDs) this represents
            std::set<unsigned int> CCells;
            // Drive, Compare, and IO user timing expressions for this group
            UTL::Expression EdgeExprs[NUM_MARKERS];
            // The GetID of the UTLCCellSupport objects that drove the Drive, Compare, and IO timing expressions
            int ResolvedCCells[NUM_MARKERS];
            
            AliasGroup();                              // Disable
            AliasGroup(const AliasGroup &);            // Disable
            AliasGroup &operator=(const AliasGroup &); // Disable
            bool operator==(const AliasGroup &) const; // Disable
            bool operator!=(const AliasGroup &) const; // Disable
        };
        typedef std::vector<AliasGroup *> AliasGroupArray;


        // ---------------------------------------------------------------------------
        // Class : PortUsage
        // Notes : Support class for the WFCompilerSlice class. Contains the pin and
        //         marker expressions for a given port 
        // ---------------------------------------------------------------------------
	struct MP_UsageInfo {
	    int Pin;
	    UTL::SITE Site;
	    int AliasGroupIndex;
	};
	
        class PortUsage { 
        public: 
            PortUsage(WFCompilerSlice &parent); 
            ~PortUsage(); 

            // Reset the class to initial state for incremental update 
            void Zap();
            // Return the WFTNameId this object represents
            int GetWFTNameId() const;
            // adds usage to the data array
            bool AddUsage(MP_PinFunction function, const AliasGroup *alias_group, MP_UsageInfo &usage);
            // return the expression id given the expression type
            int GetLocalExprId (MP_ExprType type, bool create = false);
            // Validates that the other PortUsage is master pin compatible with this PortUsage
            bool MasterPinCompatible (PortUsage *other);
            // marks this port as a master port (used by MCL)
            void SetMaster (bool is_master, int master_port_index);
            // returns true if this port is used as a master port (false otherwise)
            bool IsMaster () const;
            // returns index of my master
            int GetMasterPortIndex() const;
            // DebugDump for this class
            void DebugDump(FILE *file, int indent = 0) const;

            friend class WFCompilerSlice;
        private:
            // Reference back to parent Slice object
            WFCompilerSlice &Parent;
            // The WFTNameId this class represents; the id can be used to construct a UTLWFTNameSupport
	    int WFTNameId;
	    // boolean containing if this port is a master port (used by MCL)
	    bool MasterPortFlag;
	    // index to the master port
	    int MasterPortIndex;
	    // The waveform table row id used for resolve data-pins
	    int DataWFTableRowId;
	    // The waveform table row id used for resolve clock-pins
	    int ClockWFTableRowId;
	    // index is arbitrary, contents are data-pin usage components of this port
	    std::vector<MP_UsageInfo> DataPinInfo;
	    // index is arbitrary, contents are clock-pin usage components of this port
	    std::vector<MP_UsageInfo> ClockPinInfo;
	    // Drive, Compare, and IO user timing expressions for the data-pins of this port
	    UTL::Expression DataPortExprs[NUM_MARKERS];
	    // Drive, Compare, and IO user timing expressions for the clock-pins of this port
	    UTL::Expression ClockPortExprs[NUM_MARKERS];
            // Marker expression Ids for drive and compare timing
            int LocalExprIds[NUM_PORT_EXPR];

            PortUsage(const PortUsage &);   // Disable
            PortUsage();                    // Disable
        };
        typedef std::vector<PortUsage *>PortUsageArray;


        // ---------------------------------------------------------------------------
        // WFCompiler::WFCGroupData will contain group based information
        // that will be used for quick access to wfcgroup setup and execution
        // ---------------------------------------------------------------------------
        class WFCGroupData {
        public:
            WFCGroupData (WFCompilerSlice &parent, unsigned int group_id);
            ~WFCGroupData ();

            bool ValidatePeriod();
            bool ResolvePeriod(const UTL::Expression &ref_period);

            const UTL::StringS GetGroupName() const;
            const UTL::Expression &GetUserExpression() const;
            int GetLocalExprId() const;
	    unsigned int GetWFCGroupId() const;

        private:
            WFCompilerSlice &Parent;
            unsigned int GroupId;
            UTL::Expression UserExpr;
            int LocalExprId;
            bool IsValid;

            static int PeriodCBHandle;				// Callback handle for local Period expression

            WFCGroupData ();					// Disable
            WFCGroupData (const WFCGroupData&);			// Disable
            WFCGroupData &operator= (const WFCGroupData&);	// Disable
        };

        enum MP_PinDirection { MP_Direction_Unknown, MP_Direction_Input, MP_Direction_Output, MP_Direction_Mask, MP_Direction_Bidirect };

        // pin direction to dirIDset
        typedef std::vector<std::set<unsigned int> > PinDirectionToDirIDSet;

        // ---------------------------------------------------------------------------
        // MP::WFCompilerSlice 
        // ---------------------------------------------------------------------------
        class WFCompilerSlice {
        protected:
            LTXC::MP::WFCompiler &Parent;
	    // same as the WFCompiler Id
            int Id;
            UTLDigitalSlice Slice;
            std::map<unsigned int, WFCGroupData *> WFCGroups;
            // All the pins for the overall Slice. On DualSlice it will be the union of both UTLDigitalSlice pin groups
            PinML SlicePinML;
            // Expression with all the pins in SlicePinML, used for Period MCL
            int SlicePinsExprId;
            std::vector<bool> SlicePins;
            // Master pin lookup   - indexed by pgid, contains master pgid  
	    std::vector<int> MasterPins;
	    // Master pin groups   - indexed by pgid, contains pingroup expression id  
	    std::vector<int> MasterGroups;  
            // Master pin lookup   - indexed by pgid, contains master pgid  
	    std::vector<int> MCLMasterPins;
	    // Master pin groups   - indexed by pgid, contains pingroup expression id  
	    std::vector<int> MCLMasterGroups;  
            // holds pins' alias information
            std::vector<AliasGroupArray> AliasGroups;
            // holds port usage information across boards / ports
            PortUsageArray PortUsages;
            // holds pins' direction to DirID set
            std::vector<PinDirectionToDirIDSet> PinDirectionData;
            // Handle for Overall Period expression
            int OverallPeriodExprId;  
	    // MasterCellList handle for markers
	    int MarkerMCLHandle; 
            // Handle for overall period expression function
            static int OverallPeriodCBHandle;
	    // Handle for the drive timing expression function
	    static int DriveTimingCBHandle;
	    // Handle for the compare timing expression function
	    static int CompareTimingCBHandle;
	    // Handle for the compare phase expression function
	    static int ComparePhaseCBHandle;


            // Will allocate and build the expression as needed
            int GetSlicePinExprId();
            // disallow default & copy constructors
            WFCompilerSlice ();
            WFCompilerSlice (const WFCompilerSlice &);
            WFCompilerSlice &operator= (const WFCompilerSlice &);
    
        public:
            WFCompilerSlice (LTXC::MP::WFCompiler &parent, const UTLDigitalSlice &slice);
            virtual ~WFCompilerSlice ();

            UTLWFCompilerSupport GetGenericWFCompiler() const;
            const int GetDomainID() const;
            const int GetDataRatio() const;
            const UTLDigitalSlice & GetSlice() const;
            const PinML & GetSlicePinML() const;
            bool IsValidPin(const int pin) const;
            int GetNumAliasGroups(int pin) const;
            const AliasGroup * GetAliasGroup(int pin, int index) const;
            int GetNumWFCGroups() const;
            const WFCGroupData * GetWFCGroup(int index) const;
            const UTL::Expression GetOverallPeriodExpr() const;
            const UTL::Expression GetFirstPeriodExpr() const;
            const PortUsageArray &GetPortUsage() const;
            bool ResyncPeriods();
            bool ResolvePeriods();
            bool ResolveHighSpeed();
            bool ResyncAliasGroups();
            bool ResolveAliasGroups();
            bool CalcMasterPins();
            bool CalcMCLMasterPins();
	    const UTL::Expression GetMCLMasterPinExpr(int pin) const;
	    bool ResolvePorts();
	    bool ResolveMarkers();
            bool BuildPeriodMCL(std::string &expr_names);
            bool BuildMarkerMCL();
	    int GetMarkerMCLHandle();
            bool Execute(UTLWFCompilerSupport &wfc_support);
            bool ResourceReport(UTLWFCompilerSupport &wfc_support, int pgid);
            bool TimingValidate(UTLWFCompilerSupport &wfc_support);
            bool DebugDump (UTLWFCompilerSupport &wfc_support, FILE *fout, int indent) const;

            void SetupWFCompilerSlice(const UTLWFCompilerSupport &wfc_support);
            bool ResolveValidation(UTLWFCompilerSupport &wfc_support);
            bool LoadLowSpeed(UTLWFCompilerSupport &wfc_support);
        };
        // digital slice array
        typedef std::vector<WFCompilerSlice *> WFCompilerSliceArray;

        struct XORData {
            int pgid;        //pgid of pin modes pin
	    int partnerPgid; //pgid of xor partner pin
	    int masterPgid;  //pgid of master channel in xor pair
            UTL::SITE site;  //loaded site number
            MP_XORModes mode;// xor mode
            int chan;        // board channel
            int slot;        // slot number
            XORData () : pgid(-1), partnerPgid(-1), masterPgid(-1), site(NO_SITES), mode(XOR_DISABLED), chan(-1), slot(-1) { }
        };

        // ---------------------------------------------------------------------------
        // Class : WFCompiler
        // Notes : WaveformCompiler class for the MP instrument
        // ---------------------------------------------------------------------------
        class WFCompiler {

        public:
            WFCompiler (int wfc_id);
            ~WFCompiler ();

            // ---------------------------------------------------------------------------
            // WFCompiler::GetWFCId returns the wfcompiler id
            // ---------------------------------------------------------------------------
            int GetWFCId () const;

            // ---------------------------------------------------------------------------
            // WFCompiler::GetWFCompilerSlice returns the wfcompiler for the slice
            // ---------------------------------------------------------------------------
            const WFCompilerSlice * GetWFCompilerSlice(const UTLDigitalSlice &slice) const;

            // ---------------------------------------------------------------------------
            // WFCompiler::ProcessEvent passes events from UTL_WFCompiler for various 
            // stages and tasks to the physical driver
            // ---------------------------------------------------------------------------
            bool ProcessEvent (const UTL_WFC_EXEC_EVENTS &event, int data1 = 0, intptr_t data2 = 0);

            // external services
            int GetClockPin(const int data_pin) const;
            const LowSpeedAttr *GetPinLSAttr(int pin) const;

            // internal services
            int GetPeriodMCLHandle();
	    // return the period value given a digital slice; used by the debug tools
	    double GetPeriodValue(const UTLDigitalSlice &slice) const;
            // return a Resource with all the WFCompiler pins
            const LTXC::Core::Resource &GetWFCRes() const;
	    void ReportXORPartnerPins(const utl_IPinML& pin, UTL_GENERIC_STRUCT& value); //Reports xor partner for the given pin	    

        private:
            WFCompiler (const WFCompiler &); // Copy constructor (not implemented)
            WFCompiler &operator = (const WFCompiler &); // Assignment operator (not implemented)

            // holds the object id
            int WFCId;
            // holds the valid mp pin array
            std::vector<bool> WFCPins;
            std::vector<int> SrcSyncClkPinsLU;
            // per pin LU for a number of data pin - clock pin relationships (one for each slot)
            std::map<int, std::map<int, std::vector<std::pair<int, int> > > > SrcSyncClkPinsMap;
            // per slot clock channel to data channel LU (0..83)
            std::map<int, std::map<int, std::vector<int> > > PerSlotClkToDataLU;
            // holds pinmode info
            PinModeArray PinModes;
            // holds pinmode 'Differential' pins (for pins representing the negative side of a differential pin pair)
            std::vector<PinML> DifferentialPins;
            // holds pinmode 'Drive' pins
            std::vector<PinML> DrivePins;
            // holds pinmode 'Compare' pins
            std::vector<PinML> ComparePins;
            // holds pinmode 'Load' pins
            std::vector<PinML> LoadPins; 
            // holds pinmode 'InstrumentMode' pins
            std::vector<PinML> InstrumentModePins; 	               
	    // holds XOR Maps usage information
            std::vector<XORData> XORUsages;
            // holds PatternSetup digital slice info
            WFCompilerSliceArray Slices;
            // holds lookup from UTLDigitalSlice to index into Slices array
            std::map<UTLDigitalSlice, int> SliceLU;
            // MasterCellList handle for period
            int PeriodMCLHandle;
            // Local expression for triggering the Period alignment
            int PeriodAlignExprId;
            // Local expression for all pins of all Slices
            int AllPinsExprId;
            // Resource repesenting WFCompiler pins
            LTXC::Core::Resource WFCRes;

            // ---------------------------------------------------------------------------
            // WFCompiler::SetupWFCompiler will obtain the PatternSetup digital slices 
            // and initialize internal compiler data structures. The method will return
            // true if no errors were detected; false otherwise
            // ---------------------------------------------------------------------------
            bool SetupWFCompiler ();

            // ---------------------------------------------------------------------------
            // WFCompiler::ValidateLowSpeed will obtain the PatternSetup pin model 
            // settings and validate them. The method will return true if no errors were 
            // detected; false otherwise
            // ---------------------------------------------------------------------------
            bool ValidateLowSpeed ();

            // ---------------------------------------------------------------------------
            // WFCompiler::ResolveLowSpeed will obtain the PatternSetup pin model 
            // settings and resolve them. The method will return true if no errors were 
            // detected; false otherwise
            // ---------------------------------------------------------------------------
            bool ResolveLowSpeed ();

            // ---------------------------------------------------------------------------
            // WFCompiler::ResolveValidation will obtain the PatternSetup pin waveforms 
            // usage and validate them. The method will return true if no errors were 
            // detected; false otherwise
            // ---------------------------------------------------------------------------
            bool ResolveValidation ();

            // ---------------------------------------------------------------------------
            // WFCompiler::ResolveHighSpeed will obtain and resolve information from
            // UTLWFCompilerSupport class for period & pin timing information, resolve
	    // them and prepare for MCL generation
            // ---------------------------------------------------------------------------
            bool ResolveHighSpeed ();

            // ---------------------------------------------------------------------------
            // WFCompiler::LoadLowSpeed will obtain the PatternSetup pin mode
            // settings and load them to hardware. The method will return true if 
            // no errors were detected; false otherwise
            // ---------------------------------------------------------------------------
            bool LoadLowSpeed ();

            // ---------------------------------------------------------------------------
            // WFCompiler::ExecPrep notifies Resource Allocator to prepare for executions
            // The first PatternSetup will kick off the process for the Pattern Namespace
            // and ResourceAllocator::ExecPrep() will not react on subsequent calls.
            // ---------------------------------------------------------------------------
            bool ExecPrep ();

            // ---------------------------------------------------------------------------
            // WFCompiler::BuildPeriodMCL walk the slices and have them generate their
            // Period MasterCellList content. This is needed so a final event can be
            // put in that causes the MP1 alignment process to happen.
            // ---------------------------------------------------------------------------
            bool BuildPeriodMCL ();

            // ---------------------------------------------------------------------------
            // WFCompiler::BuildMarkerMCL walk the slices and have them generate their
            // Marker MasterCellList content.
            // ---------------------------------------------------------------------------
            bool BuildMarkerMCL ();

            // ---------------------------------------------------------------------------
            // WFCompiler::Execute will obtain the PatternSetup pins' resolved 
            // timesets/formats and load them to hardware. The method will return true if 
            // no errors were detected; false otherwise
            // ---------------------------------------------------------------------------
            bool Execute ();

            // ---------------------------------------------------------------------------
            // WFCompiler::Execute will obtain the PatternSetup's active pins list
            // and enable the comparators on such pins. The method will return true if 
            // no errors were detected; false otherwise
            // ---------------------------------------------------------------------------
            bool SetupTestPins ();

            // ---------------------------------------------------------------------------
            // WFCompiler::Execute will obtain the PatternSetup pins' resolved 
            // timesets/formats and print them to DataViewer. The method will return true 
            // if no errors were detected; false otherwise
            // ---------------------------------------------------------------------------
            bool ResourceReport (int pgid);

            // ---------------------------------------------------------------------------
            // WFCompiler::Execute will obtain the PatternSetup pins' resolved 
            // timesets/formats and validate them agains timing volations.  The method 
            // will return true if no errors were detected; false otherwise
            // ---------------------------------------------------------------------------
            bool TimingValidate ();

            // ---------------------------------------------------------------------------
            // WFCompiler::DebugDump will obtain the PatternSetup pins' resolved 
            // information and prints out to DataViewer
            // ---------------------------------------------------------------------------
            bool DebugDump (FILE *fout, int indent) const;

            // private routines
            bool IsValidPin(const int pin) const; // returns true for valid mp wfc pins - false otherwise
            void ClearPinModeInfo(); // clears all resolved pinmode information
            void BuildAllPinsExpression();
        };

        // wfcompiler array
        typedef std::vector< WFCompiler *> WFCompilerArray;

        // ---------------------------------------------------------------------------
        // Class : WFCompilerManager
        // Notes : This class provides the lookup to WFCompiler class given the 
        //         PatternSetup object id
        // ---------------------------------------------------------------------------
        class WFCompilerManager {

        public:

            WFCompilerManager ();
            ~WFCompilerManager ();

            // ---------------------------------------------------------------------------
            // Returns pointer to the static WFCompilerManager
            // ---------------------------------------------------------------------------
            static WFCompilerManager* Instance();

            // ---------------------------------------------------------------------------
            // WFCompilerManager::Config setup the assigned HwTypeId in the compiler
            // manager.  This would also generate the translation tables for MP instrument
            // ---------------------------------------------------------------------------
            void Config (unsigned int hwType);

            // ---------------------------------------------------------------------------
            // WFCompilerManager::GetWFCompiler returns pointer to WFCompiler object
            // given a reference to a UTLWFCompiler object
            // ---------------------------------------------------------------------------
            //    WFCompiler* GetWFCompiler (UTLTimingResolver &parent); MP-HELP

            // ---------------------------------------------------------------------------
            // WFCompilerManager::GetActiveWFCompiler returns pointer to current
            // WFCompiler object in context
            // ---------------------------------------------------------------------------
            WFCompiler* GetActiveWFCompiler ();

            // ---------------------------------------------------------------------------
            // WFCompilerManager::GetWFCompiler returns pointer to WFCompiler object
            // given a UTL WFCompiler Id
            // ---------------------------------------------------------------------------
            WFCompiler* GetWFCompiler (unsigned int wfc_id, bool create = true);

            // ---------------------------------------------------------------------------
            // WFCompilerManager::RemoveWFCompiler remove the given WFCompiler
            // ---------------------------------------------------------------------------
            void RemoveWFCompiler (unsigned int wfc_id);

            // ---------------------------------------------------------------------------
            // WFCompilerManager::ProcessEvent passes events from UTL_WFCompiler for
            // various stages and task to the physical driver
            // ---------------------------------------------------------------------------
            void ProcessEvent (unsigned int trId, const UTL_WFC_EXEC_EVENTS &event, int data1 = 0, intptr_t data2 = 0);

            // ---------------------------------------------------------------------------
            // WFCompilerManager::GenTranslationTables generates the translation tables
            // containing all possible event combinations that the MP instrument supports.
            // ---------------------------------------------------------------------------
            void GenTranslationTables ();

            // ---------------------------------------------------------------------------
            // WFCompilerManager::GetTranslationTable returns a Translation Table
            // ---------------------------------------------------------------------------
            const UTL_WaveformLib* GetTranslationTable (UTL_TableWFType type) const;

            // ---------------------------------------------------------------------------
            // WFCompilerManager::GetHWType returns a hardware type for MP1
            // ---------------------------------------------------------------------------
            int GetHWType () const;

            // ---------------------------------------------------------------------------
            // WFCompilerManager::SyncToActiveSites() shuts down pin activities on
            // disabled sites/resources and ensures ones on active sites are enabled
            // ---------------------------------------------------------------------------
            void SyncToActiveSites ();

            // ---------------------------------------------------------------------------
            // Reset Site control variables at beginning of WFCompiler::Execute
            // ---------------------------------------------------------------------------
            void ResetEnableMask();

            // ---------------------------------------------------------------------------
            // Update active pins in WFCompiler::SetTestPins
            // ---------------------------------------------------------------------------
            void UpdateSetActivePins(const LTXC::Core::Resource &res);

            // ---------------------------------------------------------------------------
            // Update compare pin mask in WFCompiler::Execute and DIGITAL.SetCompareMode 
            // ---------------------------------------------------------------------------
            void UpdateSetCompareMode(const LTXC::Core::Resource &res, bool ena);

            // ---------------------------------------------------------------------------
            // WFCompilerManager::DumpTranslationTable() outputs the contents of the 
            // translation tables (used for debug purposes).
            // ---------------------------------------------------------------------------
            void DumpTranslationTable(bool is_compare, FILE *fp, int indent);

            // ---------------------------------------------------------------------------
            // Reports any Instrument modes to the system software.  
            // ---------------------------------------------------------------------------	    
	    static void ReportInstrumentModes(const std::vector<int> &hwtypes);

            // ---------------------------------------------------------------------------
            // Returns the Field Id for the XORMode Instrument selection  
            // ---------------------------------------------------------------------------	    
	    static int GetXORModeFieldId();
        private:
            WFCompilerManager (const WFCompilerManager &); // Copy constructor (not implemented)
            WFCompilerManager &operator = (const WFCompilerManager &); // Assignment operator (not implemented)

            int                      HWType;
            LTXC::Core::Resource     EnableMask;		// To track enabled resources
            Cosmos::BitMask          SyncedSites; 		// To track sites by SyncToActiveSite
            WFCompiler               * ActiveWFCompiler;
            WFCompilerArray          WFCompilers;
            TranslationTableArray    TranslationTables;
        };

    } // MP namespace
} // LTXC namespace
